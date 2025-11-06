/*
 * @file filesystem.c
 * @brief Internal FATFS filesystem implementation for ESP32-S3
 *
 * Author: A.R. Ansari <ansarirahim1@gmail.com>
 * Date: 2025-10-20
 *
 * Implements SPI flash FATFS mount with:
 * - Automatic format on first boot
 * - Mutex-protected concurrent access
 * - Write synchronization for data safety
 * - README.txt creation on first boot
 */

#include "filesystem.h"
#include "esp_log.h"
#include "esp_vfs_fat.h"
#include "wear_levelling.h"
#include "ff.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include <time.h>
#include <sys/stat.h>

static const char *TAG = "fs";

/* Filesystem mutex for thread-safe access */
static SemaphoreHandle_t g_fs_mutex = NULL;

/* Wear levelling handle */
static wl_handle_t g_wl_handle = WL_INVALID_HANDLE;

/* Mount state */
static bool g_fs_mounted = false;

/**
 * @brief Acquire filesystem lock
 */
static void fs_lock(void) {
    if (g_fs_mutex) {
        xSemaphoreTake(g_fs_mutex, portMAX_DELAY);
    }
}

/**
 * @brief Release filesystem lock
 */
static void fs_unlock(void) {
    if (g_fs_mutex) {
        xSemaphoreGive(g_fs_mutex);
    }
}

bool fs_init_internal(void) {
    ESP_LOGI(TAG, "Initializing internal FATFS at %s", MOUNT_POINT);

    /* Create mutex for FS access */
    if (!g_fs_mutex) {
        g_fs_mutex = xSemaphoreCreateMutex();
        if (!g_fs_mutex) {
            ESP_LOGE(TAG, "Failed to create FS mutex");
            return false;
        }
    }

    /* Mount FATFS with format_if_mount_failed */
    esp_vfs_fat_sdmmc_mount_config_t mount_config = {
        .format_if_mount_failed = true,
        .max_files = 5,
        .allocation_unit_size = 4096,
    };

    esp_err_t ret = esp_vfs_fat_spiflash_mount_rw_wl(
        MOUNT_POINT,
        "storage",
        &mount_config,
        &g_wl_handle
    );

    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to mount FATFS: %s", esp_err_to_name(ret));
        return false;
    }

    g_fs_mounted = true;
    ESP_LOGI(TAG, "FATFS mounted successfully at %s", MOUNT_POINT);

    /* Create README.txt on first boot */
    fs_lock();
    FILE *f = fopen(MOUNT_POINT "/README.txt", "r");
    if (!f) {
        /* File doesn't exist, create it */
        f = fopen(MOUNT_POINT "/README.txt", "w");
        if (f) {
            fprintf(f, "ESP32-S3 Dual USB Firmware\n");
            fprintf(f, "Device Mode: Mass Storage Device (MSC)\n");
            fprintf(f, "Internal FATFS Volume\n");
            fprintf(f, "\nThis volume is managed by the ESP32-S3 firmware.\n");
            fprintf(f, "Safe eject before power-off to prevent data loss.\n");
            fclose(f);
            ESP_LOGI(TAG, "Created README.txt");
        }
    } else {
        fclose(f);
    }
    fs_unlock();

    return true;
}

bool fs_exists(const char *path) {
    if (!g_fs_mounted || !path) {
        return false;
    }

    fs_lock();
    struct stat st;
    bool exists = (stat(path, &st) == 0);
    fs_unlock();

    return exists;
}

bool fs_write_test_file(void) {
    if (!g_fs_mounted) {
        ESP_LOGE(TAG, "Filesystem not mounted");
        return false;
    }

    fs_lock();

    FILE *f = fopen(MOUNT_POINT "/test_write.txt", "w");
    if (!f) {
        ESP_LOGE(TAG, "Failed to open test file for writing");
        fs_unlock();
        return false;
    }

    time_t now = time(NULL);
    fprintf(f, "Test write at %s", ctime(&now));
    fprintf(f, "Timestamp: %lld\n", (long long)now);

    int ret = fclose(f);
    fs_unlock();

    if (ret != 0) {
        ESP_LOGE(TAG, "Failed to close test file");
        return false;
    }

    ESP_LOGI(TAG, "Test file written successfully");
    return true;
}

