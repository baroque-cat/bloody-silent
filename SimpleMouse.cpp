#include "SimpleMouse.h"
#include <iostream>

using namespace std;

SimpleMouse::SimpleMouse() {
	// Constructor - nothing to initialize yet
}

SimpleMouse::~SimpleMouse() {
	close();
	if (context != nullptr) {
		libusb_exit(context);
		context = nullptr;
	}
}

bool SimpleMouse::init() {
	int ret = libusb_init(&context);
	if (ret < 0) {
		cerr << "Failed to initialize libusb: " << ret << endl;
		return false;
	}
	return true;
}

bool SimpleMouse::findAndOpen() {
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

int SimpleMouse::controlTransferWrite(const vector<uint8_t>& data, size_t size, unsigned int timeout) {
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

int SimpleMouse::controlTransferRead(vector<uint8_t>& request, size_t requestSize, vector<uint8_t>& response, size_t responseSize, unsigned int timeout) {
	if (controlTransferWrite(request, requestSize, timeout) < 0) {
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

bool SimpleMouse::detectProtocol() {
	if (currentDevice == nullptr) {
		cerr << "No device opened" << endl;
		return false;
	}

	// First, try with 72 bytes protocol
	vector<uint8_t> request72 = {REPORT_ID, BACKLIGHT_OPCODE, 0x00, 0x00, 0x00, 0x00};
	request72.resize(CMD_LEN_72);
	vector<uint8_t> response72(CMD_LEN_72);

	// Try to read backlight brightness with 72-byte protocol and 200ms timeout
	if (controlTransferRead(request72, request72.size(), response72, response72.size(), PROBE_TIMEOUT_MS) == 0) {
		// Success with 72 bytes
		protocolBytes = CMD_LEN_72;
		return true;
	}

	// If 72 bytes failed, try with 64 bytes
	vector<uint8_t> request64 = {REPORT_ID, BACKLIGHT_OPCODE, 0x00, 0x00, 0x00, 0x00};
	request64.resize(CMD_LEN_64);
	vector<uint8_t> response64(CMD_LEN_64);

	if (controlTransferRead(request64, request64.size(), response64, response64.size(), PROBE_TIMEOUT_MS) == 0) {
		// Success with 64 bytes
		protocolBytes = CMD_LEN_64;
		return true;
	}

	cerr << "Failed to detect protocol - both 72 and 64 byte attempts failed" << endl;
	return false;
}

bool SimpleMouse::disableBacklight() {
	if (currentDevice == nullptr) {
		cerr << "No device opened" << endl;
		return false;
	}

	// Create backlight disable command: level = 0
	vector<uint8_t> request = {REPORT_ID, BACKLIGHT_OPCODE, 0x00, 0x00, BACKLIGHT_WRITE, 0x00, 0x00, 0x00, 0x00, 0x00};
	request.resize(protocolBytes);

	if (controlTransferWrite(request, request.size(), PROBE_TIMEOUT_MS) < 0) {
		cerr << "Failed to send backlight disable command" << endl;
		return false;
	}

	return true;
}

void SimpleMouse::close() {
	if (currentDevice != nullptr) {
		libusb_release_interface(currentDevice, USB_INDEX);
		libusb_close(currentDevice);
		currentDevice = nullptr;
	}
}