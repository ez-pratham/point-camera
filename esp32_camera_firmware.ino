#include "esp_camera.h"
#include "SD_MMC.h"
#include "FS.h"
#include "soc/soc.h"
#include "soc/rtc_cntl_reg.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Pins
#define OLED_SDA 13
#define OLED_SCL 4   // PCB uses GPIO 4 (avoid GPIO 3, which conflicts with ESP32-CAM-MB RX)
#define BTN_PIN  12  // Resistor-ladder ADC input on PCB

// AI-Thinker ESP32-CAM camera pins
#define PWDN_GPIO_NUM   32
#define RESET_GPIO_NUM  -1
#define XCLK_GPIO_NUM    0
#define SIOD_GPIO_NUM   26
#define SIOC_GPIO_NUM   27
#define Y9_GPIO_NUM     35
#define Y8_GPIO_NUM     34
#define Y7_GPIO_NUM     39
#define Y6_GPIO_NUM     36
#define Y5_GPIO_NUM     21
#define Y4_GPIO_NUM     19
#define Y3_GPIO_NUM     18
#define Y2_GPIO_NUM      5
#define VSYNC_GPIO_NUM  25
#define HREF_GPIO_NUM   23
#define PCLK_GPIO_NUM   22

Adafruit_SSD1306 display(128, 64, &Wire, -1);

int picCounter = 1;
bool sdOK = false;
bool oledOK = false;


const uint8_t bayer[4][4] = {
  { 0,  8,  2, 10},
  {12,  4, 14,  6},
  { 3, 11,  1,  9},
  {15,  7, 13,  5}
};

bool initCamera(pixformat_t fmt, framesize_t size) {
  camera_config_t config = {};  
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer   = LEDC_TIMER_0;
  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;
  config.pin_xclk  = XCLK_GPIO_NUM;
  config.pin_pclk  = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href  = HREF_GPIO_NUM;
  config.pin_sccb_sda = SIOD_GPIO_NUM;
  config.pin_sccb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn  = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = fmt;
  config.frame_size   = size;
  config.jpeg_quality = 10;
  config.fb_count     = 1;
  config.fb_location  = psramFound() ? CAMERA_FB_IN_PSRAM : CAMERA_FB_IN_DRAM;
  config.grab_mode    = CAMERA_GRAB_WHEN_EMPTY;  

  return esp_camera_init(&config) == ESP_OK;
}

bool startPreviewMode() {
  return initCamera(PIXFORMAT_GRAYSCALE, FRAMESIZE_QQVGA);
}

void showMessage(const char *l1, const char *l2 = "") {
  if (!oledOK) return;
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 20);
  display.println(l1);
  display.setCursor(0, 36);
  display.println(l2);
  display.display();
}

void drawPreview() {
  camera_fb_t *fb = esp_camera_fb_get();
  if (!fb) return;

  if (oledOK && fb->format == PIXFORMAT_GRAYSCALE) {
    display.clearDisplay();
    for (int y = 0; y < 64; y++) {
      int sy = (y * fb->height) / 64;
      for (int x = 0; x < 128; x++) {
        int sx = (x * fb->width) / 128;
        uint8_t g = fb->buf[sy * fb->width + sx];
        uint8_t threshold = bayer[y & 3][x & 3] * 16 + 8;
        if (g > threshold) {
          display.drawPixel(x, y, SSD1306_WHITE);
        }
      }
    }
    display.display();
  }

  esp_camera_fb_return(fb);
}

bool shutterPressed() {

  return analogRead(BTN_PIN) > 3550;
}

void capturePhoto() {
  if (!sdOK) {
    showMessage("No SD card!");
    delay(1500);
    return;
  }

  showMessage("Taking photo...");

  esp_camera_deinit();
  if (!initCamera(PIXFORMAT_JPEG, psramFound() ? FRAMESIZE_UXGA : FRAMESIZE_SVGA)) {
    showMessage("Camera error");
    delay(1500);
    startPreviewMode();
    return;
  }

  // Let auto-exposure settle
  for (int i = 0; i < 5; i++) {
    camera_fb_t *f = esp_camera_fb_get();
    if (f) esp_camera_fb_return(f);
    delay(60);
  }

  camera_fb_t *fb = esp_camera_fb_get();
  if (!fb) {
    showMessage("Capture failed");
  } else {
    char path[24];
    do {
      snprintf(path, sizeof(path), "/pic_%04d.jpg", picCounter++);
    } while (SD_MMC.exists(path));

    File file = SD_MMC.open(path, FILE_WRITE);
    if (file) {
      file.write(fb->buf, fb->len);
      file.close();
      showMessage("Saved!", path + 1);
    } else {
      showMessage("SD write failed");
    }
    esp_camera_fb_return(fb);
  }
  delay(1500);

  esp_camera_deinit();
  if (!startPreviewMode()) {
    showMessage("Preview restart", "failed");
    delay(1500);
  }
}

void setup() {
  WRITE_PERI_REG(RTC_CNTL_BROWN_OUT_REG, 0);

  Wire.begin(OLED_SDA, OLED_SCL);
  Wire.setClock(400000);
  oledOK = display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  showMessage("Starting...");

  // 1-bit SD mode frees up GPIO 12, 13, and 4
  sdOK = SD_MMC.begin("/sdcard", true);

  if (!startPreviewMode()) {
    showMessage("Camera init", "failed");
    while (true) delay(1000);
  }

  // Advance counter once on boot so capture doesn't scan from 1 every shot
  if (sdOK) {
    char path[24];
    while (true) {
      snprintf(path, sizeof(path), "/pic_%04d.jpg", picCounter);
      if (!SD_MMC.exists(path)) break;
      picCounter++;
    }
  } else {
    showMessage("SD card not found");
    delay(1500);
  }
}

void loop() {
  drawPreview();

  static uint32_t lastPress = 0;
  if (shutterPressed() && millis() - lastPress > 500) {
    lastPress = millis();
    capturePhoto();
  }
}
