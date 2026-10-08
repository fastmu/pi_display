This is the source code for the Pi Pico microcontroller which controls the display on the front of the Minecraft Club server.

This code was written for a single purpose and is not designed for public use. It is provided here primarily to aid in documentation and maintainability.

The code should be compiled by the Arduino IDE with the TFT_eSPI library.

Serial data format (little-endian):
2 byte uint	Server CPU usage (%)
4 byte uint	Server memory total (MB)
4 byte uint	Server memory usage (MB)
4 byte uint	Server disk total (MB)
4 byte uint	Server disk usage (MB)
1 byte bool	Minecraft server online status
4 byte uint	Minecraft server microseconds per tick
1 byte uint	Minecraft server player count
[min(16, player count)] null-terminated strings		Minecraft server player names
