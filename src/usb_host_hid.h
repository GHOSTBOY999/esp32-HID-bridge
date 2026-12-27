#pragma once
#include <Arduino.h>
#include <EspUsbHost.h>
#include <Preferences.h>
#include "ble_hid_bridge.h"

class UsbHidBridge : public EspUsbHost {
public:
    explicit UsbHidBridge(BleHidBridge* bleBridge);
    void initSettings();

    // Коллбэки EspUsbHost
    void onKeyboard(hid_keyboard_report_t report, hid_keyboard_report_t last_report) override;
    void onMouse(hid_mouse_report_t report, uint8_t last_buttons) override;

private:
    BleHidBridge* ble;
    Preferences prefs;

    float dpiMultiplier = 1.0f;
    bool naturalScroll = true;
    bool swapCtrlGui = false;

    // Аккумуляторы дробного остатка для плавного масштабирования DPI
    float accumX = 0.0f;
    float accumY = 0.0f;

    void saveSettings();
    void handleHotkeys(const hid_keyboard_report_t& report, const hid_keyboard_report_t& last_report);
    bool isKeyPressedNow(uint8_t key, const hid_keyboard_report_t& report, const hid_keyboard_report_t& last_report);
    uint8_t remapModifiers(uint8_t mod) const;
};