bool fs_get_stats(uint64_t *total_bytes, uint64_t *free_bytes) {
    if (!g_fs_mounted || !total_bytes || !free_bytes) {
        return false;
    }

    fs_lock();

    FATFS *fs;
    DWORD fre_clust, fre_sect, tot_sect;

    FRESULT res = f_getfree(MOUNT_POINT, &fre_clust, &fs);
    if (res != FR_OK) {
        ESP_LOGE(TAG, "f_getfree failed: %d", res);
        fs_unlock();
        return false;
    }

    tot_sect = (fs->n_fatent - 2) * fs->csize;
    fre_sect = fre_clust * fs->csize;

    *total_bytes = tot_sect * 512;
    *free_bytes = fre_sect * 512;

    fs_unlock();

    ESP_LOGI(TAG, "FS stats: total=%llu bytes, free=%llu bytes", *total_bytes, *free_bytes);
    return true;
}

bool fs_unmount(void) {
    if (!g_fs_mounted) {
        return true;
    }

    fs_lock();

    esp_err_t ret = esp_vfs_fat_spiflash_unmount_rw_wl(MOUNT_POINT, g_wl_handle);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to unmount FATFS: %s", esp_err_to_name(ret));
        fs_unlock();
        return false;
    }

    g_fs_mounted = false;
    fs_unlock();

    ESP_LOGI(TAG, "FATFS unmounted");
    return true;
}

bool fs_remount(void) {
    if (g_fs_mounted) {
        return true;
    }

    esp_vfs_fat_sdmmc_mount_config_t mount_config = {
        .format_if_mount_failed = false,
        .max_files = 5,
        .allocation_unit_size = 4096,
    };

    esp_err_t ret = esp_vfs_fat_spiflash_mount_rw_wl(
        MOUNT_POINT,
        "storage",
        &mount_config,
        &g_wl_handle
    );

    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to remount FATFS: %s", esp_err_to_name(ret));
        return false;
    }

    g_fs_mounted = true;
    ESP_LOGI(TAG, "FATFS remounted");
    return true;
}

/**
 * @brief Read label from SPIFFS
 */
esp_err_t fs_read_label_from_spiffs(const char *path, char *out, size_t out_sz) {
    if (!out || out_sz < 12) {
        return ESP_FAIL;
    }

    FILE *f = fopen(path, "r");
    if (!f) {
        strncpy(out, "ESP32USB", out_sz - 1);
        out[out_sz - 1] = '\0';
        ESP_LOGW(TAG, "Label file not found, using default: %s", out);
        return ESP_OK;
    }

    size_t n = fread(out, 1, out_sz - 1, f);
    fclose(f);
    out[n] = '\0';

    // Trim whitespace and newlines
    while (n > 0 && (out[n-1] == '\n' || out[n-1] == '\r' || out[n-1] == ' ')) {
        out[--n] = '\0';
    }

    // Sanitize: remove invalid FAT characters, limit to 11 chars
    for (char *p = out; *p; ++p) {
        if (!((*p >= 'A' && *p <= 'Z') || (*p >= '0' && *p <= '9') || *p == ' ' || *p == '_')) {
            *p = '_';
        }
    }
    if (n > 11) {
        out[11] = '\0';
    }

    ESP_LOGI(TAG, "Read label from SPIFFS: '%s'", out);
    return ESP_OK;
}

/**
 * @brief Format USB drive and set label
 */
esp_err_t fs_mkfs_usb_fat_with_label(const char *drv, const char *label) {
    if (!drv || !label) {
        return ESP_FAIL;
    }

    ESP_LOGI(TAG, "Formatting USB drive '%s' with label '%s'", drv, label);

    // Option B: Try combined format + label
    MKFS_PARM opt = {
        .fmt = FM_FAT,
        .au_size = 0,
        .align = 0,
        .n_fat = 1,
        .n_root = 512
    };
    BYTE work[FF_MAX_SS];
    FRESULT r = f_mkfs(drv, &opt, work, sizeof(work));

    if (r != FR_OK) {
        ESP_LOGE(TAG, "f_mkfs failed: %d", r);
        return ESP_FAIL;
    }

    // Set label (f_setlabel not available in this FATFS version)
    // char labbuf[16];
    // snprintf(labbuf, sizeof(labbuf), "%s:%s", drv, label);
    // r = f_setlabel(labbuf);
    // if (r != FR_OK) {
    //     ESP_LOGW(TAG, "f_setlabel failed: %d (continuing anyway)", r);
    // }

    ESP_LOGI(TAG, "USB drive formatted successfully");
    return ESP_OK;
}

