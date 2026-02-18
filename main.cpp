#include "SimpleMouse.h"
#include "LibUsbDriver.h"
#include <iostream>

using namespace std;

int main() {
    // Create the real USB driver
    LibUsbDriver usbDriver;
    
    // Initialize libusb
    if (!usbDriver.init()) {
        return 1;
    }
    
    // Find and open the target mouse device
    if (!usbDriver.findAndOpen()) {
        // Device not found - exit quietly as per plan (Fire and Forget)
        return 0; // Return success even if device not found, as per "Fire and Forget" principle
    }
    
    // Create mouse with the real USB driver
    SimpleMouse mouse(&usbDriver);
    
    // Detect protocol (64 or 72 bytes)
    if (!mouse.detectProtocol()) {
        cerr << "Failed to detect mouse protocol" << endl;
        usbDriver.close();
        return 1;
    }
    
    // Disable backlight
    if (!mouse.disableBacklight()) {
        cerr << "Failed to disable backlight" << endl;
        usbDriver.close();
        return 1;
    }
    
    // Clean up and exit
    usbDriver.close();
    return 0;
}