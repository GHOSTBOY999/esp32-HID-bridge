#pragma once
#include <Arduino.h>

// Имя устройства в настройках Bluetooth на iPhone
#define BLE_DEVICE_NAME "ESP32-S3 HID Bridge"
#define BLE_MANUFACTURER "DIY"

// Диапазон множителя скорости мыши (DPI)
#define DPI_MIN 0.4f
#define DPI_MAX 3.0f
#define DPI_STEP 0.2f
#define DEFAULT_DPI_MULTIPLIER 1.0f

// Направление скролла (true = инвертированное / Natural как в iOS/macOS)
#define DEFAULT_NATURAL_SCROLL true

// Менять местами Left Ctrl и Left Cmd/GUI для привычных шорткатов (Cmd+C / Cmd+V)
#define DEFAULT_SWAP_CTRL_GUI false

// Включить вывод сырых HID-событий в Serial
#define DEBUG_HID_EVENTS false

// Коды клавиш USB HID для горячих клавиш настройки на лету
#define HID_KEY_F9   0x42  // Переключить Swap Ctrl <-> Cmd
#define HID_KEY_F10  0x43  // Переключить Natural Scroll
#define HID_KEY_F11  0x44  // Уменьшить DPI (-0.2x)
#define HID_KEY_F12  0x45  // Увеличить DPI (+0.2x)
