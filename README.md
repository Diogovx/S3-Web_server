# Weather Station Project with ESP32

## Idea

The idea of ​​this project is to create a central system where it's possible to view, through a web browser, climate data such as temperature and humidity.
The project uses the KY-015 module, which has a temperature and humidity sensor soldered onto it. This module has 3 pins: SIGNAL, VCC, and GND.

## Equipment Used

- ESP32-S3
- KY-015
- 3 jumpers

## Development Environment

- PlatformIO environment
- Arduino Framework

### Installed Libraries

- ArduinoJson
- DHT Sensor Library

### How to use

First, install the PlatformIO extension in your development environment. Create a new project based on the esp32-s3-devkitm-1 board and install the dependencies mentioned in the PlatformIO libraries tab.

Connect the sensor to a GPIO pin on the SIGNAL pin of the KY-015, connect the VCC pin to the 3.3V pin of the controller, and the GND of the sensor to the GND of the controller.
In the `config.json.example` (located in `data/config.json.example`) file, replace the **WIFI_SSID** values ​​with the SSID of the Wi-Fi network you want to connect to and replace the **WIFI_PASSWORD** field with the network password. Delete the .example at the end of the file for it to work.

Compile the project and upload it to the controller. Open the serial monitor and the server IP will be displayed; then access the page where the sensor data will be displayed.

## Next Steps

- [ ] Separate the code into different files to make the project easier to read
- [ ] Add more sensors for a greater variety of measurements
