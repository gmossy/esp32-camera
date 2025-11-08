# ESP32-S3 Camera Frontend

React-based web interface for controlling the XIAO ESP32-S3 camera.

## Features

- **Live Camera Stream**: Real-time video streaming from ESP32 camera
- **Image Capture**: Download snapshots directly from the camera
- **Camera Controls**: Adjust brightness, contrast, saturation, quality, and resolution
- **Connection Management**: Easy IP configuration and connection status
- **Responsive Design**: Works on desktop and mobile devices

## Setup

### 1. Install Dependencies

```bash
cd frontend
npm install
```

### 2. Configure ESP32 IP Address

The default IP is `192.168.1.100`. You can change this in the app or edit `package.json`:

```json
"proxy": "http://YOUR_ESP32_IP"
```

### 3. Run Development Server

```bash
npm start
```

The app will open at `http://localhost:3000`

### 4. Build for Production

```bash
npm run build
```

## ESP32 Setup

1. Upload the `CameraWebServer` sketch to your ESP32-S3
2. Configure WiFi credentials in the sketch:
   ```cpp
   const char* ssid = "YOUR_WIFI_SSID";
   const char* password = "YOUR_WIFI_PASSWORD";
   ```
3. Open Serial Monitor to get the ESP32's IP address
4. Enter the IP address in the React app

## Usage

1. **Connect**: Enter your ESP32's IP address
2. **View Stream**: Live camera feed appears automatically
3. **Capture**: Click "Capture Image" to download a snapshot
4. **Adjust Settings**: Use sliders to control camera parameters

## API Endpoints

The ESP32 web server provides:

- `GET /` - Main page
- `GET /stream` - MJPEG video stream
- `GET /capture` - Single JPEG image

## Technologies

- React 18
- Axios for HTTP requests
- CSS3 with gradients and animations
- Responsive design

## Troubleshooting

**Can't connect to camera:**
- Verify ESP32 is powered on and connected to WiFi
- Check IP address is correct
- Ensure both devices are on the same network
- Try disabling firewall temporarily

**Stream not loading:**
- Refresh the page
- Check Serial Monitor for errors on ESP32
- Verify PSRAM is enabled on ESP32

## License

Open source - free to use and modify
