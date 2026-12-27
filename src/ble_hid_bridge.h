#pragma once
#include <Arduino.h>
#include <NimBLEDevice.h>
#include <NimBLEHIDDevice.h>
#include <HIDTypes.h>
#include <HIDKeyboardTypes.h>

class BleHidBridge {
public:
    void begin(const char* deviceName, const char* manufacturer);
    bool isConnected() const;

    // Отправка состояния клавиатуры (модификаторы + массив до 6 скан-кодов)
    void sendKeyboardReport(uint8_t modifiers, const uint8_t keycodes[6]);

    // Отправка состояния мыши (кнопки, dx, dy, колесо)
    void sendMouseReport(uint8_t buttons, int8_t dx, int8_t dy, int8_t wheel);

private:
    NimBLEHIDDevice* hid = nullptr;
    NimBLECharacteristic* inputKeyboard = nullptr;
    NimBLECharacteristic* inputMouse = nullptr;
    NimBLEServer* server = nullptr;
    bool connected = false;

    friend class BridgeServerCallbacks;
};
