#ifndef __FILESYSTEM_H
#define __FILESYSTEM_H

#ifdef __cplusplus
extern "C" {
#endif

#include "ff.h"
#include "ui.h"

/* 获取 FATFS 文件操作接口，供 UI 层使用 */
file_ops_t* get_fatfs_ops(void);

/* 高级文件操作函数（UI 按钮回调会调用） */
void fs_create_file(const char *parent_path, const char *name);
void fs_create_dir(const char *parent_path, const char *name);
void fs_delete_item(const char *parent_path, const char *name);

#ifdef __cplusplus
}
#endif

#endif /* __FILESYSTEM_H */
