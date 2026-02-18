#include "SimpleMouse.h"
#include <iostream>

using namespace std;

int main() {
	SimpleMouse mouse;
	
	// Initialize libusb
	if (!mouse.init()) {
		return 1;
	}
	
	// Find and open the target mouse device
	if (!mouse.findAndOpen()) {
		// Device not found - exit quietly as per plan (Fire and Forget)
		return 0; // Return success even if device not found, as per "Fire and Forget" principle
	}
	
	// Detect protocol (64 or 72 bytes)
	if (!mouse.detectProtocol()) {
		cerr << "Failed to detect mouse protocol" << endl;
		mouse.close();
		return 1;
	}
	
	// Disable backlight
	if (!mouse.disableBacklight()) {
		cerr << "Failed to disable backlight" << endl;
		mouse.close();
		return 1;
	}
	
	// Clean up and exit
	mouse.close();
	return 0;
}