#include "ble_hid_bridge.h"

// Комбинированный HID-дескриптор: Report ID 1 (Клавиатура) + Report ID 2 (Мышь)
static const uint8_t HID_REPORT_MAP[] = {
    // 1. Клавиатура (Report ID = 1)
    0x05, 0x01,        // Usage Page (Generic Desktop)
    0x09, 0x06,        // Usage (Keyboard)
    0xA1, 0x01,        // Collection (Application)
    0x85, 0x01,        //   Report ID (1)
    0x05, 0x07,        //   Usage Page (Key Codes)
    0x19, 0xE0,        //   Usage Minimum (224 - Left Control)
    0x29, 0xE7,        //   Usage Maximum (231 - Right GUI)
    0x15, 0x00,        //   Logical Minimum (0)
    0x25, 0x01,        //   Logical Maximum (1)
    0x75, 0x01,        //   Report Size (1)
    0x95, 0x08,        //   Report Count (8)
    0x81, 0x02,        //   Input (Data, Variable, Absolute) - Модификаторы
    0x95, 0x01,        //   Report Count (1)
    0x75, 0x08,        //   Report Size (8)
    0x81, 0x01,        //   Input (Constant) - Зарезервированный байт
    0x95, 0x06,        //   Report Count (6)
    0x75, 0x08,        //   Report Size (8)
    0x15, 0x00,        //   Logical Minimum (0)
    0x25, 0x65,        //   Logical Maximum (101)
    0x05, 0x07,        //   Usage Page (Key Codes)
    0x19, 0x00,        //   Usage Minimum (0)
    0x29, 0x65,        //   Usage Maximum (101)
    0x81, 0x00,        //   Input (Data, Array) - 6 одновременных клавиш
    0xC0,              // End Collection

    // 2. Мышь (Report ID = 2)
    0x05, 0x01,        // Usage Page (Generic Desktop)
    0x09, 0x02,        // Usage (Mouse)
    0xA1, 0x01,        // Collection (Application)
    0x85, 0x02,        //   Report ID (2)
    0x09, 0x01,        //   Usage (Pointer)
    0xA1, 0x00,        //   Collection (Physical)
    0x05, 0x09,        //     Usage Page (Button)
    0x19, 0x01,        //     Usage Minimum (1)
    0x29, 0x03,        //     Usage Maximum (3)
    0x15, 0x00,        //     Logical Minimum (0)
    0x25, 0x01,        //     Logical Maximum (1)
    0x95, 0x03,        //     Report Count (3)
    0x75, 0x01,        //     Report Size (1)
    0x81, 0x02,        //     Input (Data, Variable, Absolute) - Кнопки
    0x95, 0x01,        //     Report Count (1)
    0x75, 0x05,        //     Report Size (5)
    0x81, 0x01,        //     Input (Constant) - Дополнение до байта
    0x05, 0x01,        //     Usage Page (Generic Desktop)
    0x09, 0x30,        //     Usage (X)
    0x09, 0x31,        //     Usage (Y)
    0x09, 0x38,        //     Usage (Wheel)
    0x15, 0x81,        //     Logical Minimum (-127)
    0x25, 0x7F,        //     Logical Maximum (127)
    0x75, 0x08,        //     Report Size (8)
    0x95, 0x03,        //     Report Count (3)
    0x81, 0x06,        //     Input (Data, Variable, Relative)
    0xC0,              //   End Collection
    0xC0               // End Collection
};

class BridgeServerCallbacks : public NimBLEServerCallbacks {
public:
    explicit BridgeServerCallbacks(BleHidBridge* parent) : bridge(parent) {}

    void onConnect(NimBLEServer* pServer) override {
        bridge->connected = true;
        Serial.println("[BLE] iPhone connected");
    }

    void onDisconnect(NimBLEServer* pServer) override {
        bridge->connected = false;
        Serial.println("[BLE] Disconnected, restarting advertising...");
        NimBLEDevice::startAdvertising();
    }

private:
    BleHidBridge* bridge;
};

void BleHidBridge::begin(const char* deviceName, const char* manufacturer) {
    NimBLEDevice::init(deviceName);
    NimBLEDevice::setSecurityAuth(BLE_SM_PAIR_AUTHREQ_BOND);

    server = NimBLEDevice::createServer();
    server->setCallbacks(new BridgeServerCallbacks(this));

    hid = new NimBLEHIDDevice(server);
    inputKeyboard = hid->inputReport(1);
    inputMouse = hid->inputReport(2);

    hid->manufacturer()->setValue(manufacturer);
    hid->pnp(0x02, 0x05AC, 0x024F, 0x0110); // Совместимые ID для iOS
    hid->hidInfo(0x00, 0x01);

    hid->reportMap((uint8_t*)HID_REPORT_MAP, sizeof(HID_REPORT_MAP));
    hid->setBatteryLevel(100);
    hid->startServices();

    NimBLEAdvertising* advertising = server->getAdvertising();
    advertising->setAppearance(HID_KEYBOARD);
    advertising->addServiceUUID(hid->hidService()->getUUID());
    advertising->setScanResponse(true);
    advertising->start();

    Serial.printf("[BLE] Advertising as '%s'\n", deviceName);
}

bool BleHidBridge::isConnected() const {
    return connected;
}

void BleHidBridge::sendKeyboardReport(uint8_t modifiers, const uint8_t keycodes[6]) {
    if (!connected || !inputKeyboard) return;
    uint8_t report[8] = {0};
    report[0] = modifiers;
    report[1] = 0x00;
    memcpy(&report[2], keycodes, 6);
    inputKeyboard->setValue(report, sizeof(report));
    inputKeyboard->notify();
}

void BleHidBridge::sendMouseReport(uint8_t buttons, int8_t dx, int8_t dy, int8_t wheel) {
    if (!connected || !inputMouse) return;
    uint8_t report[4] = {
        buttons,
        static_cast<uint8_t>(dx),
        static_cast<uint8_t>(dy),
        static_cast<uint8_t>(wheel)
    };
    inputMouse->setValue(report, sizeof(report));
    inputMouse->notify();
}
