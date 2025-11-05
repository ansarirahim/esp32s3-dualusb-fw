idf_component_register(SRCS
    "main.c"
    "usb_device.c"
    "usb_host.c"
    "filesystem.c"
    "led_control.c"
    "led_autoprobe.c"
INCLUDE_DIRS "."
REQUIRES esp_tinyusb led_strip nvs_flash)
