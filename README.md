# esp32-HID-bridge
USB-to-BLE HID Bridge for ESP32-S3 (N16R8): turns wired USB keyboards and mice into a wireless Bluetooth LE device for iOS, Android, and PC.
ESP32-S3 USB-to-BLE HID Bridge

A lightweight firmware for the ESP32-S3 (N16R8) that acts as a hardware bridge between wired USB peripherals and Bluetooth Low Energy (BLE) hosts. By reading input from a standard USB keyboard and mouse via the native USB OTG port, the ESP32-S3 forwards all keystrokes and cursor movements wirelessly as a BLE HID device.

Key Features:

Wired-to-Wireless Bridge: Connects standard USB keyboards and mice to iPhone, iPad, or any BLE-enabled device (works seamlessly with iOS AssistiveTouch).

Dual-Port Architecture: Uses the native USB port (GPIO 19 / 20) for USB Host peripherals while keeping the UART port free for flashing and serial debugging.

Custom Hardware Support: Configured specifically for ESP32-S3 N16R8 (16 MB Flash, 8 MB OPI PSRAM) using the Arduino framework and PlatformIO.

Очень краткий вариант (в одну строку)
