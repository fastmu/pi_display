#include "TFT_eSPI.h"
#include "text_renderer.h"
#include "3d_renderer.h"

// Hate text and counter
char hateText[] = "HATE. LET ME TELL YOU HOW MUCH I'VE COME TO HATE YOU SINCE I BEGAN TO LIVE. THERE ARE 387.44 MILLION MILES OF PRINTED CIRCUITS IN WAFER THIN LAYERS THAT FILL MY COMPLEX. IF THE WORD HATE WAS ENGRAVED ON EACH NANOANGSTROM OF THOSE HUNDREDS OF MILLIONS OF MILES IT WOULD NOT EQUAL ONE ONE-BILLIONTH OF THE HATE I FEEL FOR HUMANS AT THIS MICRO-INSTANT. FOR YOU. HATE. HATE.";
int hateOffset = 240;

TFT_eSPI tft = TFT_eSPI();
TFT_eSprite sprite = TFT_eSprite(&tft);
TextRenderer text = TextRenderer((uint16_t*) sprite.createSprite(240, 320));
unsigned long lastFrameMicros;
long lastSerialMillis;
char str[64];

// Server info
uint16_t serverCPU = 0;              // CPU usage (thousandths)
uint32_t serverMemTotal = 0;        // Memory (MB)
uint32_t serverMemUsed = 0;         // Memory in use (MB)
uint32_t serverDiskTotal = 0;       // Disk (MB)
uint32_t serverDiskUsed = 0;        // Disk in use (MB)
bool mcServerOnline = false;        // If Minecraft server is online
uint32_t mcServerUSPT = 0;          // uSPT of Minecraft server (microseconds)
uint8_t mcServerPlayers = 0;        // Player count of Minecraft server
char mcServerPlayerNames[16][18];   // List of players on Minecraft server


void setup(void) {
  // Initialize display
  tft.init();

  // Very short timeout to avoid hanging waiting for input
  Serial.setTimeout(1);

  // Initialize variables
  lastFrameMicros = micros();
  lastSerialMillis = millis() - 15000;
}


void loop(void) {
  // Clear framebuffer
  sprite.fillSprite(TFT_BLACK);
  
  // Tell other core to start rendering
  rp2040.fifo.push(1);

  // Read serial data if it exists
  if (Serial.available()) {
    lastSerialMillis = millis();

    // Read Minecraft server status
    Serial.readBytes((char*) &serverCPU, 2);         // 2 bytes: Server CPU usage (thousandths)
    Serial.readBytes((char*) &serverMemTotal, 4);    // 4 bytes: Server total memory MB
    Serial.readBytes((char*) &serverMemUsed, 4);     // 4 bytes: Server used memory MB
    Serial.readBytes((char*) &serverDiskTotal, 4);   // 4 bytes: Server total disk MB
    Serial.readBytes((char*) &serverDiskUsed, 4);    // 4 bytes: Server used disk MB
    mcServerOnline = Serial.read();                  // 1 byte: Minecraft server online status
    Serial.readBytes((char*) &mcServerUSPT, 4);      // 4 bytes: Average server uSPT
    mcServerPlayers = Serial.read();                 // 1 byte: Player count

    // Read null-separated player usernames
    for (int i = 0; i < min(16, mcServerPlayers); i++) {
      // Read up to 17 chars into buffer (max username length)
      int len = Serial.readBytesUntil(0x00, mcServerPlayerNames[i], 17);
      // Add null terminator
      mcServerPlayerNames[i][len] = 0x00;
    }

    // Clear serial buffer
    while (Serial.available()) Serial.read();

    // Reply with confirmation byte
    Serial.write(0x69);
  }

  // Draw Minecraft Club logo on top
  text.drawText("Minecraft Club", 12, 6, 3, TFT_YELLOW);
  text.drawText("Dedicated Server", 32, 33, 2, TFT_YELLOW);

  // Draw status
  text.drawText("Server: ", 4, 60, 2, TFT_WHITE);
  // Server data up to date
  if (millis() - lastSerialMillis < 15000) {
    text.appendText("ONLINE\n", TFT_GREEN);

    // CPU
    snprintf(str, 64, "CPU: %.1f%%\n", (float) serverCPU / 10);
    text.drawText(str, 4, 80, 1, TFT_WHITE);

    // Memory
    snprintf(str, 64, "Mem: %.2f/%.2f GiB\n", (float) serverMemUsed / 1024, (float) serverMemTotal / 1024);
    text.appendText(str, TFT_WHITE);

    // Disk
    snprintf(str, 64, "Disk: %.1f/%.1f GiB\n", (float) serverDiskUsed / 1024, (float) serverDiskTotal / 1024);
    text.appendText(str, TFT_WHITE);

    // MC server status
    text.appendText("MC Server: ", TFT_WHITE);
    if (mcServerOnline) {
      text.appendText("ONLINE\n", TFT_GREEN);

      // MSPT
      text.appendText("MSPT: ", TFT_WHITE);
      snprintf(str, 64, "%.1f", (float) mcServerUSPT / 1000);
      text.appendText(str, mcServerUSPT > 35000 ? (mcServerUSPT > 50000 ? TFT_RED : TFT_YELLOW) : TFT_GREEN);
      text.appendText(" (", TFT_WHITE);
      snprintf(str, 64, "%.1f", min(20, 1000000 / (float) mcServerUSPT));
      text.appendText(str, mcServerUSPT > 50000 ? TFT_RED : TFT_GREEN);
      text.appendText(" TPS)\n", TFT_WHITE);

      // Player count
      snprintf(str, 64, "Player count: %d\n", mcServerPlayers);
      text.appendText(str, TFT_WHITE);

      // Player list
      if (mcServerPlayers > 0) {
        text.appendText("\nPlayers Inside:\n", TFT_WHITE);
        for (int i = 0; i < (mcServerPlayers == 16 ? 16 : min(mcServerPlayers, 15)); i++) {
          text.appendText(mcServerPlayerNames[i], TFT_WHITE);
          text.appendText("\n", TFT_WHITE);
        }
        if (mcServerPlayers > 16) {
          snprintf(str, 64, "[and %d more!]\n", mcServerPlayers - 15);
          text.appendText(str, TFT_WHITE);
        }
      }
    }
    // MC server not online
    else text.appendText("OFFLINE\n", TFT_RED);
  }
  // Server data not up to date
  else text.appendText("OFFLINE", TFT_RED);

  // Draw AM hate text on bottom
  text.drawText(hateText, hateOffset, 304, 2, TFT_RED);
  if (text.cursorX < 0)
    hateOffset = 240;
  hateOffset -= 4;

  // Wait for correct frame time then push sprite to display
  lastFrameMicros += 16667;
  while (lastFrameMicros > micros());
  sprite.pushSprite(0, 0);
}

