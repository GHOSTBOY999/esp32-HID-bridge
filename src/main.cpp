#include <Arduino.h>
#include "config.h"
#include "ble_hid_bridge.h"
#include "usb_host_hid.h"

BleHidBridge bleBridge;
UsbHidBridge usbHost(&bleBridge);

void setup() {
    Serial.begin(115200);
    delay(500);
    Serial.println("\n=== ESP32-S3 USB-to-BLE HID Bridge ===");

    usbHost.initSettings();
    bleBridge.begin(BLE_DEVICE_NAME, BLE_MANUFACTURER);

    // Запуск аппаратного USB Host на GPIO 19 (D-) и GPIO 20 (D+)
    usbHost.begin();
    usbHost.setHIDLocal(HID_LOCAL_International);

    Serial.println("[READY] Connect USB hub with keyboard/mouse to the native USB port.");
    Serial.println("[HOTKEYS] Ctrl+Alt+F9 (Swap Ctrl/Cmd) | F10 (Scroll dir) | F11/F12 (DPI -/+)");
}

void loop() {
    usbHost.task();
}
