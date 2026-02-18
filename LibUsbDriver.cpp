#include "LibUsbDriver.h"
#include <iostream>

using namespace std;

LibUsbDriver::LibUsbDriver() {
    // Constructor
}

LibUsbDriver::~LibUsbDriver() {
    close();
    if (context != nullptr) {
        libusb_exit(context);
        context = nullptr;
    }
}

bool LibUsbDriver::init() {
    int ret = libusb_init(&context);
    if (ret < 0) {
        cerr << "Failed to initialize libusb: " << ret << endl;
        return false;
    }
    return true;
}

bool LibUsbDriver::findAndOpen() {
    if (context == nullptr) {
        cerr << "libusb not initialized" << endl;
        return false;
    }

    libusb_device** devs;
    ssize_t cnt = libusb_get_device_list(context, &devs);
    if (cnt < 0) {
        cerr << "Failed to get device list" << endl;
        return false;
    }

    bool found = false;
    for (ssize_t i = 0; i < cnt; ++i) {
        libusb_device_descriptor desc;
        libusb_get_device_descriptor(devs[i], &desc);
        
        if (desc.idVendor == A4TECH_VID && desc.idProduct == BLOODY_PID) {
            // Found our target device
            if (libusb_open(devs[i], &currentDevice) != 0) {
                continue;
            }
            
            // Check if kernel driver is active and detach it
            if (libusb_kernel_driver_active(currentDevice, USB_INDEX) == 1) {
                if (libusb_detach_kernel_driver(currentDevice, USB_INDEX) != 0) {
                    libusb_close(currentDevice);
                    currentDevice = nullptr;
                    continue;
                }
            }
            
            // Claim the interface
            if (libusb_claim_interface(currentDevice, USB_INDEX) != 0) {
                libusb_close(currentDevice);
                currentDevice = nullptr;
                continue;
            }
            
            found = true;
            break;
        }
    }

    libusb_free_device_list(devs, 1);
    
    if (!found) {
        cerr << "Target device not found (VID: 0x" << hex << A4TECH_VID 
             << ", PID: 0x" << BLOODY_PID << ")" << dec << endl;
        return false;
    }
    
    return true;
}

bool LibUsbDriver::isOpened() const {
    return currentDevice != nullptr;
}

int LibUsbDriver::controlTransferWrite(const vector<uint8_t>& data, size_t size, unsigned int timeout) {
    if (!isOpened()) {
        return -1;
    }
    
    int res = libusb_control_transfer(
        currentDevice,
        USB_REQUEST_TYPE_WRITE,
        USB_REQUEST_WRITE,
        USB_VALUE,
        USB_INDEX,
        const_cast<uint8_t*>(data.data()),
        size,
        timeout
    );
    
    if (res < 0) {
        return -1;
    }
    return 0;
}

int LibUsbDriver::controlTransferRead(vector<uint8_t>& request, size_t requestSize, 
                                    vector<uint8_t>& response, size_t responseSize, unsigned int timeout) {
    if (controlTransferWrite(request, requestSize, timeout) < 0) {
        return -1;
    }
    
    if (!isOpened()) {
        return -1;
    }
    
    int res = libusb_control_transfer(
        currentDevice,
        USB_REQUEST_TYPE_READ,
        USB_REQUEST_READ,
        USB_VALUE,
        USB_INDEX,
        response.data(),
        responseSize,
        timeout
    );
    
    if (res < 0) {
        return -2;
    }
    return 0;
}

void LibUsbDriver::close() {
    if (currentDevice != nullptr) {
        libusb_release_interface(currentDevice, USB_INDEX);
        libusb_close(currentDevice);
        currentDevice = nullptr;
    }
}