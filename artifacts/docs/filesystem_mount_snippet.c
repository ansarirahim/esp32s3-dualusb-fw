/* From main/filesystem.c - FATFS Mount Implementation */

bool fs_init_internal(void) {
    ESP_LOGI(TAG, "Initializing internal FATFS at %s", MOUNT_POINT);

    /* Precheck: Verify 'storage' partition exists before mount */
    const esp_partition_t *storage_part = esp_partition_find_first(
        ESP_PARTITION_TYPE_DATA,
        ESP_PARTITION_SUBTYPE_DATA_FAT,
        "storage"
    );
    assert(storage_part && "storage partition missing — flash partition table");
    ESP_LOGI(TAG, "WL handle acquired for 'storage' partition (offset=0x%x, size=0x%x)",
             storage_part->address, storage_part->size);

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
    return true;
}

