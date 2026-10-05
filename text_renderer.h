#include <Arduino.h>

class TextRenderer {
  public:
    TextRenderer(uint16_t* spriteBuf);
    void drawText(const char* text, int x, int y, int s, uint16_t color);
    void appendText(const char* text, uint16_t color);
    int cursorX;
    int cursorY;
    int lineX;
    int scale;
  
  private:
    void drawChar(char c, int x, int y, int s, uint16_t color);
    uint16_t* spriteBuf;
};
