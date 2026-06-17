# LVGL v9.6 移植到 STM32F103ZE + FSMC LCD 完整笔记

## 一、环境信息

| 项目 | 内容 |
|------|------|
| MCU | STM32F103ZET6 (Cortex-M3, 72MHz) |
| RAM | 64KB |
| Flash | 512KB |
| LCD | FSMC 接口, ILI9341, 240x320, RGB565 |
| LVGL 版本 | v9.6.0-dev |
| 编译器 | Keil MDK ARMCC V5.06 update 5 |
| RTOS | 未使用（裸机） |

---

## 二、项目文件结构

```
项目根目录/
├── LVGL/
│   ├── lv_conf.h                  # LVGL 主配置文件
│   ├── lvgl/                      # LVGL 源码库
│   └── porting/                   # 移植文件（自己创建）
│       ├── lv_port_disp.h         # 显示驱动头文件
│       ├── lv_port_disp.c         # 显示驱动实现
│       ├── lv_port_indev.h        # 输入设备头文件
│       └── lv_port_indev.c        # 输入设备实现
├── Core/
│   ├── Inc/
│   │   ├── main.h
│   │   └── lv_port_disp.h         # （也可以放这里）
│   └── Src/
│       └── main.c                 # 主程序
├── MDK-ARM/
│   ├── startup_stm32f103xe.s      # 启动文件（修改了栈大小）
│   └── ota_system.uvprojx         # Keil 工程
└── Drivers/                       # HAL 库等
```

---

## 三、遇到的 5 个问题及解决方案

### 问题 1：编译报错 "identifier XXX is undefined"

**错误现象：**
```c
..\LVGL\porting\lv_port_disp.c(43): error: #20: identifier "lv_display_t" is undefined
..\LVGL\porting\lv_port_indev.c(27): error: #20: identifier "lv_indev_t" is undefined
..\LVGL\porting\lv_port_disp.c(43): error: #20: identifier "lv_area_t" is undefined
```

**根本原因：**
从 LVGL 官网或源码包中直接拷贝的 `lv_port_disp.c` 和 `lv_port_indev.c` 是**模板文件**，配套的 `.h` 头文件最外层被 `#if 0` ... `#endif` 包裹，导致整个头文件内容被预处理器屏蔽。

**lv_port_disp.h 原始内容（有问题）：**
```c
/*Copy this file as "lv_port_disp.h" and set this value to "1" to enable content*/
#if 0          // ← 整个文件被屏蔽！！！

#ifndef LV_PORT_DISP_TEMPL_H
#define LV_PORT_DISP_TEMPL_H
// ... 所有类型定义和函数声明 ...
#endif /*LV_PORT_DISP_TEMPL_H*/

#endif /*Disable/Enable content*/  // ← 到这里结束
```

当 `#include "lv_port_disp.h"` 时，编译器找到了文件，但文件内容被 `#if 0` 完全屏蔽，相当于包含了一个**空头文件**。所以 `lv_display_t`、`lv_indev_t`、`bool` 等全部未定义。

**解决方案：**
删除头文件中的 `#if 0` / `#endif` 包裹，只保留有效内容：

```c
// ✅ 修改后
#ifndef LV_PORT_DISP_H
#define LV_PORT_DISP_H

#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl.h"
#include <stdint.h>
#include <stdbool.h>

void lv_port_disp_init(void);
void disp_enable_update(void);
void disp_disable_update(void);

#ifdef __cplusplus
}
#endif

#endif /*LV_PORT_DISP_H*/
```

> **经验教训：** LVGL 的 `examples/porting/` 目录下的文件都是模板（template），文件名带 `_template` 后缀。拷贝使用时需要去掉 `#if 0` 保护，并修改 include guard 名称。

---

### 问题 2：链接报错 "No space in execution regions"（RAM 不足）

**错误现象：**
```c
.\ota_system\ota_system.axf: Error: L6406E: No space in execution regions with .ANY selector matching lv_port_disp.o(.bss).
.\ota_system\ota_system.axf: Error: L6407E: Sections of aggregate size 0x507b4 bytes could not fit into .ANY selector(s).
```

**根本原因：**
`lv_port_disp.c` 的模板文件中定义了 **3 组显示缓冲区（3 个 Example）**，全部被编译进去，总大小约 316KB，远超 STM32F103 的 64KB RAM。