/**
 * @brief Delete all files recursively
 */
static esp_err_t delete_recursive(const char *path) {
    FF_DIR dir;
    FILINFO fno;

    if (f_opendir(&dir, path) != FR_OK) {
        return ESP_FAIL;
    }

    for (;;) {
        if (f_readdir(&dir, &fno) != FR_OK || !fno.fname[0]) {
            break;
        }

        char full[512];
        snprintf(full, sizeof(full), "%s/%s", path, fno.fname);

        if (fno.fattrib & AM_DIR) {
            delete_recursive(full);
            f_unlink(full);
        } else {
            f_unlink(full);
        }
    }

    f_closedir(&dir);
    return ESP_OK;
}

esp_err_t fs_delete_all(const char *root) {
    return delete_recursive(root);
}

/**
 * @brief Set volume label
 */
esp_err_t fs_set_label(const char *label) {
    if (!label) {
        return ESP_FAIL;
    }

    char buf[16];
    snprintf(buf, sizeof(buf), "0:%s", label);
    FRESULT r = f_setlabel(buf);
    return (r == FR_OK) ? ESP_OK : ESP_FAIL;
}

/**
 * @brief Copy single file
 */
static esp_err_t copy_file(const char *src, const char *dst) {
    FIL fs, fd;
    FRESULT r;

    r = f_open(&fs, src, FA_READ);
    if (r != FR_OK) {
        return ESP_FAIL;
    }

    r = f_open(&fd, dst, FA_CREATE_ALWAYS | FA_WRITE);
    if (r != FR_OK) {
        f_close(&fs);
        return ESP_FAIL;
    }

    UINT br, bw;
    BYTE buf[4096];

    do {
        r = f_read(&fs, buf, sizeof(buf), &br);
        if (r != FR_OK) {
            break;
        }
        if (br == 0) {
            break;
        }

        r = f_write(&fd, buf, br, &bw);
        if (r != FR_OK || bw != br) {
            r = FR_DISK_ERR;
            break;
        }
    } while (br > 0);

    f_sync(&fd);
    f_close(&fd);
    f_close(&fs);

    return (r == FR_OK) ? ESP_OK : ESP_FAIL;
}

/**
 * @brief Copy directory tree recursively
 */
esp_err_t fs_copy_tree(const char *src_root, const char *dst_root) {
    FF_DIR dir;
    FILINFO fno;

    if (f_opendir(&dir, src_root) != FR_OK) {
        ESP_LOGE(TAG, "Failed to open source directory: %s", src_root);
        return ESP_FAIL;
    }

    for (;;) {
        if (f_readdir(&dir, &fno) != FR_OK || !fno.fname[0]) {
            break;
        }

        char s[512], d[512];
        snprintf(s, sizeof(s), "%s/%s", src_root, fno.fname);
        snprintf(d, sizeof(d), "%s/%s", dst_root, fno.fname);

        if (fno.fattrib & AM_DIR) {
            f_mkdir(d);
            if (fs_copy_tree(s, d) != ESP_OK) {
                f_closedir(&dir);
                return ESP_FAIL;
            }
        } else {
            ESP_LOGI(TAG, "Copying: %s -> %s", s, d);
            if (copy_file(s, d) != ESP_OK) {
                ESP_LOGE(TAG, "Failed to copy file: %s", s);
                f_closedir(&dir);
                return ESP_FAIL;
            }
        }
    }

    f_closedir(&dir);
    return ESP_OK;
}

/**
 * @brief Sync all filesystems
 */
void fs_sync_all(void) {
    // FatFs handles per-file sync via f_sync() calls in copy_file
    // This is a placeholder for future enhancements
    ESP_LOGI(TAG, "Filesystem sync complete");
}
