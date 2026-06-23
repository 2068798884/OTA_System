#include "ui.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// 全局文件操作接口
static file_ops_t *g_ops = NULL;

// 文件操作回调
static create_file_cb_t g_create_file_cb = NULL;
static create_dir_cb_t  g_create_dir_cb  = NULL;
static delete_item_cb_t g_delete_item_cb = NULL;

// 路径变量
static char g_cur_path[MAX_PATH_BUF] = "0:/";
static char g_parent_path[MAX_PATH_BUF] = "";

// UI控件指针
static lv_obj_t *g_flex2 = NULL;
static lv_obj_t *g_path_label = NULL;

// 前置声明
static void refresh_file_list(lv_obj_t *widget);
static void add_file_info_item(lv_obj_t *parent, const file_info_t *info);
static void item_click_cb(lv_event_t *e);
static void btn_return_cb(lv_event_t *e);
static void btn_create_file_cb(lv_event_t *e);
static void btn_create_dir_cb(lv_event_t *e);
static void create_dialog(const char *title, int is_dir);

// 检查路径是否以某目录名结尾
static int path_ends_with(const char *path, const char *dir_name) {
    size_t path_len = strlen(path);
    size_t dir_len = strlen(dir_name);
    if (path_len < dir_len) return 0;
    const char *start = path + path_len - dir_len;
    if (strcmp(start, dir_name) != 0) return 0;
        if (start == path || *(start - 1) == '/') return 1;
    return 0;
}

// ====== 回调设置 ======

void UI_SetCreateFileCb(create_file_cb_t cb) { g_create_file_cb = cb; }
void UI_SetCreateDirCb(create_dir_cb_t cb)   { g_create_dir_cb  = cb; }
void UI_SetDeleteItemCb(delete_item_cb_t cb)  { g_delete_item_cb = cb; }

void UI_RefreshFileList(void)
{
    if (g_flex2) refresh_file_list(g_flex2);
}

// 点击文件条目回调（只对文件夹进入）
static void item_click_cb(lv_event_t *e) {
    lv_obj_t *target = lv_event_get_target(e);
    const char *file_name = (const char*)lv_obj_get_user_data(target);
    if (!file_name) return;

    if (path_ends_with(g_cur_path, file_name)) {
        printf("path already contains %s, skip\n", file_name);
        return;
    }

    // 尝试打开目录，成功则进入
    char new_path[MAX_PATH_BUF];
    snprintf(new_path, sizeof(new_path), "%s%s/", g_cur_path, file_name);
    void *dir = g_ops ? g_ops->open_dir(new_path) : NULL;
    if (dir) {
        g_ops->close_dir(dir);
        strcpy(g_parent_path, g_cur_path);
        strcpy(g_cur_path, new_path);
        refresh_file_list(g_flex2);
        if (g_path_label) {
            char path_buf[256];
            snprintf(path_buf, sizeof(path_buf), "path:%s", g_cur_path);
            lv_label_set_text(g_path_label, path_buf);
        }
    } else {
        printf("Not a directory: %s\n", new_path);
    }
}