```c
// ❌ Example 1: 240 * 10 * 2 = 4,800 字节
static uint8_t buf_1_1[MY_DISP_HOR_RES * 10 * BYTE_PER_PIXEL];

// ❌ Example 2: 两个缓冲区 = 9,600 字节
static uint8_t buf_2_1[...];
static uint8_t buf_2_2[...];

// ❌ Example 3: 两个全屏缓冲区 = 307,200 字节 ← 撑爆！
static uint8_t buf_3_1[MY_DISP_HOR_RES * MY_DISP_VER_RES * BYTE_PER_PIXEL];
static uint8_t buf_3_2[MY_DISP_HOR_RES * MY_DISP_VER_RES * BYTE_PER_PIXEL];
```

**解决方案：**
只保留 1 组小缓冲区，使用局部渲染模式（Partial Rendering）：

```c
// ✅ 修改后：单缓冲区，10行数据 = 240 * 10 * 2 = 4,800 字节
void lv_port_disp_init(void)
{
    disp_init();
    lv_display_t *disp = lv_display_create(MY_DISP_HOR_RES, MY_DISP_VER_RES);
    lv_display_set_flush_cb(disp, disp_flush);

    LV_ATTRIBUTE_MEM_ALIGN
    static uint8_t buf[MY_DISP_HOR_RES * 10 * BYTE_PER_PIXEL];
    lv_display_set_buffers(disp, buf, NULL, sizeof(buf), LV_DISPLAY_RENDER_MODE_PARTIAL);
}
```

> **缓冲区大小公式：** `width × 行数 × 每像素字节数`
> - RGB565: 每像素 2 字节
> - 240 × 10 × 2 = 4,800 字节（推荐）
> - 全屏 240 × 320 × 2 = 153,600 字节（STM32F103 放不下！）

---

### 问题 3：Hard Fault — 栈溢出 (Stack Overflow)

**错误现象：**
```c
[2026-06-18 00:31:21.394]# RECV ASCII/575 <<<
start
end
========== Hard Fault ==========
PC: 801f2e8
LR: 801f285
R0: f7bef7be      ← 栈被破坏的标志（值看起来像栈数据）
HFSR: 40000000    ← Forced Hard Fault
CFSR: 400         ← Usage Fault: UNALIGNED
================================
```

**根本原因：**
启动文件中 `Stack_Size EQU 0x400` = **1KB**。LVGL 初始化时需要大量栈空间：

```
lv_init()
  └→ lv_anim_core_init()
  └→ lv_timer_core_init()
  └→ lv_display_init()
  └→ lv_draw_buf_init()
lv_port_disp_init()
  └→ lv_display_create()
      └→ lv_obj_create() → lv_obj_class_init() → ... 递归调用
lv_label_create()
  └→ lv_obj_create() → ... 大量栈
lv_obj_center()
  └→ lv_obj_set_pos() → lv_obj_refresh_pos() → ...
```

1KB 栈空间被迅速耗尽，栈溢出后写入相邻的 .bss/.data 区域，破坏内存数据，最终触发未对齐访问异常。

**解决方案：**
```asm
; startup_stm32f103xe.s
Stack_Size    EQU     0x1000     ; 由 0x400 (1KB) 改为 0x1000 (4KB)
```

> **经验教训：** 移植 LVGL 时，栈大小至少 2KB，推荐 4KB。如果使用 FreeRTOS，每个任务的栈也要至少 512 字节。

---

### 问题 4：Hard Fault — LVGL 断言检查消耗过多资源

**错误现象：**
```
[Warn]  lv_init: Memory integrity checks are enabled...
[Warn]  lv_init: Object sanity checks are enabled...  
[Warn]  lv_init: Style sanity checks are enabled that uses more RAM
```

随后触发 Hard Fault。

**根本原因：**
`lv_conf.h` 中开启了一系列调试断言，它们在每次函数调用时做额外检查，消耗大量栈空间：

```c
// ❌ 默认配置（全部开启）
#define LV_USE_ASSERT_NULL          1   // 每次检查指针非空
#define LV_USE_ASSERT_MALLOC        1   // 每次检查内存分配
#define LV_USE_ASSERT_STYLE         1   // 每次检查样式
#define LV_USE_ASSERT_MEM_INTEGRITY 1   // 每次检查内存完整性 ← 最耗资源
#define LV_USE_ASSERT_OBJ           1   // 每次检查对象有效性
```

每个断言检查函数会额外压栈，在栈已经很小（1KB）的情况下，这成为压垮骆驼的最后一根稻草。

