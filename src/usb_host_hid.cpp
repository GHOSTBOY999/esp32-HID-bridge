#include "usb_host_hid.h"
#include "config.h"

UsbHidBridge::UsbHidBridge(BleHidBridge* bleBridge) : ble(bleBridge) {}

void UsbHidBridge::initSettings() {
    prefs.begin("hid_bridge", false);
    dpiMultiplier = prefs.getFloat("dpi", DEFAULT_DPI_MULTIPLIER);
    naturalScroll = prefs.getBool("nat_scroll", DEFAULT_NATURAL_SCROLL);
    swapCtrlGui   = prefs.getBool("swap_cg", DEFAULT_SWAP_CTRL_GUI);

    Serial.printf("[CFG] DPI=%.1fx | NaturalScroll=%s | SwapCtrlGui=%s\n",
                  dpiMultiplier,
                  naturalScroll ? "ON" : "OFF",
                  swapCtrlGui ? "ON" : "OFF");
}

void UsbHidBridge::saveSettings() {
    prefs.putFloat("dpi", dpiMultiplier);
    prefs.putBool("nat_scroll", naturalScroll);
    prefs.putBool("swap_cg", swapCtrlGui);
}

bool UsbHidBridge::isKeyPressedNow(uint8_t key, const hid_keyboard_report_t& report, const hid_keyboard_report_t& last_report) {
    bool inCurrent = false;
    bool inLast = false;
    for (int i = 0; i < 6; i++) {
        if (report.keycode[i] == key) inCurrent = true;
        if (last_report.keycode[i] == key) inLast = true;
    }
    return inCurrent && !inLast;
}

void UsbHidBridge::handleHotkeys(const hid_keyboard_report_t& report, const hid_keyboard_report_t& last_report) {
    // Горячие клавиши срабатывают с зажатыми Ctrl + Alt (0x01 | 0x04 = 0x05)
    bool ctrlAltHeld = (report.modifier & 0x01) && (report.modifier & 0x04);
    if (!ctrlAltHeld) return;

    bool changed = false;

    if (isKeyPressedNow(HID_KEY_F9, report, last_report)) {
        swapCtrlGui = !swapCtrlGui;
        Serial.printf("[HOTKEY] Swap Ctrl<->Cmd: %s\n", swapCtrlGui ? "ON" : "OFF");
        changed = true;
    }
    if (isKeyPressedNow(HID_KEY_F10, report, last_report)) {
        naturalScroll = !naturalScroll;
        Serial.printf("[HOTKEY] Natural Scroll: %s\n", naturalScroll ? "ON" : "OFF");
        changed = true;
    }
    if (isKeyPressedNow(HID_KEY_F11, report, last_report)) {
        dpiMultiplier = max(DPI_MIN, dpiMultiplier - DPI_STEP);
        Serial.printf("[HOTKEY] DPI: %.1fx\n", dpiMultiplier);
        changed = true;
    }
    if (isKeyPressedNow(HID_KEY_F12, report, last_report)) {
        dpiMultiplier = min(DPI_MAX, dpiMultiplier + DPI_STEP);
        Serial.printf("[HOTKEY] DPI: %.1fx\n", dpiMultiplier);
        changed = true;
    }

    if (changed) saveSettings();
}

uint8_t UsbHidBridge::remapModifiers(uint8_t mod) const {
    if (!swapCtrlGui) return mod;

    // Меняем биты Left Ctrl (bit 0) и Left GUI/Cmd (bit 3)
    uint8_t out = mod & ~((1 << 0) | (1 << 3));
    if (mod & (1 << 0)) out |= (1 << 3);
    if (mod & (1 << 3)) out |= (1 << 0);
    return out;
}

void UsbHidBridge::onKeyboard(hid_keyboard_report_t report, hid_keyboard_report_t last_report) {
    handleHotkeys(report, last_report);

    uint8_t mod = remapModifiers(report.modifier);
    ble->sendKeyboardReport(mod, report.keycode);

#if DEBUG_HID_EVENTS
    Serial.printf("[KB] mod=0x%02X keys=[%02X %02X %02X %02X %02X %02X]\n",
                  mod,
                  report.keycode[0], report.keycode[1], report.keycode[2],
                  report.keycode[3], report.keycode[4], report.keycode[5]);
#endif
}

void UsbHidBridge::onMouse(hid_mouse_report_t report, uint8_t last_buttons) {
    (void)last_buttons;

    // Масштабирование DPI с накоплением дробного остатка
    accumX += static_cast<float>(report.x) * dpiMultiplier;
    accumY += static_cast<float>(report.y) * dpiMultiplier;

    int32_t outX = static_cast<int32_t>(accumX);
    int32_t outY = static_cast<int32_t>(accumY);

    accumX -= static_cast<float>(outX);
    accumY -= static_cast<float>(outY);

    int8_t clampedX = static_cast<int8_t>(constrain(outX, -127, 127));
    int8_t clampedY = static_cast<int8_t>(constrain(outY, -127, 127));

    int8_t wheel = naturalScroll ? -report.wheel : report.wheel;

    ble->sendMouseReport(report.buttons, clampedX, clampedY, wheel);

#if DEBUG_HID_EVENTS
    Serial.printf("[MOUSE] btn=%u dx=%d dy=%d wheel=%d (dpi=%.1fx)\n",
                  report.buttons, clampedX, clampedY, wheel, dpiMultiplier);
#endif
}
