# XIAO ESP32-S3 Camera Project Setup

This guide will help you set up and program the Seeed Studio XIAO ESP32-S3 Sense board with camera support using Arduino IDE.

## Hardware Requirements

- **Seeed Studio XIAO ESP32-S3 Sense** (with camera module)
- USB-C cable for programming and power
- Optional: microSD card (for image storage)

## Board Specifications

- **MCU**: ESP32-S3 (Dual-core Xtensa LX7, up to 240MHz)
- **Camera**: OV2640 (2MP) on the Sense variant
- **RAM**: 512KB SRAM + 2MB PSRAM
- **Flash**: 8MB
- **Wireless**: WiFi 802.11b/g/n, Bluetooth 5.0 LE
- **Pins**: 11 digital I/O, 9 analog inputs

## Arduino IDE Setup

### 1. Install Arduino IDE
Download and install Arduino IDE 2.x from [arduino.cc](https://www.arduino.cc/en/software)

### 2. Add ESP32 Board Support

1. Open Arduino IDE
2. Go to **File → Preferences**
3. Add this URL to "Additional Boards Manager URLs":
   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
4. Go to **Tools → Board → Boards Manager**
5. Search for "esp32" by Espressif Systems
6. Install **esp32** (version 2.0.11 or later recommended)

### 3. Select the Board

1. Connect your XIAO ESP32-S3 via USB-C
2. Go to **Tools → Board → esp32**
3. Select **XIAO_ESP32S3**
4. Go to **Tools → Port** and select the appropriate port
   - macOS: `/dev/cu.usbmodem*` or `/dev/cu.wchusbserial*`
   - Windows: `COM#`
   - Linux: `/dev/ttyUSB*` or `/dev/ttyACM*`

### 4. Configure Board Settings

For camera projects, use these settings:
- **Board**: XIAO_ESP32S3
- **USB CDC On Boot**: Enabled
- **PSRAM**: OPI PSRAM (for camera support)
- **Flash Mode**: QIO 80MHz
- **Flash Size**: 8MB (4MB APP/3MB FATFS)
- **Partition Scheme**: 8M with spiffs (3MB APP/1.5MB SPIFFS)
- **Upload Speed**: 921600

## Camera Library Installation

The camera support is included in the ESP32 board package. No additional library installation is needed for basic camera functionality.

### Optional Libraries

For enhanced functionality, install these from **Tools → Manage Libraries**:
- **ArduinoJson** (for JSON handling)
- **AsyncTCP** (for async web server)
- **ESPAsyncWebServer** (for camera streaming)

## Project Structure

```
ESP32S3-XIAO-board/
├── README.md                          # This file
├── examples/
│   ├── CameraWebServer/              # Stream camera to web browser
│   ├── CameraCapture/                # Capture and save images
│   └── CameraMotionDetection/        # Motion detection example
├── platformio.ini                     # PlatformIO config (optional)
└── docs/                             # Additional documentation
```

## Quick Start Examples

### Example 1: Camera Test (See `examples/CameraTest/`)
Basic camera initialization and capture test.

### Example 2: Camera Web Server (See `examples/CameraWebServer/`)
Stream camera feed to a web browser over WiFi.

### Example 3: Image Capture (See `examples/CameraCapture/`)
Capture and save images to SPIFFS or SD card.

## Troubleshooting

### Camera Initialization Failed
- **Ensure PSRAM is enabled**: Tools → PSRAM → OPI PSRAM
- **Check camera connection**: The camera should be properly seated on the board
- **Power supply**: Use a good quality USB cable and power source

### Upload Failed
- **Press and hold BOOT button** while clicking upload, release after upload starts
- **Check USB cable**: Use a data cable, not charge-only
- **Try different USB port**: Some ports provide better power/data connection
- **Lower upload speed**: Try 115200 instead of 921600

### Camera Returns Black Images
- **Remove lens cover**: The camera lens may have a protective cover
- **Check lighting**: Ensure adequate lighting in the environment
- **Adjust camera settings**: Modify brightness, contrast, and exposure settings

### Out of Memory Errors
- **Enable PSRAM**: Required for camera operations
- **Reduce frame size**: Use smaller resolution (e.g., QVGA instead of UXGA)
- **Reduce JPEG quality**: Lower quality setting uses less memory

## Pin Definitions (XIAO ESP32-S3)

```
Camera Pins (Built-in on Sense variant):
- PWDN:  -1 (not used)
- RESET: -1 (not used)
- XCLK:  GPIO10
- SIOD:  GPIO40 (SDA)
- SIOC:  GPIO39 (SCL)
- Y9:    GPIO48
- Y8:    GPIO11
- Y7:    GPIO12
- Y6:    GPIO14
- Y5:    GPIO16
- Y4:    GPIO18
- Y3:    GPIO17
- Y2:    GPIO15
- VSYNC: GPIO38
- HREF:  GPIO47
- PCLK:  GPIO13

Additional Pins:
- LED:   GPIO21 (built-in LED)
- Button: GPIO0 (BOOT button)
```

## Camera Configuration Options

### Frame Sizes
- QQVGA: 160x120
- QCIF: 176x144
- HQVGA: 240x176
- QVGA: 320x240
- CIF: 400x296
- VGA: 640x480
- SVGA: 800x600
- XGA: 1024x768
- SXGA: 1280x1024
- UXGA: 1600x1200

### Pixel Formats
- PIXFORMAT_RGB565
- PIXFORMAT_YUV422
- PIXFORMAT_GRAYSCALE
- PIXFORMAT_JPEG

## Resources

- [Seeed Studio XIAO ESP32-S3 Wiki](https://wiki.seeedstudio.com/xiao_esp32s3_getting_started/)
- [ESP32 Camera Driver](https://github.com/espressif/esp32-camera)
- [Arduino ESP32 Documentation](https://docs.espressif.com/projects/arduino-esp32/en/latest/)

## License

This project is open source and available for educational and commercial use.
