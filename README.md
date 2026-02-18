# bloody-silent

A lightweight command-line utility to automatically disable the RGB backlight of A4Tech Bloody mice.

## Features

- **Fire and Forget**: Automatically detects and disables mouse backlight on startup
- **Protocol Detection**: Supports both 64-byte and 72-byte USB protocols
- **Fast**: Completes operation in under 200ms
- **No Dependencies**: Only requires libusb-1.0 (no Qt or GUI dependencies)
- **Testable**: Full unit test coverage with mock USB devices

## Supported Devices

- A4Tech Bloody mice with VID: `0x09da`, PID: `0xfa80`
- Automatically detects protocol version (64 or 72 bytes)

## License

This project is licensed under the MIT License - see the LICENSE file for details.
