#ifndef UI_H
#define UI_H

#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl.h"

#define MAX_PATH_BUF 260
#define MAX_FILE_NAME 256

// 文件信息结构体（跨平台通用）
typedef struct {
    char name[MAX_FILE_NAME];
    int is_dir;
} file_info_t;

// 文件系统操作接口
typedef struct {
    // 打开目录，返回句柄（void*），失败返回NULL
    void* (*open_dir)(const char *path);
    // 读取下一个条目，成功返回1，失败或结束返回0，填充info
    int (*read_dir)(void *handle, file_info_t *info);
    // 关闭目录句柄
    void (*close_dir)(void *handle);
} file_ops_t;

// 创建文件/文件夹的回调类型
typedef void (*create_file_cb_t)(const char *parent_path, const char *name);
typedef void (*create_dir_cb_t)(const char *parent_path, const char *name);
typedef void (*delete_item_cb_t)(const char *parent_path, const char *name);

// UI初始化，传入文件操作接口
void UI_Init(file_ops_t *ops);

// 设置文件操作回调（创建文件/文件夹/删除）
void UI_SetCreateFileCb(create_file_cb_t cb);
void UI_SetCreateDirCb(create_dir_cb_t cb);
void UI_SetDeleteItemCb(delete_item_cb_t cb);

// 主动刷新文件列表（外部创建文件/文件夹后调用）
void UI_RefreshFileList(void);

#ifdef __cplusplus
}
#endif

#endif