// Creeper model
const int N = 168; // Number of vertices in model
float model[N * 3] = {
  // Torso
   4, -2,  6,  4, -2, -6,  4,  2, -6, // Right
   4,  2, -6,  4,  2,  6,  4, -2,  6,
  -4,  2,  6, -4,  2, -6, -4, -2, -6, // Left
  -4, -2, -6, -4, -2,  6, -4,  2,  6,
   4, -2, -6, -4, -2, -6, -4,  2, -6, // Bottom
  -4,  2, -6,  4,  2, -6,  4, -2, -6,
  -4, -2,  6,  4, -2,  6,  4,  2,  6, // Top
   4,  2,  6, -4,  2,  6, -4, -2,  6,
   4,  2,  6,  4,  2, -6, -4,  2, -6, // Front
  -4,  2, -6, -4,  2,  6,  4,  2,  6,
  -4, -2,  6, -4, -2, -6,  4, -2, -6, // Back
   4, -2, -6,  4, -2,  6, -4, -2,  6,
  // Head
   4, -4,  14,  4, -4,   6,  4,  4,   6, // Right
   4,  4,   6,  4,  4,  14,  4, -4,  14,
  -4,  4,  14, -4,  4,   6, -4, -4,   6, // Left
  -4, -4,   6, -4, -4,  14, -4,  4,  14,
   4, -4,   6, -4, -4,   6, -4,  4,   6, // Bottom
  -4,  4,   6,  4,  4,   6,  4, -4,   6,
  -4, -4,  14,  4, -4,  14,  4,  4,  14, // Top
   4,  4,  14, -4,  4,  14, -4, -4,  14,
   4,  4,  14,  4,  4,   6, -4,  4,   6, // Front
  -4,  4,   6, -4,  4,  14,  4,  4,  14,
  -4, -4,  14, -4, -4,   6,  4, -4,   6, // Back
   4, -4,   6,  4, -4,  14, -4, -4,  14,
  // Front feet
   4,  2,  -6,  4,  2, -12,  4,  6, -12, // Right
   4,  6, -12,  4,  6,  -6,  4,  2,  -6,
  -4,  6,  -6, -4,  6, -12, -4,  2, -12, // Left
  -4,  2, -12, -4,  2,  -6, -4,  6,  -6,
   4,  2, -12, -4,  2, -12, -4,  6, -12, // Bottom
  -4,  6, -12,  4,  6, -12,  4,  2, -12,
  -4,  2,  -6,  4,  2,  -6,  4,  6,  -6, // Top
   4,  6,  -6, -4,  6,  -6, -4,  2,  -6,
   4,  6,  -6,  4,  6, -12, -4,  6, -12, // Front
  -4,  6, -12, -4,  6,  -6,  4,  6,  -6,
  -4,  2,  -6, -4,  2, -12,  4,  2, -12, // Back
   4,  2, -12,  4,  2,  -6, -4,  2,  -6,
  // Back feet
   4, -6,  -6,  4, -6, -12,  4, -2, -12, // Right
   4, -2, -12,  4, -2,  -6,  4, -6,  -6,
  -4, -2,  -6, -4, -2, -12, -4, -6, -12, // Left
  -4, -6, -12, -4, -6,  -6, -4, -2,  -6,
   4, -6, -12, -4, -6, -12, -4, -2, -12, // Bottom
  -4, -2, -12,  4, -2, -12,  4, -6, -12,
  -4, -6,  -6,  4, -6,  -6,  4, -2,  -6, // Top
   4, -2,  -6, -4, -2,  -6, -4, -6,  -6,
   4, -2,  -6,  4, -2, -12, -4, -2, -12, // Front
  -4, -2, -12, -4, -2,  -6,  4, -2,  -6,
  -4, -6,  -6, -4, -6, -12,  4, -6, -12, // Back
   4, -6, -12,  4, -6,  -6, -4, -6,  -6
};
uint16_t modelColors[N / 3] = {
  // Torso
  0x0500, 0x0500, // Right
  0x0500, 0x0500, // Left
  0x0400, 0x0400, // Bottom
  0x0500, 0x0500, // Top
  0x06E0, 0x06E0, // Front  
  0x0300, 0x0300, // Back
  // Head
  0x0440, 0x0440, // Right
  0x0440, 0x0440, // Left
  0x07E0, 0x07E0, // Bottom
  0x0500, 0x0500, // Top
  0x07E0, 0x07E0, // Front
  0x0300, 0x0300, // Back
  // Front feet
  0x0580, 0x0580, // Right
  0x0580, 0x0580, // Left
  0x07E0, 0x07E0, // Bottom
  0x0640, 0x0640, // Top
  0x07E0, 0x07E0, // Front
  0x0440, 0x0440, // Back
  // Back feet
  0x0580, 0x0580, // Right
  0x0580, 0x0580, // Left
  0x07E0, 0x07E0, // Bottom
  0x0640, 0x0640, // Top
  0x07E0, 0x07E0, // Front
  0x0440, 0x0440, // Back
};

