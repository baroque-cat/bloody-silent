#pragma once

#include "Constants.h"
#include "IUsbDevice.h"
#include <vector>
#include <cstdint>

using namespace std;

class SimpleMouse {
public:
	SimpleMouse(IUsbDevice* usbDevice);
	~SimpleMouse();

	bool detectProtocol();
	bool disableBacklight();

private:
	IUsbDevice* usbDevice;
	int protocolBytes = CMD_LEN_72; // Default to 72, will be detected
};