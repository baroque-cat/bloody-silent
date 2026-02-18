#include "SimpleMouse.h"
#include <iostream>

using namespace std;

SimpleMouse::SimpleMouse(IUsbDevice* usbDevice) : usbDevice(usbDevice) {
    // Constructor - store the USB device abstraction
}

SimpleMouse::~SimpleMouse() {
    // Destructor - nothing to do, cleanup is handled by the USB device
}

bool SimpleMouse::detectProtocol() {
    if (usbDevice == nullptr || !usbDevice->isOpened()) {
        cerr << "No device opened" << endl;
        return false;
    }

    // First, try with 72 bytes protocol
    vector<uint8_t> request72 = {REPORT_ID, BACKLIGHT_OPCODE, 0x00, 0x00, 0x00, 0x00};
    request72.resize(CMD_LEN_72);
    vector<uint8_t> response72(CMD_LEN_72);

    // Try to read backlight brightness with 72-byte protocol and 200ms timeout
    if (usbDevice->controlTransferRead(request72, request72.size(), response72, response72.size(), PROBE_TIMEOUT_MS) == 0) {
        // Success with 72 bytes
        protocolBytes = CMD_LEN_72;
        return true;
    }

    // If 72 bytes failed, try with 64 bytes
    vector<uint8_t> request64 = {REPORT_ID, BACKLIGHT_OPCODE, 0x00, 0x00, 0x00, 0x00};
    request64.resize(CMD_LEN_64);
    vector<uint8_t> response64(CMD_LEN_64);

    if (usbDevice->controlTransferRead(request64, request64.size(), response64, response64.size(), PROBE_TIMEOUT_MS) == 0) {
        // Success with 64 bytes
        protocolBytes = CMD_LEN_64;
        return true;
    }

    cerr << "Failed to detect protocol - both 72 and 64 byte attempts failed" << endl;
    return false;
}

bool SimpleMouse::disableBacklight() {
    if (usbDevice == nullptr || !usbDevice->isOpened()) {
        cerr << "No device opened" << endl;
        return false;
    }

    // Create backlight disable command: level = 0
    vector<uint8_t> request = {REPORT_ID, BACKLIGHT_OPCODE, 0x00, 0x00, BACKLIGHT_WRITE, 0x00, 0x00, 0x00, 0x00, 0x00};
    request.resize(protocolBytes);

    if (usbDevice->controlTransferWrite(request, request.size(), PROBE_TIMEOUT_MS) < 0) {
        cerr << "Failed to send backlight disable command" << endl;
        return false;
    }

    return true;
}