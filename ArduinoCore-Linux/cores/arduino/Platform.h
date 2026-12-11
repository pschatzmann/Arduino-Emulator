#pragma once

#if defined(_WIN32)
#define ARDUINO_EMULATOR_WINDOWS 1
#else
#define ARDUINO_EMULATOR_WINDOWS 0
#endif

#if defined(__linux__)
#define ARDUINO_EMULATOR_LINUX 1
#else
#define ARDUINO_EMULATOR_LINUX 0
#endif

// ArduinoCore-API's Common.h documents that interrupts()/noInterrupts() and
// digitalPinToInterrupt() "must be defined by the core". On a desktop build
// they are never actually called, but headers that unconditionally include
// interrupt-using backends (e.g. TinyHID's PS/2 and Lock backends) need
// the symbols to compile. Provide no-op / pass-through stubs here.
#ifndef noInterrupts
inline void noInterrupts() {}
#endif
#ifndef interrupts
inline void interrupts() {}
#endif
#ifndef digitalPinToInterrupt
inline int digitalPinToInterrupt(int pin) { return pin; }
#endif
