#pragma once

#include <Arduino.h>

#define FREEINK_LOG_TRANSPORT_SERIAL 0
#define FREEINK_LOG_TRANSPORT_USB_CDC_WRITE 1
#define FREEINK_LOG_TRANSPORT_ROM_PRINTF 2
// Keep this compatibility shim's feature contract in step with FreeInk's
// BoardConfig defaults.  The simulator implements the user-visible X4 Pro
// hardware through host backends (filesystem, clock, touch, and frontlight),
// so the firmware must see the same capabilities it sees on the reader.
#if defined(SIMULATOR_DEVICE_STICKY)
#define FREEINK_LOG_TRANSPORT FREEINK_LOG_TRANSPORT_ROM_PRINTF
#else
#define FREEINK_LOG_TRANSPORT FREEINK_LOG_TRANSPORT_SERIAL
#endif
#define FREEINK_SERIAL_HAS_TX_TIMEOUT 1

// Metalio E-INK4 Plus (ESP32-S31, 1216x684, FT6336U touch, cover Home/Back/Next
// keys, volume keys, warm/cool frontlight, BQ27220, PCF8563, 4-bit SDMMC).
// FREEINK_DEVICE_METALIO_PLUS stays undefined: in the firmware it selects the
// Plus hardware drivers, which the simulator replaces. A firmware env may also
// define SIMULATOR_DEVICE_X4_PRO for its own X4 Pro simulator hooks (Home key,
// frontlight); this profile is checked first and wins.
#if defined(SIMULATOR_DEVICE_METALIO_PLUS)
#define FREEINK_DEVICE_X4 0
#define FREEINK_DEVICE_X3 0
#define FREEINK_DEVICE_X4PRO 0
#define FREEINK_DEVICE_X4CLASSIC 0
#define FREEINK_DEVICE_STICKY 0
#define FREEINK_SIM_METALIO_PLUS 1
#elif defined(SIMULATOR_DEVICE_STICKY)
#define FREEINK_DEVICE_X4 0
#define FREEINK_DEVICE_X3 0
#define FREEINK_DEVICE_X4PRO 0
#define FREEINK_DEVICE_X4CLASSIC 0
#define FREEINK_DEVICE_STICKY 1
#elif defined(SIMULATOR_DEVICE_X4_PRO)
#define FREEINK_DEVICE_X4 0
#define FREEINK_DEVICE_X3 0
#define FREEINK_DEVICE_X4PRO 1
#define FREEINK_DEVICE_X4CLASSIC 0
#define FREEINK_DEVICE_STICKY 0
#elif defined(SIMULATOR_DEVICE_X4_CLASSIC)
#define FREEINK_DEVICE_X4 0
#define FREEINK_DEVICE_X3 0
#define FREEINK_DEVICE_X4PRO 0
#define FREEINK_DEVICE_X4CLASSIC 1
#define FREEINK_DEVICE_STICKY 0
#elif defined(SIMULATOR_DEVICE_X3)
#define FREEINK_DEVICE_X4 0
#define FREEINK_DEVICE_X3 1
#define FREEINK_DEVICE_X4PRO 0
#define FREEINK_DEVICE_X4CLASSIC 0
#define FREEINK_DEVICE_STICKY 0
#else
#define FREEINK_DEVICE_X4 1
#define FREEINK_DEVICE_X3 0
#define FREEINK_DEVICE_X4PRO 0
#define FREEINK_DEVICE_X4CLASSIC 0
#define FREEINK_DEVICE_STICKY 0
#endif

// Keep the simulator's BoardConfig contract aligned with the FreeInk SDK.
// Firmware uses these family flags for compile-time resource choices, while
// the simulator selects a single device profile above.
#define FREEINK_MCU_C3 (FREEINK_DEVICE_X3 || FREEINK_DEVICE_X4)
#define FREEINK_MCU_S3 \
  (FREEINK_DEVICE_X4PRO || FREEINK_DEVICE_X4CLASSIC || FREEINK_DEVICE_STICKY)
#define FREEINK_MCU_ESP32 0
#ifndef FREEINK_SIM_METALIO_PLUS
#define FREEINK_SIM_METALIO_PLUS 0
#endif
#define FREEINK_MCU_S31 (FREEINK_SIM_METALIO_PLUS)

#define FREEINK_CAP_TOUCH (FREEINK_SIM_METALIO_PLUS || FREEINK_DEVICE_STICKY || FREEINK_DEVICE_X4PRO)
#define FREEINK_CAP_FRONTLIGHT (FREEINK_SIM_METALIO_PLUS || FREEINK_DEVICE_X4PRO)
#define FREEINK_CAP_WARMLIGHT (FREEINK_SIM_METALIO_PLUS || FREEINK_DEVICE_X4PRO)
// USB Drive is enabled for the X4 Pro and X4 Classic simulator environments
// and is backed by the host filesystem rather than a physical USB-MSC controller.
#define FREEINK_CAP_USB_MSC (FREEINK_DEVICE_X4PRO || FREEINK_DEVICE_X4CLASSIC)
#define FREEINK_BATTERY_I2C_GAUGE \
  (FREEINK_SIM_METALIO_PLUS || FREEINK_DEVICE_X3 || FREEINK_DEVICE_STICKY || FREEINK_DEVICE_X4PRO || \
   FREEINK_DEVICE_X4CLASSIC)
