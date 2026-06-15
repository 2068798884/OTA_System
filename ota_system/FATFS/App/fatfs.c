/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file   fatfs.c
  * @brief  Code for fatfs applications
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
  
#include <stdio.h>
#include <string.h>
/* USER CODE END Header */
#include "fatfs.h"

uint8_t retSD;    /* Return value for SD */
char SDPath[4];   /* SD logical drive path */
FATFS SDFatFS;    /* File system object for SD logical drive */
FIL SDFile;       /* File object for SD */

/* USER CODE BEGIN Variables */

/* USER CODE END Variables */

void MX_FATFS_Init(void)
{
  /*## FatFS: Link the SD driver ###########################*/
  retSD = FATFS_LinkDriver(&SD_Driver, SDPath);

  /* USER CODE BEGIN Init */
    FRESULT fre;
  fre = f_mount(&SDFatFS, SDPath, 1);
    if (fre != FR_OK) {
        printf("Mount failed, error code: %d\n", fre);
    } else {
        printf("Mount success\n");
    }
  /* additional user code for init */
  /* USER CODE END Init */
}

/**
  * @brief  Gets Time from RTC
  * @param  None
  * @retval Time in DWORD
  */
DWORD get_fattime(void)
{
  /* USER CODE BEGIN get_fattime */
  return 0;
  /* USER CODE END get_fattime */
}

/* USER CODE BEGIN Application */

FRESULT list_directory(const char* path)
{
    DIR dir;
    FILINFO fno;
    FRESULT res = f_opendir(&dir, path);
    if (res != FR_OK) {
        printf("Open dir '%s' failed: %d\n", path, res);
        return res;
    }

    printf("=== Directory: %s ===\n", path);
    while (1) {
        res = f_readdir(&dir, &fno);
        if (res != FR_OK || fno.fname[0] == 0) break;

        if (fno.fattrib & AM_DIR) {
            printf("[DIR]  %s\n", fno.fname);
        } else {
            printf("[FILE] %s  (%lu bytes)\n", fno.fname, fno.fsize);
        }
    }
    f_closedir(&dir);
    printf("=== End of listing ===\n");
    return FR_OK;
}

FRESULT create_file(const char* path, const char* content)
{
    UINT bw;
	FRESULT res;
//	res = f_open(&SDFile, path, FA_READ);
//	if (res == FR_OK) {
//        printf("File '%s' is existing\r\n", path);
//        return res;
//    }
    res = f_open(&SDFile, path, FA_CREATE_NEW | FA_WRITE | FA_READ);
    if (res != FR_OK) {
        printf("Create file '%s' failed: %d\n", path, res);
        return res;
    }

    if (content != NULL) {
        size_t len = strlen(content);
        res = f_write(&SDFile, content, len, &bw);
        if (res == FR_OK && bw == len) {
            printf("Written %d bytes to '%s'\n", bw, path);
        } else {
            printf("Write to '%s' failed: %d\n", path, res);
        }
    } else {
        printf("Created empty file '%s'\n", path);
    }
    f_close(&SDFile);
    return res;
}

FRESULT create_directory(const char* path)
{
    FRESULT res = f_mkdir(path);
    if (res == FR_OK) {
        printf("Directory '%s' created\n", path);
    } else {
        printf("Create dir '%s' failed: %d\n", path, res);
    }
    return res;
}

FRESULT delete_file(const char* path)
{
    FRESULT res = f_unlink(path);
    if (res == FR_OK) {
        printf("File '%s' deleted\n", path);
    } else {
        printf("Delete file '%s' failed: %d\n", path, res);
    }
    return res;
}

static FRESULT delete_directory_recursive(const char* path)
{
    DIR dir;
    FILINFO fno;
    FRESULT res;
    char fullpath[256];

    res = f_opendir(&dir, path);
    if (res != FR_OK) return res;

    while (1) {
        res = f_readdir(&dir, &fno);
        if (res != FR_OK || fno.fname[0] == 0) break;

        if (strcmp(fno.fname, ".") == 0 || strcmp(fno.fname, "..") == 0) continue;

        snprintf(fullpath, sizeof(fullpath), "%s/%s", path, fno.fname);

        if (fno.fattrib & AM_DIR) {
            res = delete_directory_recursive(fullpath);
            if (res != FR_OK) break;
            res = f_unlink(fullpath);
            if (res != FR_OK) break;
        } else {

            res = f_unlink(fullpath);
            if (res != FR_OK) break;
        }
    }
    f_closedir(&dir);
    return res;
}


FRESULT delete_directory(const char* path)
{
    FRESULT res = delete_directory_recursive(path);
    if (res == FR_OK) {
        res = f_unlink(path);
        if (res == FR_OK) {
            printf("Directory '%s' and all contents deleted\n", path);
        } else {
            printf("Delete directory '%s' itself failed: %d\n", path, res);
        }
    } else {
        printf("Delete directory '%s' failed: %d\n", path, res);
    }
    return res;
}

FRESULT format_sd_card(const char* drive)
{
    FRESULT res;
    res = f_mkfs(drive, 1, 0);
    if (res != FR_OK) {
        printf("Format %s failed: %d\n", drive, res);
        return res;
    }
    printf("Format %s success (FAT32)\n", drive);

    res = f_mount(&SDFatFS, drive, 1);
    if (res == FR_OK) {
        printf("Re-mounted %s\n", drive);
    } else {
        printf("Re-mount after format failed: %d\n", res);
    }
    return res;
}

FRESULT read_file_to_buffer(const char* path, void* buf, size_t buf_size, size_t* out_size)
{
    FRESULT res;
    UINT br;
    size_t total = 0;

    res = f_open(&SDFile, path, FA_READ);
    if (res != FR_OK) {
        return res;
    }

    while (total < buf_size) {
        size_t to_read = buf_size - total;
        if (to_read > 512) to_read = 512; 
        res = f_read(&SDFile, (uint8_t*)buf + total, to_read, &br);
        if (res != FR_OK || br == 0) break;
        total += br;
    }

    f_close(&SDFile);
    if (out_size) *out_size = total;
    return res;
}

FRESULT read_file(const char* path)
{
    FRESULT res;
    UINT br;
    char buf[64];   
    res = f_open(&SDFile, path, FA_READ);
    if (res != FR_OK) {
        printf("Open file '%s' failed: %d\n", path, res);
        return res;
    }

    printf("=== File: %s ===\n", path);
    while (1) {
        res = f_read(&SDFile, buf, sizeof(buf) - 1, &br);
        if (res != FR_OK || br == 0) break;
        buf[br] = '\0';   
        printf("%s", buf);
    }
    if (res != FR_OK) {
        printf("\nRead file error: %d\n", res);
    }
    printf("\n=== End of file ===\n");

    f_close(&SDFile);
    return res;
}

/* USER CODE END Application */
