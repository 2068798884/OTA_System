#include "filesystem.h"
#include "fatfs.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// ====== file_ops_t 实现（对接 FATFS） ======

static void* fatfs_open_dir(const char *path)
{
    DIR *dir = (DIR *)malloc(sizeof(DIR));
    if (!dir) return NULL;

    FRESULT res = f_opendir(dir, path);
    if (res != FR_OK) {
        printf("f_opendir(%s) failed: %d\n", path, res);
        free(dir);
        return NULL;
    }
    return dir;
}

static int fatfs_read_dir(void *handle, file_info_t *info)
{
    DIR *dir = (DIR *)handle;
    FILINFO fno;
    FRESULT res;

    res = f_readdir(dir, &fno);
    if (res != FR_OK || fno.fname[0] == 0) {
        return 0; // 结束或失败
    }

    strncpy(info->name, fno.fname, MAX_FILE_NAME - 1);
    info->name[MAX_FILE_NAME - 1] = '\0';
    info->is_dir = (fno.fattrib & AM_DIR) ? 1 : 0;
    return 1;
}

static void fatfs_close_dir(void *handle)
{
    if (handle) {
        f_closedir((DIR *)handle);
        free(handle);
    }
}

static file_ops_t g_fatfs_ops = {
    .open_dir  = fatfs_open_dir,
    .read_dir  = fatfs_read_dir,
    .close_dir = fatfs_close_dir,
};

file_ops_t* get_fatfs_ops(void)
{
    return &g_fatfs_ops;
}

// ====== 高级文件操作（供 UI 回调调用） ======

void fs_create_file(const char *parent_path, const char *name)
{
    char full_path[MAX_PATH_BUF];
    snprintf(full_path, sizeof(full_path), "%s%s", parent_path, name);

    // 检查文件是否已存在
    FIL fil;
    FRESULT res = f_open(&fil, full_path, FA_CREATE_NEW | FA_WRITE);
    if (res == FR_OK) {
        printf("File created: %s\n", full_path);
        f_close(&fil);
    } else if (res == FR_EXIST) {
        printf("File already exists: %s\n", full_path);
    } else {
        printf("Create file failed: %s, error=%d\n", full_path, res);
    }
}

void fs_create_dir(const char *parent_path, const char *name)
{
    char full_path[MAX_PATH_BUF];
    snprintf(full_path, sizeof(full_path), "%s%s", parent_path, name);

    FRESULT res = f_mkdir(full_path);
    if (res == FR_OK) {
        printf("Directory created: %s\n", full_path);
    } else if (res == FR_EXIST) {
        printf("Directory already exists: %s\n", full_path);
    } else {
        printf("Create directory failed: %s, error=%d\n", full_path, res);
    }
}

void fs_delete_item(const char *parent_path, const char *name)
{
    char full_path[MAX_PATH_BUF];
    snprintf(full_path, sizeof(full_path), "%s%s", parent_path, name);

    // 先尝试删除文件
    FRESULT res = f_unlink(full_path);
    if (res == FR_OK) {
        printf("Deleted: %s\n", full_path);
        return;
    }

    // 如果是目录，递归删除
    if (res == FR_NO_FILE || res == FR_NO_PATH) {
        printf("Not found: %s\n", full_path);
    } else {
        // 可能是目录，尝试递归删除
        printf("Delete with recursive: %s\n", full_path);
        // 使用 fatfs.c 中已有的 delete_directory
        delete_directory(full_path);
    }
}
