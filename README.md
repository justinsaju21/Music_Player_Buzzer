# ESP32 WiFi Music Player

A web-controlled music player powered by an ESP32 and a piezo buzzer. This project allows you to play various pre-programmed melodies through a web interface hosted directly on the ESP32.

## Features

- **Web Interface**: Clean, responsive UI to control playback from any browser.
- **Song Library**: Includes a collection of classic and pop culture melodies:
  - Happy Birthday
  - Mary Had a Little Lamb
  - Twinkle Twinkle Little Star
  - Ode to Joy
  - Jingle Bells
  - Super Mario Bros Theme
  - Fur Elise
  - When The Saints Go Marching In
  - Star Wars Theme
- **Non-Blocking Playback**: Uses non-blocking timing logic so the web server remains responsive while music plays.
- **Theme Support**: Includes a Dark/Light mode toggle.
- **Status Monitoring**: Real-time updates on playback status in the web UI.

## Hardware Requirements

- **ESP32 Development Board**
- **Passive/Active Buzzer** (Connected to GPIO 27)
- **USB Cable** for programming and power

## Wiring

| ESP32 Pin | Component |
|-----------|-----------|
| GPIO 27   | Buzzer (+) |
| GND       | Buzzer (-) |

*(Check the `buzzerPin` variable in the code if you need to use a different pin)*

## Setup & Usage

1. **Clone the Repository**:
   ```bash
   git clone <your-repo-url>
   ```

2. **Configure WiFi**:
   - Open `Music_Player.ino` in the Arduino IDE.
   - Locate the WiFi credentials section:
     ```cpp
     const char* ssid = "YOUR_WIFI_SSID";
     const char* password = "YOUR_WIFI_PASSWORD";
     ```
   - Replace `"YOUR_WIFI_SSID"` and `"YOUR_WIFI_PASSWORD"` with your actual network credentials.

3. **Upload**:
   - Select your ESP32 board in Arduino IDE.
   - Select the correct COM port.
   - Click **Upload**.

4. **Run**:
   - Open the Serial Monitor (115200 baud).
   - Reset the ESP32.
   - Note the IP address printed (e.g., `192.168.1.100`).
   - Enter that IP address in your web browser.

## License

This project is open source. Feel free to modify and share!
