#pragma once

#include <vector>
#include <cstdint>

using namespace std;

// Abstract interface for USB device operations
class IUsbDevice {
public:
    virtual ~IUsbDevice() = default;
    
    // Initialize the USB context
    virtual bool init() = 0;
    
    // Find and open the target device (uses constants from Constants.h)
    virtual bool findAndOpen() = 0;
    
    // Check if device is opened
    virtual bool isOpened() const = 0;
    
    // Close the device and cleanup
    virtual void close() = 0;
    
    // Write data to the device
    virtual int controlTransferWrite(const vector<uint8_t>& data, size_t size, unsigned int timeout) = 0;
    
    // Read data from the device
    virtual int controlTransferRead(vector<uint8_t>& request, size_t requestSize, 
                                   vector<uint8_t>& response, size_t responseSize, unsigned int timeout) = 0;
};