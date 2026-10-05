#include "text_renderer.h"

// Minecraft font
uint64_t charmap[96] = {
  0x0000000000000000, 0x0001000101010101, 0x0000000000000505, 0x000a0a1f0a1f0a0a, 0x00040f100e011e04, 0x0011120204080911, 0x0016090d16040a04, 0x0000000000000101, 
  0x0004020101010204, 0x0001020404040201, 0x0000000000050205, 0x000004041f040400, 0x0101000000000000, 0x000000001f000000, 0x0001000000000000, 0x0001020204080810, 
  0x000e11131519110e, 0x001f040404040604, 0x001f11020c10110e, 0x000e11100c10110e, 0x0010101f11121418, 0x000e1110100f011f, 0x000e11110f01020c, 0x000404040810111f, 
  0x000e11110e11110e, 0x000608101e11110e, 0x0001000000010000, 0x0101000000010000, 0x0008040201020408, 0x00001f00001f0000, 0x0001020408040201, 0x000400040810110e, 
  0x1e013d252d211e00, 0x00111111111f110e, 0x000f1111110f110f, 0x000e11010101110e, 0x000f11111111110f, 0x001f01010107011f, 0x000101010107011f, 0x000e11111119011e, 
  0x00111111111f1111, 0x0007020202020207, 0x000e111010101010, 0x0011111109070911, 0x001f010101010101, 0x0011111111151b11, 0x0011111119151311, 0x000e11111111110e, 
  0x00010101010f110f, 0x001609111111110e, 0x00111111110f110f, 0x000e1110100e011e, 0x000404040404041f, 0x000e111111111111, 0x00040a0a11111111, 0x00111b1511111111, 
  0x001111110a040a11, 0x0004040404040a11, 0x001f01020408101f, 0x0007010101010107, 0x0010080804020201, 0x0007040404040407, 0x0000000000110a04, 0x1f00000000000000, 
  0x0000000000000201, 0x001e111e100e0000, 0x000f1111130d0101, 0x000e1101110e0000, 0x001e111119161010, 0x001e011f110e0000, 0x00020202020f020c, 0x0f101e11111e0000, 
  0x00111111130d0101, 0x0001010101010001, 0x0e11111010100010, 0x0009050305090101, 0x0002010101010101, 0x00111115150b0000, 0x00111111110f0000, 0x000e1111110e0000, 
  0x01010f11130d0000, 0x10101e1119160000, 0x00010101130d0000, 0x000f100e011e0000, 0x0004020202070202, 0x001e111111110000, 0x00040a1111110000, 0x001e151511110000, 
  0x00110a040a110000, 0x0f101e1111110000, 0x001f0204081f0000, 0x0004020201020204, 0x0001010101010101, 0x0001020204020201, 0x0000000000001926, 0x0000000000000000, 
};
uint8_t charWidths[96] = {
  5, 2, 2, 6, 6, 6, 6, 2, 4, 4, 4, 6, 2, 6, 2, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 2, 2, 5, 6, 5, 6,
  7, 6, 6, 6, 6, 6, 6, 6, 6, 4, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 4, 6, 4, 6, 6,
  3, 6, 6, 6, 6, 6, 5, 6, 6, 2, 6, 5, 3, 6, 6, 6, 6, 6, 6, 6, 4, 6, 6, 6, 6, 6, 6, 4, 2, 4, 7, 0
};


TextRenderer::TextRenderer(uint16_t* buf) {
  spriteBuf = buf;
}


// Draw text to the buffer at a specified location
void TextRenderer::drawText(const char* text, int x, int y, int s, uint16_t color) {
  cursorX = x;
  cursorY = y;
  lineX = x;
  scale = s;
  // Iterate over each character
  for (int i = 0; text[i] != 0x00; i++) {
    // Skip if character would go out of bounds
    if (cursorX >= 0 && cursorX + 8 * scale <= 240 && cursorY >= 0 && cursorY + 8 * scale <= 320)
      // Draw character
      drawChar(text[i], cursorX, cursorY, s, color);
    // Advance cursor by character's width
    if (text[i] >= 32 && text[i] <= 127)
      cursorX += s * charWidths[text[i] - 32];
    // Advance cursor down if newline
    if (text[i] == 0x0A) {
      cursorX = lineX;
      cursorY += s * 9;
    }
  }
}


// Append text to previously drawn text
void TextRenderer::appendText(const char* text, uint16_t color) {
  // Iterate over each character
  for (int i = 0; text[i] != 0x00; i++) {
    // Skip if character would go out of bounds
    if (cursorX >= 0 && cursorX + 8 * scale <= 240 && cursorY >= 0 && cursorY + 8 * scale <= 320)
      // Draw character
      drawChar(text[i], cursorX, cursorY, scale, color);
    // Advance cursor by character's width
    if (text[i] >= 32 && text[i] <= 127)
      cursorX += scale * charWidths[text[i] - 32];
    // Advance cursor down if newline
    if (text[i] == 0x0A) {
      cursorX = lineX;
      cursorY += scale * 9;
    }
  }
}


// Draw a single character
void TextRenderer::drawChar(char c, int x, int y, int s, uint16_t color) {
  if (c < 33 || c > 127) return; // Non-printable characters (space included)

  // Fix color byte order
  color = (color << 8) | (color >> 8);

  // Iterate over each bit in charmap
  for (int i = 0; i < 64; i++) {

    // Bit is set, set pixel(s)
    if (charmap[c - 32] & (1ULL << i)) {

      // Compute coords of bit
      int x_ = x + s * (i & 0x07);
      int y_ = y + s * (i >> 3);

      if (s == 1) {
        spriteBuf[240 * y_ + x_] = color;
      }
      else if (s == 2) {
        spriteBuf[240 * y_ + x_] = color;
        spriteBuf[240 * y_ + x_ + 1] = color;
        spriteBuf[240 * y_ + 240 + x_] = color;
        spriteBuf[240 * y_ + 240 + x_ + 1] = color;
      }
      else if (s == 3) {
        spriteBuf[240 * y_ + x_] = color;
        spriteBuf[240 * y_ + x_ + 1] = color;
        spriteBuf[240 * y_ + x_ + 2] = color;
        spriteBuf[240 * y_ + 240 + x_] = color;
        spriteBuf[240 * y_ + 240 + x_ + 1] = color;
        spriteBuf[240 * y_ + 240 + x_ + 2] = color;
        spriteBuf[240 * y_ + 480 + x_] = color;
        spriteBuf[240 * y_ + 480 + x_ + 1] = color;
        spriteBuf[240 * y_ + 480 + x_ + 2] = color;
      }
    }
  }
}