idf_component_register(SRCS
    "main.c"
    "usb_device.c"
    "usb_host.c"
    "filesystem.c"
    "led_control.c"
    "usb_host_automator.c"
INCLUDE_DIRS "."
REQUIRES esp_tinyusb)
