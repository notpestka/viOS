#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h>
#include <Arduino.h>

#define TOUCH_CS   33
#define TOUCH_IRQ  36
#define TOUCH_MISO 39
#define TOUCH_MOSI 32
#define TOUCH_SCLK 25

TFT_eSPI tft = TFT_eSPI();
XPT2046_Touchscreen touch(TOUCH_CS, TOUCH_IRQ);
SPIClass touchSPI(VSPI);

// SCREEN - obrÃ³cony poziomo
int screenWidth = 240;
int screenHeight = 320;
int appSize = 40;

// System version
String sysver = "viOS 1.0";

// Aplikacje
int appTestX = 20;
int appTestY = 20;
String appTestName = "Test";

int closeSize = 40;
int closeX = 0;
int closeY = 0;

#define TS_MINX 385
#define TS_MAXX 3675
#define TS_MINY 589
#define TS_MAXY 3548

bool dragging = false;
int dragX = 0, dragY = 0;
bool testOpened = false;

// ----------- ANIMACJE -----------
void openAnimation(String icon, String appName, uint16_t bgColor) {
  tft.fillScreen(bgColor);
  
  int centerX = screenWidth / 2;
  int centerY = screenHeight / 2;
  
  for (int step = 0; step <= 10; step++) {
    float t = step / 10.0;
    
    int currentSize = 1 + (79 * t);
    int currentX = centerX - (currentSize / 2);
    int currentY = centerY - (currentSize / 2);
    
    tft.fillScreen(bgColor);
    
    tft.fillRect(currentX, currentY, currentSize, currentSize, TFT_BLUE);
    tft.drawRect(currentX, currentY, currentSize, currentSize, TFT_WHITE);
    
    if (currentSize >= 20) {
      tft.setTextColor(TFT_WHITE);
      
      int textSize = 1;
      if (currentSize >= 60) textSize = 3;
      else if (currentSize >= 40) textSize = 2;
      
      tft.setTextSize(textSize);
      
      int textWidth = icon.length() * 6 * textSize;
      int textHeight = 8 * textSize;
      int textX = currentX + (currentSize - textWidth) / 2;
      int textY = currentY + (currentSize - textHeight) / 2;
      
      tft.setCursor(textX, textY);
      tft.print(icon);
    }
    
    if (currentSize >= 40) {
      tft.setTextSize(1);
      int nameWidth = appName.length() * 6;
      int nameX = centerX - (nameWidth / 2);
      int nameY = currentY + currentSize + 5;
      tft.setCursor(nameX, nameY);
      tft.print(appName);
    }
    
    delay(15);
  }
}

void closeAnimation(String icon, String appName, uint16_t bgColor) {
  tft.fillScreen(bgColor);
  
  int centerX = screenWidth / 2;
  int centerY = screenHeight / 2;
  
  for (int step = 0; step <= 10; step++) {
    float t = step / 10.0;
    
    int currentSize = 80 - (79 * t);
    if (currentSize < 1) currentSize = 1;
    
    int currentX = centerX - (currentSize / 2);
    int currentY = centerY - (currentSize / 2);
    
    tft.fillScreen(bgColor);
    
    tft.fillRect(currentX, currentY, currentSize, currentSize, TFT_BLUE);
    tft.drawRect(currentX, currentY, currentSize, currentSize, TFT_WHITE);
    
    if (currentSize >= 20) {
      tft.setTextColor(TFT_WHITE);
      
      int textSize = 1;
      if (currentSize >= 60) textSize = 3;
      else if (currentSize >= 40) textSize = 2;
      
      tft.setTextSize(textSize);
      
      int textWidth = icon.length() * 6 * textSize;
      int textHeight = 8 * textSize;
      int textX = currentX + (currentSize - textWidth) / 2;
      int textY = currentY + (currentSize - textHeight) / 2;
      
      tft.setCursor(textX, textY);
      tft.print(icon);
    }
    
    if (currentSize >= 40) {
      tft.setTextSize(1);
      int nameWidth = appName.length() * 6;
      int nameX = centerX - (nameWidth / 2);
      int nameY = currentY + currentSize + 5;
      tft.setCursor(nameX, nameY);
      tft.print(appName);
    }
    
    delay(15);
  }
}

void drawCursor(int x, int y) {
  tft.fillCircle(x, y, 5, TFT_RED);
}

