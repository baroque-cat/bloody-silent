#pragma once

#include <cstdint>

// VID and PID for A4Tech Bloody mice
static const int A4TECH_VID = 0x09da;
static const int BLOODY_PID = 0xfa80; // Primary target PID

// Protocol constants
static const int REPORT_ID = 0x07;      // A4TECH_MAGIC
static const int CMD_LEN_64 = 64;       // Protocol length for older mice
static const int CMD_LEN_72 = 72;       // Protocol length for newer mice

// Backlight control opcodes
static const int BACKLIGHT_OPCODE = 0x11;
static const int BACKLIGHT_WRITE = 0x80;

// USB control transfer parameters
static const uint8_t USB_REQUEST_TYPE_WRITE = 0x21;
static const uint8_t USB_REQUEST_TYPE_READ = 0xa1;
static const uint8_t USB_REQUEST_WRITE = 9;
static const uint8_t USB_REQUEST_READ = 1;
static const uint16_t USB_VALUE = 0x0307;
static const uint16_t USB_INDEX = 2;

// Timeout for protocol detection (200ms as per plan)
static const unsigned int PROBE_TIMEOUT_MS = 200;