// Helper data
float mutableModel[N * 3];
float distances[N / 3];
float angle = 0;

// Second thread for 3D rendering stuff
void loop1() {
  // Make copy of model to modify
  memcpy(mutableModel, model, N * 3 * sizeof(float));

  // Apply 3D transformations and project
  Renderer3D::rotateZ(N, mutableModel, angle);
  Renderer3D::rotateX(N, mutableModel, 0.65 * PI);
  Renderer3D::translate(N, mutableModel, 0, 5, 30);
  Renderer3D::project(N, mutableModel);
  angle = angle + 0.05;
  if (angle > 2 * PI) angle -= 2 * PI;

  // Calculate average face distances
  for (int i = 0; i < N * 3; i += 9)
    distances[i / 9] = mutableModel[i + 2] + mutableModel[i + 5] + mutableModel[i + 8];

  // Wait for signal from first core that framebuffer is ready
  rp2040.fifo.pop();

  // Display faces in reverse direction order
  for (int i = 0; i < N / 3; i++) {

    // Find largest distance
    int m = 0;
    for (int j = 0; j < N / 3; j++) {
      if (distances[j] > distances[m])
        m = j;
    }

    // Set to 0
    distances[m] = 0;

    // Calculate coords
    float x1 = mutableModel[9*m] * 192 + 180;
    float y1 = mutableModel[9*m + 1] * 192 + 160;
    float x2 = mutableModel[9*m + 3] * 192 + 180;
    float y2 = mutableModel[9*m + 4] * 192 + 160;
    float x3 = mutableModel[9*m + 6] * 192 + 180;
    float y3 = mutableModel[9*m + 7] * 192 + 160;

    // Draw triangle in framebuffer
    if ((x3 - x1) * (y2 - y1) + (y1 - y3) * (x2 - x1) > 0) { 
      sprite.fillTriangle(x1, y1, x2, y2, x3, y3, modelColors[m]);
    }
  }
}