**解决方案：**
```c
// ✅ 发布版全部关闭
#define LV_USE_ASSERT_NULL          0
#define LV_USE_ASSERT_MALLOC        0
#define LV_USE_ASSERT_STYLE         0
#define LV_USE_ASSERT_MEM_INTEGRITY 0
#define LV_USE_ASSERT_OBJ           0
```

> **经验教训：** 调试断言在开发板上调试时很有用，但在资源受限的 MCU 上首次移植时建议先全部关闭，等基础功能跑通后再选择性开启。

---

### 问题 5：Hard Fault — 未对齐访问 (Unaligned Access)

**错误现象：**
```
CFSR: 400    ← Usage Fault, UNALIGNED 位置位
```

**根本原因：**
Cortex-M3 默认不支持非对齐的半字（16位）访问。在 `disp_flush()` 中，将 `uint8_t *` 强制转换为 `uint16_t *` 并解引用时，如果 `px_map` 地址不是偶数，就会触发 Usage Fault：

```c
// ❌ 有问题：如果 px_map 地址是奇数，*pixels++ 触发未对齐异常
static void disp_flush(..., uint8_t * px_map)
{
    uint16_t *pixels = (uint16_t *)px_map;  // 强制转换
    for (...) {
        LCD_Write_Data(*pixels++);           // 未对齐的 16 位访问！
    }
}
```

**解决方案：**
逐字节读取并手动组合，避免未对齐访问：

```c
// ✅ 安全做法：逐字节组合
static void disp_flush(..., uint8_t * px_map)
{
    uint32_t pixel_count = (area->x2 - area->x1 + 1) * (area->y2 - area->y1 + 1);
    for (uint32_t i = 0; i < pixel_count; i++) {
        uint16_t pixel = (uint16_t)px_map[0] | ((uint16_t)px_map[1] << 8);
        LCD_Write_Data(pixel);
        px_map += 2;
    }
}
```

> **或者**在 Keil 编译选项中开启非对齐访问支持（不推荐，有性能损失）：
> ```c
> // 在编译选项中添加：--unaligned_access
> // 或者在代码中：
> #define __UNALIGNED_SUPPORT_DISABLED 0
> ```

---

## 四、lv_conf.h 关键配置项清单

| 配置项 | 推荐值 | 说明 |
|--------|--------|------|
| `LV_COLOR_DEPTH` | `16` | 使用 RGB565 |
| `LV_MEM_SIZE` | `48 * 1024` (48KB) | LVGL 动态内存池大小 |
| `LV_USE_LOG` | `0` | 关闭日志输出 |
| `LV_USE_ASSERT_NULL` | `0` | 关闭断言检查 |
| `LV_USE_ASSERT_MALLOC` | `0` | 关闭断言检查 |
| `LV_USE_ASSERT_STYLE` | `0` | 关闭断言检查 |
| `LV_USE_ASSERT_MEM_INTEGRITY` | `0` | 关闭断言检查 |
| `LV_USE_ASSERT_OBJ` | `0` | 关闭断言检查 |
| `LV_USE_PERF_MONITOR` | `0` | 关闭性能监视 |
| `LV_USE_MEM_MONITOR` | `0` | 关闭内存监视 |
| `LV_USE_SYSMON` | `0` | 关闭系统监视 |
| `LV_USE_TINY_TTF` | `0` | 关闭 FreeType 字体支持 |
| `LV_USE_QRCODE` | `0` | 关闭二维码 |
| `LV_USE_BARCODE` | `0` | 关闭条形码 |
| `LV_USE_OBSERVER` | `0` | 关闭观察者模式 |
| `LV_USE_DRAW_PXP` | `0` | STM32F1 无 PXP 硬件 |
| `LV_USE_DRAW_DMA2D` | `0` | STM32F1 无 DMA2D |

---

## 五、Keil 工程配置

### 5.1 包含路径 (Include Paths)
```
..\Core\Inc
..\Drivers\STM32F1xx_HAL_Driver\Inc
..\Drivers\CMSIS\Device\ST\STM32F1xx\Include
..\Drivers\CMSIS\Include
..\LVGL
..\LVGL\lvgl
..\LVGL\porting
..\LVGL\lvgl\src
..\LVGL\lvgl\include
..\BSP
..\FATFS\Target
..\FreeRTOS\Core\Inc
..\Middlewares\Third_Party\FatFs\src
```

### 5.2 预定义宏
```
USE_HAL_DRIVER, STM32F103xE
```

### 5.3 启动文件
`Stack_Size = 0x1000` (4KB) — 默认 1KB 不够

---

