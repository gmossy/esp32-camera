/*
 * XIAO ESP32-S3 Camera Test
 * 
 * This sketch tests the camera initialization and captures a test image.
 * It prints camera status and image information to the Serial Monitor.
 * 
 * Board Settings:
 * - Board: XIAO_ESP32S3
 * - PSRAM: OPI PSRAM (REQUIRED!)
 * - Upload Speed: 921600
 * 
 * Hardware: Seeed Studio XIAO ESP32-S3 Sense
 */

#include "esp_camera.h"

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

void setup() {
  Serial.begin(115200);
  Serial.setDebugOutput(true);
  Serial.println();
  Serial.println("XIAO ESP32-S3 Camera Test");
  Serial.println("=========================");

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
  config.frame_size = FRAMESIZE_UXGA;  // 1600x1200
  config.pixel_format = PIXFORMAT_JPEG;
  config.grab_mode = CAMERA_GRAB_WHEN_EMPTY;
  config.fb_location = CAMERA_FB_IN_PSRAM;
  config.jpeg_quality = 12;  // 0-63, lower means higher quality
  config.fb_count = 1;

  // Check if PSRAM is available
  if(psramFound()){
    Serial.println("✓ PSRAM found");
    config.fb_count = 2;
    config.grab_mode = CAMERA_GRAB_LATEST;
  } else {
    Serial.println("✗ PSRAM not found! Camera may not work properly.");
    Serial.println("  Please enable PSRAM: Tools → PSRAM → OPI PSRAM");
    config.frame_size = FRAMESIZE_SVGA;
    config.fb_location = CAMERA_FB_IN_DRAM;
  }

  // Initialize camera
  Serial.println("\nInitializing camera...");
  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    Serial.printf("✗ Camera init failed with error 0x%x\n", err);
    Serial.println("\nTroubleshooting:");
    Serial.println("1. Ensure PSRAM is enabled in Tools menu");
    Serial.println("2. Check camera module is properly connected");
    Serial.println("3. Try pressing RESET button on the board");
    return;
  }
  Serial.println("✓ Camera initialized successfully!");

  // Get camera sensor
  sensor_t * s = esp_camera_sensor_get();
  if (s == NULL) {
    Serial.println("✗ Failed to get camera sensor");
    return;
  }

  // Print camera sensor info
  Serial.println("\nCamera Sensor Information:");
  Serial.println("--------------------------");
  Serial.printf("Sensor PID: 0x%02X\n", s->id.PID);
  Serial.printf("Sensor VER: 0x%02X\n", s->id.VER);
  
  // Configure sensor settings for better image quality
  s->set_brightness(s, 0);     // -2 to 2
  s->set_contrast(s, 0);       // -2 to 2
  s->set_saturation(s, 0);     // -2 to 2
  s->set_special_effect(s, 0); // 0 to 6 (0 - No Effect)
  s->set_whitebal(s, 1);       // 0 = disable , 1 = enable
  s->set_awb_gain(s, 1);       // 0 = disable , 1 = enable
  s->set_wb_mode(s, 0);        // 0 to 4 - if awb_gain enabled
  s->set_exposure_ctrl(s, 1);  // 0 = disable , 1 = enable
  s->set_aec2(s, 0);           // 0 = disable , 1 = enable
  s->set_ae_level(s, 0);       // -2 to 2
  s->set_aec_value(s, 300);    // 0 to 1200
  s->set_gain_ctrl(s, 1);      // 0 = disable , 1 = enable
  s->set_agc_gain(s, 0);       // 0 to 30
  s->set_gainceiling(s, (gainceiling_t)0);  // 0 to 6
  s->set_bpc(s, 0);            // 0 = disable , 1 = enable
  s->set_wpc(s, 1);            // 0 = disable , 1 = enable
  s->set_raw_gma(s, 1);        // 0 = disable , 1 = enable
  s->set_lenc(s, 1);           // 0 = disable , 1 = enable
  s->set_hmirror(s, 0);        // 0 = disable , 1 = enable
  s->set_vflip(s, 0);          // 0 = disable , 1 = enable
  s->set_dcw(s, 1);            // 0 = disable , 1 = enable
  s->set_colorbar(s, 0);       // 0 = disable , 1 = enable

  Serial.println("✓ Camera settings configured");

  // Capture a test image
  Serial.println("\nCapturing test image...");
  camera_fb_t * fb = esp_camera_fb_get();
  if (!fb) {
    Serial.println("✗ Camera capture failed");
    return;
  }

  Serial.println("✓ Image captured successfully!");
  Serial.println("\nImage Information:");
  Serial.println("------------------");
  Serial.printf("Width: %d pixels\n", fb->width);
  Serial.printf("Height: %d pixels\n", fb->height);
  Serial.printf("Size: %d bytes\n", fb->len);
  Serial.printf("Format: %s\n", fb->format == PIXFORMAT_JPEG ? "JPEG" : "Other");
  Serial.printf("Timestamp: %lld\n", fb->timestamp.tv_sec);

  // Return the frame buffer back to the driver
  esp_camera_fb_return(fb);

  Serial.println("\n✓ Camera test completed successfully!");
  Serial.println("\nYou can now:");
  Serial.println("- Upload the CameraWebServer example to stream video");
  Serial.println("- Upload the CameraCapture example to save images");
  Serial.println("- Build your own camera application");
}

void loop() {
  // Capture and display image info every 5 seconds
  delay(5000);
  
  Serial.println("\nCapturing image...");
  camera_fb_t * fb = esp_camera_fb_get();
  if (!fb) {
    Serial.println("✗ Capture failed");
    return;
  }
  
  Serial.printf("✓ Captured: %dx%d, %d bytes\n", fb->width, fb->height, fb->len);
  esp_camera_fb_return(fb);
}
