# ESP32-S3 XIAO Camera Project - Complete Setup Guide

## ✅ Project Status

**Camera Test**: ✅ Working (Successfully capturing 1600x1200 images)  
**React Frontend**: ✅ Created  
**Web Server**: ⏳ Ready to upload

---

## 📁 Project Structure

```
xiao-camera-project/
├── src/main.cpp              # Current: CameraWebServer code
├── examples/
│   ├── CameraTest/           # ✅ Tested and working
│   ├── CameraWebServer/      # Ready to upload
│   └── CameraCapture/        # Image storage to SPIFFS
├── frontend/                 # React web interface
│   ├── src/
│   │   ├── App.js           # Main camera control interface
│   │   ├── App.css          # Styling
│   │   └── index.js         # Entry point
│   ├── public/
│   └── package.json
└── platformio.ini            # PlatformIO configuration
```

---

## 🚀 Quick Start

### Step 1: Upload Camera Web Server to ESP32

**Option A: Using PlatformIO (from symlinked path)**
```bash
cd ~/xiao-camera-project

# Make sure CameraWebServer is in src/main.cpp
cp examples/CameraWebServer/CameraWebServer.ino src/main.cpp

# Edit WiFi credentials in src/main.cpp (lines 20-21)
# const char* ssid = "YOUR_WIFI_SSID";
# const char* password = "YOUR_WIFI_PASSWORD";

# Upload
pio run --target upload --upload-port /dev/cu.usbmodem1431301

# Monitor to get IP address
pio device monitor --baud 115200
```

**Option B: Using Arduino IDE (Recommended if upload fails)**
1. Open Arduino IDE
2. File → Open → `examples/CameraWebServer/CameraWebServer.ino`
3. Edit WiFi credentials (lines 20-21)
4. Tools → Board → XIAO_ESP32S3
5. Tools → PSRAM → OPI PSRAM
6. Upload
7. Open Serial Monitor (115200 baud) to get IP address

### Step 2: Start React Frontend

```bash
cd ~/xiao-camera-project/frontend

# Install dependencies (first time only)
npm install

# Start development server
npm start
```

The app will open at `http://localhost:3000`

### Step 3: Connect to Camera

1. In the React app, enter the ESP32's IP address (from Serial Monitor)
2. The live stream should appear automatically
3. Use controls to adjust camera settings
4. Click "Capture Image" to download snapshots

---

## 🎯 Features

### ESP32 Camera Web Server
- **Live MJPEG streaming** at `/stream`
- **Single image capture** at `/capture`
- **Web interface** with modern UI
- **OV2640 camera** support (2MP)
- **PSRAM enabled** for high-resolution images

### React Frontend
- 📹 **Live camera stream display**
- 📸 **Image capture and download**
- 🎛️ **Camera controls**:
  - Brightness (-2 to +2)
  - Contrast (-2 to +2)
  - Saturation (-2 to +2)
  - JPEG Quality (0-63)
  - Resolution (QQVGA to UXGA)
- 🔌 **Connection status indicator**
- 📱 **Responsive design** (works on mobile)
- 🎨 **Modern gradient UI**

---

## 🔧 Troubleshooting

### ESP32 Upload Fails

**Issue**: Serial exception or "No serial data received"

**Solutions**:
1. **Disconnect and reconnect** USB cable
2. **Try different USB cable** (must be data cable, not charge-only)
3. **Use Arduino IDE** instead of PlatformIO
4. **Check port**: `pio device list` to verify `/dev/cu.usbmodem1431301`
5. **Use symlinked path**: Always work from `~/xiao-camera-project` not the original path with spaces

### Camera Not Connecting

**Issue**: "No camera connection" in React app

**Solutions**:
1. Verify ESP32 is powered on
2. Check WiFi credentials are correct
3. Confirm ESP32 and computer are on same network
4. Get IP from Serial Monitor and enter in React app
5. Try accessing `http://[ESP32_IP]` directly in browser

### Stream Not Loading

**Issue**: Black screen or loading forever

**Solutions**:
1. Refresh the page
2. Check Serial Monitor for ESP32 errors
3. Verify PSRAM is enabled (Tools → PSRAM → OPI PSRAM)
4. Try lower resolution in camera settings
5. Check browser console for errors (F12)

### Build Errors

**React app won't start**:
```bash
cd ~/xiao-camera-project/frontend
rm -rf node_modules package-lock.json
npm install
npm start
```

**PlatformIO errors**:
```bash
cd ~/xiao-camera-project
pio run --target clean
pio run
```

---

## 📡 API Endpoints

The ESP32 web server provides these endpoints:

| Endpoint | Method | Description |
|----------|--------|-------------|
| `/` | GET | Main HTML page |
| `/stream` | GET | MJPEG video stream |
| `/capture` | GET | Single JPEG image |

---

## 🎨 Customization

### Change Camera Resolution

Edit `src/main.cpp` line ~267:
```cpp
config.frame_size = FRAMESIZE_SVGA;  // Change to desired size
```

Options: `QQVGA`, `QVGA`, `VGA`, `SVGA`, `XGA`, `SXGA`, `UXGA`

### Adjust JPEG Quality

Edit `src/main.cpp` line ~270:
```cpp
config.jpeg_quality = 12;  // Lower = better quality (0-63)
```

### Modify React UI Colors

Edit `frontend/src/App.css` and `frontend/src/index.css`

---

## 📊 Performance

- **Resolution**: Up to 1600x1200 (UXGA)
- **Frame Rate**: ~10-15 FPS (depends on resolution and WiFi)
- **Image Size**: 50KB - 300KB per frame
- **Latency**: ~200-500ms over WiFi

---

## 🔗 Useful Commands

```bash
# Upload to ESP32
cd ~/xiao-camera-project && pio run --target upload --upload-port /dev/cu.usbmodem1431301

# Monitor serial output
pio device monitor --baud 115200

# Start React app
cd ~/xiao-camera-project/frontend && npm start

# Build React for production
cd ~/xiao-camera-project/frontend && npm run build

# List connected devices
pio device list

# Clean build
pio run --target clean
```

---

## 📚 Resources

- [XIAO ESP32-S3 Wiki](https://wiki.seeedstudio.com/xiao_esp32s3_getting_started/)
- [ESP32 Camera Driver](https://github.com/espressif/esp32-camera)
- [React Documentation](https://react.dev/)
- [PlatformIO Docs](https://docs.platformio.org/)

---

## ✨ Next Steps

1. **Upload CameraWebServer** to ESP32 with your WiFi credentials
2. **Get IP address** from Serial Monitor
3. **Start React app** and enter IP
4. **Enjoy your camera stream!**

For issues, check the troubleshooting section or refer to the README files in each directory.
