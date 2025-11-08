/*
 * XIAO ESP32-S3 Camera Capture and Save
 * 
 * This sketch captures images and saves them to SPIFFS storage.
 * View captured images by downloading them via Serial commands.
 * 
 * Board Settings:
 * - Board: XIAO_ESP32S3
 * - PSRAM: OPI PSRAM (REQUIRED!)
 * - Partition Scheme: 8M with spiffs
 * - Upload Speed: 921600
 * 
 * Hardware: Seeed Studio XIAO ESP32-S3 Sense
 */

#include "esp_camera.h"
#include "FS.h"
#include "SPIFFS.h"

// Camera pin definitions for XIAO ESP32-S3
#define PWDN_GPIO_NUM     -1
#define RESET_GPIO_NUM    -1
#define XCLK_GPIO_NUM     10
#define SIOD_GPIO_NUM     40
#define SIOC_GPIO_NUM     39
#define Y9_GPIO_NUM       48
#define Y8_GPIO_NUM       11
#define Y7_GPIO_NUM       12
#define Y6_GPIO_NUM       14
#define Y5_GPIO_NUM       16
#define Y4_GPIO_NUM       18
#define Y3_GPIO_NUM       17
#define Y2_GPIO_NUM       15
#define VSYNC_GPIO_NUM    38
#define HREF_GPIO_NUM     47
#define PCLK_GPIO_NUM     13

int imageCount = 0;

void setup() {
  Serial.begin(115200);
  Serial.setDebugOutput(true);
  Serial.println();
  Serial.println("XIAO ESP32-S3 Camera Capture");
  Serial.println("============================");

  // Initialize SPIFFS
  if(!SPIFFS.begin(true)){
    Serial.println("SPIFFS Mount Failed");
    return;
  }
  Serial.println("✓ SPIFFS mounted");

  // Check SPIFFS info
  size_t totalBytes = SPIFFS.totalBytes();
  size_t usedBytes = SPIFFS.usedBytes();
  Serial.printf("SPIFFS: %d KB total, %d KB used\n", totalBytes/1024, usedBytes/1024);

  // Camera configuration
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;
  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;
  config.pin_sscb_sda = SIOD_GPIO_NUM;
  config.pin_sscb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;
  config.frame_size = FRAMESIZE_UXGA;  // High resolution for capture
  config.pixel_format = PIXFORMAT_JPEG;
  config.grab_mode = CAMERA_GRAB_WHEN_EMPTY;
  config.fb_location = CAMERA_FB_IN_PSRAM;
  config.jpeg_quality = 10;  // Higher quality for saved images
  config.fb_count = 1;

  if(psramFound()){
    config.fb_count = 2;
    config.grab_mode = CAMERA_GRAB_LATEST;
  } else {
    Serial.println("⚠ PSRAM not found!");
    config.frame_size = FRAMESIZE_SVGA;
    config.fb_location = CAMERA_FB_IN_DRAM;
  }

  // Initialize camera
  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    Serial.printf("✗ Camera init failed with error 0x%x\n", err);
    return;
  }
  Serial.println("✓ Camera initialized");

  // Configure sensor
  sensor_t * s = esp_camera_sensor_get();
  s->set_brightness(s, 0);
  s->set_contrast(s, 0);
  s->set_saturation(s, 0);
  s->set_whitebal(s, 1);
  s->set_awb_gain(s, 1);
  s->set_exposure_ctrl(s, 1);
  s->set_gain_ctrl(s, 1);
  s->set_hmirror(s, 0);
  s->set_vflip(s, 0);

  Serial.println("\n============================");
  Serial.println("Commands:");
  Serial.println("  c - Capture and save image");
  Serial.println("  l - List saved images");
  Serial.println("  d - Delete all images");
  Serial.println("============================\n");
}

void captureAndSave() {
  Serial.println("Capturing image...");
  
  camera_fb_t * fb = esp_camera_fb_get();
  if (!fb) {
    Serial.println("✗ Camera capture failed");
    return;
  }

  imageCount++;
  String filename = "/image_" + String(imageCount) + ".jpg";
  
  File file = SPIFFS.open(filename, FILE_WRITE);
  if (!file) {
    Serial.println("✗ Failed to open file for writing");
    esp_camera_fb_return(fb);
    return;
  }

  file.write(fb->buf, fb->len);
  file.close();
  
  Serial.printf("✓ Image saved: %s (%d bytes, %dx%d)\n", 
                filename.c_str(), fb->len, fb->width, fb->height);
  
  esp_camera_fb_return(fb);

  // Show storage info
  size_t usedBytes = SPIFFS.usedBytes();
  size_t totalBytes = SPIFFS.totalBytes();
  Serial.printf("Storage: %d KB / %d KB used\n", usedBytes/1024, totalBytes/1024);
}

void listImages() {
  Serial.println("\nSaved images:");
  Serial.println("-------------");
  
  File root = SPIFFS.open("/");
  File file = root.openNextFile();
  int count = 0;
  size_t totalSize = 0;
  
  while(file){
    if(!file.isDirectory()){
      Serial.printf("%s - %d bytes\n", file.name(), file.size());
      totalSize += file.size();
      count++;
    }
    file = root.openNextFile();
  }
  
  Serial.printf("\nTotal: %d images, %d KB\n", count, totalSize/1024);
}

void deleteAllImages() {
  Serial.println("Deleting all images...");
  
  File root = SPIFFS.open("/");
  File file = root.openNextFile();
  int count = 0;
  
  while(file){
    if(!file.isDirectory()){
      String filename = String(file.name());
      file.close();
      SPIFFS.remove(filename);
      Serial.printf("Deleted: %s\n", filename.c_str());
      count++;
    }
    file = root.openNextFile();
  }
  
  Serial.printf("✓ Deleted %d images\n", count);
  imageCount = 0;
}

void loop() {
  if (Serial.available()) {
    char cmd = Serial.read();
    
    switch(cmd) {
      case 'c':
      case 'C':
        captureAndSave();
        break;
        
      case 'l':
      case 'L':
        listImages();
        break;
        
      case 'd':
      case 'D':
        deleteAllImages();
        break;
        
      default:
        // Ignore other characters
        break;
    }
  }
  
  delay(100);
}
