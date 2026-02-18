#pragma once

#include "../IUsbDevice.h"
#include "../Constants.h"
#include <vector>
#include <cstdint>
#include <deque>
#include <functional>
#include <optional>

using namespace std;

class MockUsbDevice : public IUsbDevice {
public:
    // Configuration for mock behavior
    struct ReadBehavior {
        int returnValue = -1; // negative for error, 0 for success
        vector<uint8_t> responseData;
    };
    
    struct WriteBehavior {
        int returnValue = -1;
    };
    
    // Call history entries
    struct ReadCall {
        vector<uint8_t> request;
        size_t requestSize;
        size_t responseSize;
        unsigned int timeout;
    };
    
    struct WriteCall {
        vector<uint8_t> data;
        size_t size;
        unsigned int timeout;
    };

    // State
    bool initialized = false;
    bool opened = false;
    
    // Behaviors can be set per test
    ReadBehavior readBehavior72;
    ReadBehavior readBehavior64;
    WriteBehavior writeBehavior;
    
    // History
    deque<ReadCall> readCalls;
    deque<WriteCall> writeCalls;
    
    // Track which size was requested last (for detectProtocol logic)
    size_t lastRequestedSize = 0;
    int readCallCount = 0;
    
    // Default constructor sets success for 72 bytes
    MockUsbDevice() {
        // Default: 72-byte read succeeds
        readBehavior72.returnValue = 0;
        readBehavior72.responseData.resize(CMD_LEN_72, 0x00);
        
        // Default: 64-byte read fails
        readBehavior64.returnValue = -1;
        readBehavior64.responseData.resize(CMD_LEN_64, 0x00);
        
        // Default: write succeeds
        writeBehavior.returnValue = 0;
    }
    
    // IUsbDevice implementation
    virtual bool init() override {
        initialized = true;
        return true;
    }
    
    virtual bool findAndOpen() override {
        if (!initialized) return false;
        opened = true;
        return true;
    }
    
    virtual bool isOpened() const override {
        return opened;
    }
    
    virtual void close() override {
        opened = false;
    }
    
    virtual int controlTransferWrite(const vector<uint8_t>& data, size_t size, unsigned int timeout) override {
        WriteCall call;
        call.data = data;
        call.size = size;
        call.timeout = timeout;
        writeCalls.push_back(call);
        
        return writeBehavior.returnValue;
    }
    
    virtual int controlTransferRead(vector<uint8_t>& request, size_t requestSize, 
                                   vector<uint8_t>& response, size_t responseSize, unsigned int timeout) override {
        ReadCall call;
        call.request = request;
        call.requestSize = requestSize;
        call.responseSize = responseSize;
        call.timeout = timeout;
        readCalls.push_back(call);
        
        lastRequestedSize = requestSize;
        readCallCount++;
        
        // Determine which behavior to use based on request size
        if (requestSize == CMD_LEN_72) {
            if (readBehavior72.returnValue == 0 && responseSize >= readBehavior72.responseData.size()) {
                response = readBehavior72.responseData;
            }
            return readBehavior72.returnValue;
        } else if (requestSize == CMD_LEN_64) {
            if (readBehavior64.returnValue == 0 && responseSize >= readBehavior64.responseData.size()) {
                response = readBehavior64.responseData;
            }
            return readBehavior64.returnValue;
        }
        
        // Unknown size
        return -1;
    }
    
    // Helper methods for test setup
    void setReadBehavior72(bool success, const vector<uint8_t>& response = {}) {
        readBehavior72.returnValue = success ? 0 : -1;
        if (!response.empty()) {
            readBehavior72.responseData = response;
        } else {
            readBehavior72.responseData.resize(CMD_LEN_72, 0x00);
        }
    }
    
    void setReadBehavior64(bool success, const vector<uint8_t>& response = {}) {
        readBehavior64.returnValue = success ? 0 : -1;
        if (!response.empty()) {
            readBehavior64.responseData = response;
        } else {
            readBehavior64.responseData.resize(CMD_LEN_64, 0x00);
        }
    }
    
    void setWriteBehavior(bool success) {
        writeBehavior.returnValue = success ? 0 : -1;
    }
    
    // History inspection
    const deque<ReadCall>& getReadCalls() const { return readCalls; }
    const deque<WriteCall>& getWriteCalls() const { return writeCalls; }
    
    void clearHistory() {
        readCalls.clear();
        writeCalls.clear();
        readCallCount = 0;
        lastRequestedSize = 0;
    }
};