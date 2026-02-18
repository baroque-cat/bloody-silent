#include <gtest/gtest.h>
#include "MockUsbDevice.h"
#include "../SimpleMouse.h"

using namespace std;

class SimpleMouseTest : public ::testing::Test {
protected:
    MockUsbDevice* mockDevice;
    SimpleMouse* mouse;
    
    void SetUp() override {
        mockDevice = new MockUsbDevice();
        mockDevice->init();
        mockDevice->findAndOpen();
        mouse = new SimpleMouse(mockDevice);
    }
    
    void TearDown() override {
        delete mouse;
        delete mockDevice;
    }
};

TEST_F(SimpleMouseTest, detectProtocol_72BytesSuccess) {
    // Setup: 72-byte read succeeds
    mockDevice->setReadBehavior72(true);
    mockDevice->setReadBehavior64(false); // not used but set for clarity
    
    // Act
    bool result = mouse->detectProtocol();
    
    // Assert
    EXPECT_TRUE(result);
    EXPECT_EQ(mockDevice->getReadCalls().size(), 1);
    EXPECT_EQ(mockDevice->lastRequestedSize, CMD_LEN_72);
    // Verify protocolBytes is set to 72
    // Since protocolBytes is private, we can test indirectly via disableBacklight behavior
    // Or we could add a getter. For now, we'll assume success.
}

TEST_F(SimpleMouseTest, detectProtocol_64BytesFallback) {
    // Setup: 72-byte read fails, 64-byte succeeds
    mockDevice->setReadBehavior72(false);
    mockDevice->setReadBehavior64(true);
    
    // Act
    bool result = mouse->detectProtocol();
    
    // Assert
    EXPECT_TRUE(result);
    EXPECT_EQ(mockDevice->getReadCalls().size(), 2);
    // First call should be 72 bytes
    EXPECT_EQ(mockDevice->getReadCalls()[0].requestSize, CMD_LEN_72);
    // Second call should be 64 bytes
    EXPECT_EQ(mockDevice->getReadCalls()[1].requestSize, CMD_LEN_64);
    EXPECT_EQ(mockDevice->lastRequestedSize, CMD_LEN_64);
}

TEST_F(SimpleMouseTest, disableBacklight_CreatesCorrectCommand) {
    // Setup: protocol detection must succeed first
    mockDevice->setReadBehavior72(true);
    mouse->detectProtocol();
    mockDevice->clearHistory();
    
    // Act
    bool result = mouse->disableBacklight();
    
    // Assert
    EXPECT_TRUE(result);
    EXPECT_EQ(mockDevice->getWriteCalls().size(), 1);
    const auto& writeCall = mockDevice->getWriteCalls()[0];
    EXPECT_EQ(writeCall.size, CMD_LEN_72); // default after detectProtocol
    EXPECT_EQ(writeCall.data.size(), CMD_LEN_72); // vector should be resized to protocol length
    
    // Check command bytes
    // Expected command: {0x07, 0x11, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00} + padding
    EXPECT_EQ(writeCall.data[0], REPORT_ID);
    EXPECT_EQ(writeCall.data[1], BACKLIGHT_OPCODE);
    EXPECT_EQ(writeCall.data[2], 0x00);
    EXPECT_EQ(writeCall.data[3], 0x00);
    EXPECT_EQ(writeCall.data[4], BACKLIGHT_WRITE);
    EXPECT_EQ(writeCall.data[5], 0x00);
    EXPECT_EQ(writeCall.data[6], 0x00);
    EXPECT_EQ(writeCall.data[7], 0x00);
    EXPECT_EQ(writeCall.data[8], 0x00);
    EXPECT_EQ(writeCall.data[9], 0x00);
    // Rest should be zeros (padding)
    for (size_t i = 10; i < writeCall.data.size(); ++i) {
        EXPECT_EQ(writeCall.data[i], 0x00);
    }
}

TEST_F(SimpleMouseTest, detectProtocol_BothFailures) {
    // Setup: both reads fail
    mockDevice->setReadBehavior72(false);
    mockDevice->setReadBehavior64(false);
    
    // Act
    bool result = mouse->detectProtocol();
    
    // Assert
    EXPECT_FALSE(result);
    EXPECT_EQ(mockDevice->getReadCalls().size(), 2);
    EXPECT_EQ(mockDevice->getReadCalls()[0].requestSize, CMD_LEN_72);
    EXPECT_EQ(mockDevice->getReadCalls()[1].requestSize, CMD_LEN_64);
}

TEST_F(SimpleMouseTest, detectProtocol_DeviceNotOpened) {
    // Setup: device not opened
    mockDevice->close();
    
    // Act
    bool result = mouse->detectProtocol();
    
    // Assert
    EXPECT_FALSE(result);
    EXPECT_EQ(mockDevice->getReadCalls().size(), 0);
}

TEST_F(SimpleMouseTest, disableBacklight_DeviceNotOpened) {
    // Setup: device not opened
    mockDevice->close();
    
    // Act
    bool result = mouse->disableBacklight();
    
    // Assert
    EXPECT_FALSE(result);
    EXPECT_EQ(mockDevice->getWriteCalls().size(), 0);
}

TEST_F(SimpleMouseTest, disableBacklight_With64ByteProtocol) {
    // Setup: detect 64-byte protocol
    mockDevice->setReadBehavior72(false);
    mockDevice->setReadBehavior64(true);
    mouse->detectProtocol();
    mockDevice->clearHistory();
    
    // Act
    bool result = mouse->disableBacklight();
    
    // Assert
    EXPECT_TRUE(result);
    EXPECT_EQ(mockDevice->getWriteCalls().size(), 1);
    const auto& writeCall = mockDevice->getWriteCalls()[0];
    EXPECT_EQ(writeCall.size, CMD_LEN_64); // should use 64 bytes after detection
    EXPECT_EQ(writeCall.data.size(), CMD_LEN_64); // vector should be resized to protocol length
    
    // Check command bytes (same prefix)
    EXPECT_EQ(writeCall.data[0], REPORT_ID);
    EXPECT_EQ(writeCall.data[1], BACKLIGHT_OPCODE);
    EXPECT_EQ(writeCall.data[2], 0x00);
    EXPECT_EQ(writeCall.data[3], 0x00);
    EXPECT_EQ(writeCall.data[4], BACKLIGHT_WRITE);
    EXPECT_EQ(writeCall.data[5], 0x00);
    EXPECT_EQ(writeCall.data[6], 0x00);
    EXPECT_EQ(writeCall.data[7], 0x00);
    EXPECT_EQ(writeCall.data[8], 0x00);
    EXPECT_EQ(writeCall.data[9], 0x00);
    // Rest should be zeros (padding)
    for (size_t i = 10; i < writeCall.data.size(); ++i) {
        EXPECT_EQ(writeCall.data[i], 0x00);
    }
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}