## 六、完整的 lv_port_disp.c 参考（可直接使用）

```c
#include "lv_port_disp.h"
#include "fsmc.h"       // 你的 LCD 驱动头文件

#define MY_DISP_HOR_RES 240
#define MY_DISP_VER_RES 320
#define BYTE_PER_PIXEL 2   // RGB565

static void disp_flush(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map)
{
    LCD_Set_Window(area->x1, area->y1, area->x2, area->y2);
    uint32_t pixel_count = (area->x2 - area->x1 + 1) * (area->y2 - area->y1 + 1);
    
    // 逐字节组合，避免未对齐访问
    for (uint32_t i = 0; i < pixel_count; i++) {
        uint16_t pixel = (uint16_t)px_map[0] | ((uint16_t)px_map[1] << 8);
        LCD_Write_Data(pixel);
        px_map += 2;
    }
    
    lv_display_flush_ready(disp);
}

void lv_port_disp_init(void)
{
    lv_display_t *disp = lv_display_create(MY_DISP_HOR_RES, MY_DISP_VER_RES);
    lv_display_set_flush_cb(disp, disp_flush);

    // 单缓冲区局部渲染：240 * 10 * 2 = 4800 字节
    static uint8_t buf[MY_DISP_HOR_RES * 10 * BYTE_PER_PIXEL];
    lv_display_set_buffers(disp, buf, NULL, sizeof(buf), LV_DISPLAY_RENDER_MODE_PARTIAL);
}
```

---

## 七、main.c 调用示例

```c
#include "lvgl.h"
#include "lv_port_disp.h"

int main(void)
{
    HAL_Init();
    SystemClock_Config();
    MX_GPIO_Init();
    MX_FSMC_Init();
    // ... 其他外设初始化 ...

    LCD_Init();
    LCD_Fill(0x8888);    // 清屏

    lv_init();                       // 1. 初始化 LVGL 核心
    lv_port_disp_init();             // 2. 初始化显示驱动

    // 3. 创建 UI
    lv_obj_t *label = lv_label_create(lv_screen_active());
    lv_label_set_text(label, "Hello LVGL!");
    lv_obj_center(label);

    while (1) {
        lv_timer_handler();          // 4. 循环处理 LVGL 定时器
        HAL_Delay(10);
    }
}
```

---

## 八、排错 CheckList

遇到问题时，按以下顺序排查：

- [ ] 头文件是否被 `#if 0` 屏蔽？
- [ ] Keil 包含路径是否正确添加了 `..\LVGL` 和 `..\LVGL\lvgl`？
- [ ] Stack_Size 是否足够（≥ 4KB）？
- [ ] `LV_MEM_SIZE` 是否足够（≥ 16KB）？
- [ ] 关闭了所有调试断言和监视器？
- [ ] `LV_COLOR_DEPTH` 是否匹配 LCD（RGB565 用 16）？
- [ ] `disp_flush` 中是否有未对齐访问？
- [ ] `.c` 文件中是否有多余的 Example 缓冲区撑爆 RAM？
- [ ] `lv_timer_handler()` 是否在主循环中调用？

---

## 九、RAM 占用估算

```
+---------------------------+-----------+
| 项目                      | 大小      |
+---------------------------+-----------+
| LVGL 动态内存池 (MEM_SIZE)| 48KB      |
| 显示缓冲区 (10行)          | 4.8KB    |
| 栈 (Stack)                | 4KB       |
| 堆 (Heap)                 | 0.5KB     |
| 全局变量/驱动/BSS         | ~6KB      |
| 总计估算                   | ~63KB     |
+---------------------------+-----------+
```

STM32F103 有 64KB RAM，刚好够用。如果需要更多空间：
- 降低 `LV_MEM_SIZE` 到 32KB
- 使用双缓冲区时减少行数
- 关闭更多不需要的 LVGL 功能

---

## 十、经验总结

1. **模板文件 ≠ 可直接用文件** — LVGL 的 example/porting 文件是模板，需要去掉 `#if 0` 保护
2. **RAM 是 STM32F1 的最大瓶颈** — 64KB RAM 做 LVGL v9 很紧张，需要精打细算
3. **栈溢出是 Hard Fault 的头号元凶** — 任何栈相关问题，先检查 Stack_Size
4. **调试功能在移植阶段先全关** — Assert / Monitor / Log 等资源消耗大户先关掉
5. **Cortex-M3 默认不支持非对齐访问** — 做 `uint8_t*` → `uint16_t*` 转换时要小心
