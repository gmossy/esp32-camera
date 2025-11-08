import React, { useState, useEffect } from 'react';
import './App.css';
import axios from 'axios';

function App() {
  const [cameraIP, setCameraIP] = useState('10.0.0.30'); // Default IP
  const [connected, setConnected] = useState(false);
  const [streamUrl, setStreamUrl] = useState('');
  const [settings, setSettings] = useState({
    brightness: 0,
    contrast: 0,
    saturation: 0,
    quality: 12,
    framesize: 10, // SVGA
  });

  useEffect(() => {
    // Check if camera is connected
    const checkConnection = async () => {
      try {
        await axios.get(`http://${cameraIP}/`, { timeout: 2000 });
        setConnected(true);
        setStreamUrl(`http://${cameraIP}/stream`);
      } catch (error) {
        setConnected(false);
      }
    };

    if (cameraIP) {
      checkConnection();
    }
  }, [cameraIP]);

  const captureImage = async () => {
    try {
      const response = await axios.get(`http://${cameraIP}/capture`, {
        responseType: 'blob'
      });
      const url = window.URL.createObjectURL(new Blob([response.data]));
      const link = document.createElement('a');
      link.href = url;
      link.setAttribute('download', `capture_${Date.now()}.jpg`);
      document.body.appendChild(link);
      link.click();
      link.remove();
    } catch (error) {
      console.error('Capture failed:', error);
      alert('Failed to capture image. Make sure camera is connected.');
    }
  };

  const updateSetting = async (setting, value) => {
    setSettings(prev => ({ ...prev, [setting]: value }));
    // Note: You'll need to add API endpoints on ESP32 to handle these
    console.log(`Update ${setting} to ${value}`);
  };

  return (
    <div className="App">
      <header className="App-header">
        <h1>📷 ESP32-S3 Camera Control</h1>
        <div className="connection-status">
          <span className={`status-indicator ${connected ? 'connected' : 'disconnected'}`}></span>
          {connected ? 'Connected' : 'Disconnected'}
        </div>
      </header>

      <div className="container">
        {/* Connection Settings */}
        <div className="card">
          <h2>Connection</h2>
          <div className="input-group">
            <label>Camera IP Address:</label>
            <input
              type="text"
              value={cameraIP}
              onChange={(e) => setCameraIP(e.target.value)}
              placeholder="192.168.1.100"
            />
          </div>
          <p className="hint">Enter the IP address shown in ESP32 Serial Monitor</p>
        </div>

        {/* Camera Stream */}
        <div className="card stream-card">
          <h2>Live Stream</h2>
          {connected ? (
            <div className="stream-container">
              <img 
                src={streamUrl} 
                alt="Camera Stream" 
                className="camera-stream"
                onError={() => setConnected(false)}
              />
            </div>
          ) : (
            <div className="no-stream">
              <p>📡 No camera connection</p>
              <p className="hint">Make sure:</p>
              <ul>
                <li>ESP32 is powered on</li>
                <li>WiFi credentials are configured</li>
                <li>IP address is correct</li>
              </ul>
            </div>
          )}
        </div>

        {/* Camera Controls */}
        <div className="card">
          <h2>Camera Controls</h2>
          
          <button 
            className="capture-btn" 
            onClick={captureImage}
            disabled={!connected}
          >
            📸 Capture Image
          </button>

          <div className="controls-grid">
            <div className="control-group">
              <label>Brightness: {settings.brightness}</label>
              <input
                type="range"
                min="-2"
                max="2"
                value={settings.brightness}
                onChange={(e) => updateSetting('brightness', e.target.value)}
                disabled={!connected}
              />
            </div>

            <div className="control-group">
              <label>Contrast: {settings.contrast}</label>
              <input
                type="range"
                min="-2"
                max="2"
                value={settings.contrast}
                onChange={(e) => updateSetting('contrast', e.target.value)}
                disabled={!connected}
              />
            </div>

            <div className="control-group">
              <label>Saturation: {settings.saturation}</label>
              <input
                type="range"
                min="-2"
                max="2"
                value={settings.saturation}
                onChange={(e) => updateSetting('saturation', e.target.value)}
                disabled={!connected}
              />
            </div>

            <div className="control-group">
              <label>Quality: {settings.quality}</label>
              <input
                type="range"
                min="0"
                max="63"
                value={settings.quality}
                onChange={(e) => updateSetting('quality', e.target.value)}
                disabled={!connected}
              />
              <span className="hint">Lower = Better Quality</span>
            </div>

            <div className="control-group">
              <label>Resolution</label>
              <select
                value={settings.framesize}
                onChange={(e) => updateSetting('framesize', e.target.value)}
                disabled={!connected}
              >
                <option value="0">QQVGA (160x120)</option>
                <option value="3">QVGA (320x240)</option>
                <option value="5">VGA (640x480)</option>
                <option value="6">SVGA (800x600)</option>
                <option value="7">XGA (1024x768)</option>
                <option value="8">SXGA (1280x1024)</option>
                <option value="10">UXGA (1600x1200)</option>
              </select>
            </div>
          </div>
        </div>

        {/* Info Card */}
        <div className="card info-card">
          <h2>ℹ️ Setup Instructions</h2>
          <ol>
            <li>Upload the CameraWebServer sketch to your ESP32-S3</li>
            <li>Configure WiFi credentials in the sketch</li>
            <li>Open Serial Monitor to get the IP address</li>
            <li>Enter the IP address above</li>
            <li>Start streaming!</li>
          </ol>
        </div>
      </div>

      <footer>
        <p>ESP32-S3 XIAO Camera Control Interface</p>
      </footer>
    </div>
  );
}

export default App;
