#pragma once

#include "Constants.h"
#include <libusb-1.0/libusb.h>
#include <vector>
#include <cstdint>

using namespace std;

class SimpleMouse {
public:
	SimpleMouse();
	~SimpleMouse();

	bool init();
	bool findAndOpen();
	bool detectProtocol();
	bool disableBacklight();
	void close();

private:
	libusb_context* context = nullptr;
	libusb_device_handle* currentDevice = nullptr;
	int protocolBytes = CMD_LEN_72; // Default to 72, will be detected

	int controlTransferWrite(const vector<uint8_t>& data, size_t size, unsigned int timeout);
	int controlTransferRead(vector<uint8_t>& request, size_t requestSize, vector<uint8_t>& response, size_t responseSize, unsigned int timeout);
};