// ------------------- BOOT LOGO ------------------------
void showBootLogo() {
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_WHITE);
  tft.setTextSize(4);

  String logo = "viPhone";

  int charWidth = 6 * 4;
  int w = logo.length() * charWidth;
  int charHeight = 8 * 4;
  int h = charHeight;

  int centerX = (screenWidth - w) / 2;  
  int centerY = (screenHeight - h) / 2;

  tft.setCursor(centerX, centerY);
  tft.print(logo);

  int underlineY = centerY + h + 4;
  tft.fillRect(centerX, underlineY, w, 4, TFT_BLUE);

  tft.setTextSize(1);
  tft.setTextColor(TFT_LIGHTGREY);

  int smallW = 6 * String("Powered by viOS").length();
  int smallX = centerX + w - smallW + 10;
  int smallY = underlineY + 10;

  tft.setCursor(smallX, smallY);
  tft.print("Powered by viOS");
  
  delay(2000);
}

// ---------------- APP ICONS --------------------
void drawApp(int x, int y, String label, String icon){
  tft.fillRect(x, y, appSize, appSize, TFT_BLUE);
  tft.drawRect(x, y, appSize, appSize, TFT_WHITE);

  tft.setTextColor(TFT_WHITE);
  tft.setTextSize(3);
  tft.setCursor(x + appSize/2 - 8, y + appSize/2 - 12);
  tft.print(icon);

  tft.setTextColor(TFT_WHITE);
  tft.setTextSize(1);
  int tw = label.length() * 6;
  tft.setCursor(x + (appSize - tw)/2, y + appSize + 5);
  tft.print(label);
}

void drawMainMenu() {
  tft.fillScreen(TFT_BLACK);
  
  drawApp(appTestX, appTestY, appTestName, "HI!");
  
  tft.setTextColor(TFT_LIGHTGREY);
  tft.setTextSize(1);
  tft.setCursor(10, screenHeight - 10);
  tft.print("Version: ");
  tft.print(sysver);
}

bool isInsideRect(int x, int y, int rx, int ry){
  return (x > rx && x < rx + appSize && y > ry && y < ry + appSize);
}

bool isInsideTest(int x, int y){ return isInsideRect(x,y,appTestX,appTestY); }

// ------------------------ TEST APP ----------------------
void drawTest() {
  tft.fillScreen(TFT_BLACK);
  
  tft.fillRect(0, 0, 40, 40, TFT_RED);
  tft.drawRect(0, 0, 40, 40, TFT_WHITE);
  tft.setTextColor(TFT_WHITE);
  tft.setTextSize(2);
  tft.setCursor(12, 10);
  tft.print("X");
  
  tft.setCursor(50, 14);
  tft.print("Test App");
  
  tft.setTextColor(TFT_YELLOW);
  tft.setTextSize(4);
  
  String helloWorld = "Hello World!";
  int textWidth = helloWorld.length() * 24;
  int textX = (screenWidth - textWidth) / 2;
  int textY = screenHeight / 2 - 20;
  
  tft.setCursor(textX, textY);
  tft.print(helloWorld);
  
  tft.drawLine(20, textY + 40, screenWidth - 20, textY + 40, TFT_GREEN);
  
  tft.setTextColor(TFT_LIGHTGREY);
  tft.setTextSize(1);
  tft.setCursor(80, screenHeight - 30);
  tft.print("Test Application v1.0");
}

void openTest() {
  openAnimation("HI!", appTestName, TFT_PURPLE);
  testOpened = true;
  drawTest();
}

// ======================= SETUP ================================
void setup() {
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("\n=== viOS BOOTING ===");
  Serial.println("Version: " + sysver);
  
  tft.init();
  tft.invertDisplay(true);
  tft.setRotation(0);

  touchSPI.begin(TOUCH_SCLK, TOUCH_MISO, TOUCH_MOSI, TOUCH_CS);
  touch.begin(touchSPI);
  touch.setRotation(3);

  showBootLogo();
  drawMainMenu();
}

// ========================= LOOP ===============================
void loop() {
  if (touch.touched()) {
    TS_Point p = touch.getPoint();

    int touchX = map(p.y, TS_MINY, TS_MAXY, 0, screenWidth);
    int touchY = map(p.x, TS_MINX, TS_MAXX, screenHeight, 0);

    touchX = constrain(touchX, 0, screenWidth - 1);
    touchY = constrain(touchY, 0, screenHeight - 1);

    dragging = true;
    dragX = touchX;
    dragY = touchY;

    if (testOpened) {
      drawTest();
      drawCursor(dragX, dragY);
    } else {
      drawMainMenu();
      drawCursor(dragX, dragY);
    }

    delay(20);
  } else if (dragging) {
    if (testOpened) {
      bool dragOnX = (dragX < 40 && dragY < 40);

      if (dragOnX) {
        closeAnimation("HI!", appTestName, TFT_PURPLE);
        testOpened = false;
        drawMainMenu();
      }
    } else {
      if (isInsideTest(dragX, dragY)) openTest();
    }

    dragging = false;
  }
}