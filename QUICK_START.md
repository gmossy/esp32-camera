# Quick Start Guide

## Step-by-Step Setup

### 1. Install Arduino IDE
Download from [arduino.cc](https://www.arduino.cc/en/software)

### 2. Add ESP32 Board Support
1. Open Arduino IDE
2. Go to **File → Preferences**
3. Add this URL to "Additional Boards Manager URLs":
   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
4. Go to **Tools → Board → Boards Manager**
5. Search for "esp32" and install

### 3. Configure Arduino IDE
1. Connect your XIAO ESP32-S3 via USB-C
2. Select **Tools → Board → esp32 → XIAO_ESP32S3**
3. Select **Tools → Port** → (your device port)
4. **IMPORTANT**: Set **Tools → PSRAM → OPI PSRAM**

### 4. Test the Camera
1. Open `examples/CameraTest/CameraTest.ino`
2. Click Upload (→) button
3. Open Serial Monitor (Ctrl+Shift+M or Cmd+Shift+M)
4. Set baud rate to 115200
5. You should see camera initialization messages

### 5. Try the Web Server
1. Open `examples/CameraWebServer/CameraWebServer.ino`
2. **Edit WiFi credentials** (lines 20-21):
   ```cpp
   const char* ssid = "YOUR_WIFI_SSID";
   const char* password = "YOUR_WIFI_PASSWORD";
   ```
3. Upload the sketch
4. Open Serial Monitor
5. Note the IP address shown
6. Open that IP in your web browser

## Troubleshooting

### Upload Fails
- Hold BOOT button while clicking upload
- Release after "Connecting..." appears
- Try a different USB cable

### Camera Init Failed
- Ensure **PSRAM is enabled**: Tools → PSRAM → OPI PSRAM
- Press RESET button on board
- Check camera module connection

### Black Images
- Remove lens protective cover
- Ensure good lighting
- Adjust camera settings in code

## Next Steps

- Modify camera settings (resolution, quality)
- Add motion detection
- Integrate with IoT platforms
- Build custom applications

See `README.md` for detailed documentation.
