idf_component_register(SRCS
    "main.c"
    "usb_device.c"
    "usb_host.c"
    "usb_host_prepare.c"
    "usb_mode.c"
    "filesystem.c"
    "led_control.c"
    "led_autoprobe.c"
    "usb_host_automator.c"
INCLUDE_DIRS "."
REQUIRES esp_tinyusb usb nvs_flash fatfs wear_levelling esp_driver_rmt)