// 添加文件条目到列表
static void add_file_info_item(lv_obj_t *parent, const file_info_t *info) {
    lv_obj_t *item = lv_obj_create(parent);
    lv_obj_t *name = lv_label_create(item);

    lv_obj_set_size(item, lv_pct(100), 40);
    lv_obj_set_flex_flow(item, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_pad_all(item, 0, 0);
    lv_obj_set_style_border_width(item, 1, LV_PART_MAIN);

    // 显示名称
    char display_name[MAX_FILE_NAME + 10];
    if (info->is_dir)
        snprintf(display_name, sizeof(display_name), "[DIR]  %s", info->name);
    else
        snprintf(display_name, sizeof(display_name), "[FILE] %s", info->name);
    lv_label_set_text(name, display_name);

    // 保存文件名到 user_data
    char *name_copy = malloc(strlen(info->name) + 1);
    if (name_copy) {
        strcpy(name_copy, info->name);
        lv_obj_set_user_data(item, name_copy);
    } else {
        lv_obj_set_user_data(item, (void*)info->name);
    }

    // 文件夹可点击进入
    if (info->is_dir) {
        lv_obj_add_event_cb(item, item_click_cb, LV_EVENT_CLICKED, NULL);
    }
}

// 刷新文件列表（使用注入的文件操作接口）
static void refresh_file_list(lv_obj_t *widget) {
    if (!widget || !g_ops) return;
    lv_obj_clean(widget);

    void *dir = g_ops->open_dir(g_cur_path);
    if (!dir) {
        printf("Open dir failed: %s\n", g_cur_path);
        return;
    }

    file_info_t info;
    while (g_ops->read_dir(dir, &info)) {
        // 跳过 . 和 ..（由底层实现决定，但此处也可过滤）
        if (strcmp(info.name, ".") == 0 || strcmp(info.name, "..") == 0)
            continue;
        add_file_info_item(widget, &info);
    }

    g_ops->close_dir(dir);
}

// 返回上级目录
static void btn_return_cb(lv_event_t *e) {
    if (strlen(g_parent_path) == 0) {
        printf("Already root dir\n");
        return;
    }

    strcpy(g_cur_path, g_parent_path);

    // 计算新的父路径
    char temp[MAX_PATH_BUF];
    strcpy(temp, g_cur_path);
    size_t len = strlen(temp);
    if (len > 0 && temp[len-1] == '/') temp[len-1] = '\0';
    char *last_slash = strrchr(temp, '/');
    if (last_slash != NULL) {
        *last_slash = '\0';
        strcpy(g_parent_path, temp);
        if (strlen(g_parent_path) == 0) {
            strcpy(g_parent_path, "");
        } else {
            strcat(g_parent_path, "/");
        }
    } else {
        strcpy(g_parent_path, "");
    }

        refresh_file_list(g_flex2);
    if (g_path_label) {
        char path_buf[256];
        snprintf(path_buf, sizeof(path_buf), "path:%s", g_cur_path);
        lv_label_set_text(g_path_label, path_buf);
    }
}

// ====== 创建文件/文件夹对话框 ======

static void keyboard_ready_cb(lv_event_t *e)
{
    lv_obj_t *ta = (lv_obj_t *)lv_event_get_user_data(e);
    lv_obj_t *kb = lv_event_get_target(e);

    const char *name = lv_textarea_get_text(ta);
    if (strlen(name) == 0) return;

    int is_dir = (int)(intptr_t)lv_obj_get_user_data(ta);

    if (is_dir) {
        if (g_create_dir_cb) g_create_dir_cb(g_cur_path, name);
    } else {
        if (g_create_file_cb) g_create_file_cb(g_cur_path, name);
    }

    /* 找到 bg 遮罩层: ta->dlg->bg */
    lv_obj_t *dlg = lv_obj_get_parent(ta);
    lv_obj_t *bg  = lv_obj_get_parent(dlg);

    lv_obj_del(kb);   /* 删除键盘 */
    lv_obj_del(bg);   /* 删除整个对话框(bg/dlg/ta 级联删除) */

    UI_RefreshFileList();
}

/* 对话框取消按钮回调 */
static void dialog_cancel_cb(lv_event_t *e)
{
    lv_obj_t *ta = (lv_obj_t *)lv_event_get_user_data(e);
    lv_obj_t *dlg = lv_obj_get_parent(ta);
    lv_obj_t *bg  = lv_obj_get_parent(dlg);

    /* 从 bg 的 user_data 中取出键盘 */
    lv_obj_t *kb = (lv_obj_t *)lv_obj_get_user_data(bg);
    if (kb) lv_obj_del(kb);
    lv_obj_del(bg);
}

static void create_dialog(const char *title, int is_dir)
{
    // 背景遮罩
    lv_obj_t *bg = lv_obj_create(lv_screen_active());
    lv_obj_set_size(bg, lv_pct(100), lv_pct(100));
    lv_obj_set_style_bg_opa(bg, LV_OPA_50, 0);
    lv_obj_set_style_bg_color(bg, lv_color_black(), 0);
    lv_obj_center(bg);

    // 对话框容器
    lv_obj_t *dlg = lv_obj_create(bg);
    lv_obj_set_size(dlg, 220, 160);
    lv_obj_center(dlg);
    lv_obj_set_flex_flow(dlg, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(dlg, 10, 0);

    // 标题
    lv_obj_t *label = lv_label_create(dlg);
    lv_label_set_text(label, title);

    // 输入框
    lv_obj_t *ta = lv_textarea_create(dlg);
    lv_obj_set_size(ta, lv_pct(100), 40);
    lv_textarea_set_placeholder_text(ta, "Enter name...");
    lv_obj_set_user_data(ta, (void*)(intptr_t)is_dir);

    /* 取消按钮 */
    lv_obj_t *btn_cancel = lv_button_create(dlg);
    lv_obj_set_size(btn_cancel, lv_pct(100), 30);
    lv_obj_set_style_bg_color(btn_cancel, lv_palette_main(LV_PALETTE_RED), LV_PART_MAIN);
    lv_obj_t *btn_c_label = lv_label_create(btn_cancel);
    lv_label_set_text(btn_c_label, "Cancel");
    lv_obj_center(btn_c_label);
    lv_obj_add_event_cb(btn_cancel, dialog_cancel_cb, LV_EVENT_CLICKED, ta);

    // 键盘
    lv_obj_t *kb = lv_keyboard_create(lv_screen_active());
    lv_keyboard_set_textarea(kb, ta);
    lv_obj_set_size(kb, lv_pct(100), 120);
    lv_obj_add_event_cb(kb, keyboard_ready_cb, LV_EVENT_READY, ta);

    /* 将 kb 保存到 bg 的 user_data，供取消时使用 */
    lv_obj_set_user_data(bg, (void *)kb);
}

static void btn_create_file_cb(lv_event_t *e)
{
    (void)e;
    create_dialog("Create File", 0);
}

static void btn_create_dir_cb(lv_event_t *e)
{
    (void)e;
    create_dialog("Create Directory", 1);
}

// UI初始化
void UI_Init(file_ops_t *ops) {
    g_ops = ops;

    lv_obj_t *parent = lv_screen_active();

    lv_obj_t *widget = lv_obj_create(parent);
    lv_obj_set_size(widget, lv_pct(100), lv_pct(100));
    lv_obj_set_flex_flow(widget, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(widget, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(widget, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(widget, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_row(widget, 0, LV_PART_MAIN);

    // ====== 顶部栏（返回 + 路径） ======
    lv_obj_t *top_bar = lv_obj_create(widget);
    lv_obj_set_size(top_bar, lv_pct(100), 40);
    lv_obj_set_flex_flow(top_bar, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_pad_all(top_bar, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(top_bar, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(top_bar, 0, LV_PART_MAIN);

    // 返回按钮
    lv_obj_t *btn_return = lv_button_create(top_bar);
    lv_obj_set_size(btn_return, 60, lv_pct(100));
    lv_obj_set_style_pad_all(btn_return, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(btn_return, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(btn_return, 0, LV_PART_MAIN);
    lv_obj_set_style_bg_color(btn_return, lv_palette_main(LV_PALETTE_RED), LV_PART_MAIN);

    lv_obj_t *btn_ret_label = lv_label_create(btn_return);
    lv_label_set_text(btn_ret_label, "<-");
    lv_obj_center(btn_ret_label);
    lv_obj_add_event_cb(btn_return, btn_return_cb, LV_EVENT_CLICKED, NULL);

    // 路径标签
    g_path_label = lv_label_create(top_bar);
    lv_obj_set_size(g_path_label, lv_pct(100), lv_pct(100));
    lv_obj_set_style_pad_all(g_path_label, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(g_path_label, 0, LV_PART_MAIN);
    char path_buf[256];
    snprintf(path_buf, sizeof(path_buf), "path:%s", g_cur_path);
    lv_label_set_text(g_path_label, path_buf);

    // ====== 操作按钮栏（New File / New Dir） ======
    lv_obj_t *action_bar = lv_obj_create(widget);
    lv_obj_set_size(action_bar, lv_pct(100), 40);
    lv_obj_set_flex_flow(action_bar, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_pad_all(action_bar, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(action_bar, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(action_bar, 0, LV_PART_MAIN);

    lv_obj_t *btn_new_file = lv_button_create(action_bar);
    lv_obj_set_size(btn_new_file, lv_pct(50), lv_pct(100));
    lv_obj_set_style_radius(btn_new_file, 0, LV_PART_MAIN);
    lv_obj_set_style_bg_color(btn_new_file, lv_palette_main(LV_PALETTE_BLUE), LV_PART_MAIN);
    lv_obj_t *btn_nf_label = lv_label_create(btn_new_file);
    lv_label_set_text(btn_nf_label, "New File");
    lv_obj_center(btn_nf_label);
    lv_obj_add_event_cb(btn_new_file, btn_create_file_cb, LV_EVENT_CLICKED, NULL);

    lv_obj_t *btn_new_dir = lv_button_create(action_bar);
    lv_obj_set_size(btn_new_dir, lv_pct(50), lv_pct(100));
    lv_obj_set_style_radius(btn_new_dir, 0, LV_PART_MAIN);
    lv_obj_set_style_bg_color(btn_new_dir, lv_palette_main(LV_PALETTE_GREEN), LV_PART_MAIN);
    lv_obj_t *btn_nd_label = lv_label_create(btn_new_dir);
    lv_label_set_text(btn_nd_label, "New Dir");
    lv_obj_center(btn_nd_label);
    lv_obj_add_event_cb(btn_new_dir, btn_create_dir_cb, LV_EVENT_CLICKED, NULL);

    // ====== 文件列表容器 ======
    g_flex2 = lv_obj_create(widget);
    lv_obj_set_size(g_flex2, lv_pct(100), lv_pct(100));
    lv_obj_set_flex_flow(g_flex2, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(g_flex2, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(g_flex2, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(g_flex2, 0, LV_PART_MAIN);

    refresh_file_list(g_flex2);
}
