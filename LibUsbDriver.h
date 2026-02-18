#pragma once

#include "IUsbDevice.h"
#include "Constants.h"
#include <libusb-1.0/libusb.h>

class LibUsbDriver : public IUsbDevice {
public:
    LibUsbDriver();
    ~LibUsbDriver() override;
    
    bool init() override;
    bool findAndOpen() override;
    bool isOpened() const override;
    void close() override;
    int controlTransferWrite(const vector<uint8_t>& data, size_t size, unsigned int timeout) override;
    int controlTransferRead(vector<uint8_t>& request, size_t requestSize, 
                           vector<uint8_t>& response, size_t responseSize, unsigned int timeout) override;

private:
    libusb_context* context = nullptr;
    libusb_device_handle* currentDevice = nullptr;
};