#define FREEINK_CAP_RTC \
  (FREEINK_SIM_METALIO_PLUS || FREEINK_DEVICE_X3 || FREEINK_DEVICE_STICKY || FREEINK_DEVICE_X4PRO || \
   FREEINK_DEVICE_X4CLASSIC)
#define FREEINK_CAP_TEMP_HUMIDITY (FREEINK_DEVICE_STICKY)
#define FREEINK_CAP_IMU (FREEINK_DEVICE_X3 || FREEINK_DEVICE_STICKY || FREEINK_DEVICE_X4CLASSIC)
#define FREEINK_CAP_COLOR 0
#define FREEINK_CAP_AUDIO 0
#define FREEINK_CAP_MIC (FREEINK_DEVICE_STICKY)
#define FREEINK_CAP_BUZZER (FREEINK_DEVICE_STICKY)
#define FREEINK_CAP_LED 0
#define FREEINK_SD_SDMMC (FREEINK_SIM_METALIO_PLUS || FREEINK_DEVICE_X4PRO || FREEINK_DEVICE_X4CLASSIC)

namespace BoardConfig {

enum class Board {
  XteinkX4,
  XteinkX3,
  XteinkX4Pro,
  XteinkX4Classic,
  Sticky,
  MetalioPlus,
};

struct BoardProfile {
  Board board;
  const char *name;
};

inline constexpr BoardProfile XTEINK_X4 = {Board::XteinkX4, "xteink_x4"};
inline constexpr BoardProfile XTEINK_X3 = {Board::XteinkX3, "xteink_x3"};
inline constexpr BoardProfile XTEINK_X4_PRO = {Board::XteinkX4Pro,
                                               "xteink_x4_pro"};
inline constexpr BoardProfile XTEINK_X4_CLASSIC = {Board::XteinkX4Classic,
                                                   "xteink_x4_classic"};
inline constexpr BoardProfile STICKY = {Board::Sticky, "sticky"};
inline constexpr BoardProfile METALIO_PLUS = {Board::MetalioPlus,
                                              "metalio_plus"};

#if defined(SIMULATOR_DEVICE_METALIO_PLUS)
inline BoardProfile ACTIVE = METALIO_PLUS;
#elif defined(SIMULATOR_DEVICE_STICKY)
inline BoardProfile ACTIVE = STICKY;
#elif defined(SIMULATOR_DEVICE_X4_PRO)
inline BoardProfile ACTIVE = XTEINK_X4_PRO;
#elif defined(SIMULATOR_DEVICE_X4_CLASSIC)
inline BoardProfile ACTIVE = XTEINK_X4_CLASSIC;
#elif defined(SIMULATOR_DEVICE_X3)
inline BoardProfile ACTIVE = XTEINK_X3;
#else
inline BoardProfile ACTIVE = XTEINK_X4;
#endif

inline bool selectDevice(Board board) {
  switch (board) {
  case Board::XteinkX4:
    ACTIVE = XTEINK_X4;
    return true;
  case Board::XteinkX3:
    ACTIVE = XTEINK_X3;
    return true;
  case Board::XteinkX4Pro:
    ACTIVE = XTEINK_X4_PRO;
    return true;
  case Board::XteinkX4Classic:
    ACTIVE = XTEINK_X4_CLASSIC;
    return true;
  case Board::Sticky:
    ACTIVE = STICKY;
    return true;
  case Board::MetalioPlus:
    ACTIVE = METALIO_PLUS;
    return true;
  }
  return false;
}

inline bool isX4Pro() { return ACTIVE.board == Board::XteinkX4Pro; }
inline bool isX4Classic() { return ACTIVE.board == Board::XteinkX4Classic; }
inline bool isSticky() { return ACTIVE.board == Board::Sticky; }
inline bool isMetalioPlus() { return ACTIVE.board == Board::MetalioPlus; }
inline bool hasTouch() { return isX4Pro() || isSticky() || isMetalioPlus(); }
// The Plus's cover Home key reaches the firmware as the touch Home key.
inline bool hasHomeKey() { return isX4Pro() || isMetalioPlus(); }
inline bool hasPwmFrontlight() { return isX4Pro() || isMetalioPlus(); }

inline auto &serialTransport() {
  static HWCDC transport;
  return transport;
}

inline void holdPowerRails() {}

} // namespace BoardConfig
