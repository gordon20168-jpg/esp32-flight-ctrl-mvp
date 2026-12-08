# esp32-flight-ctrl-mvp

ESP32 flight controller MVP: dual-ESP32 ESP-NOW wireless link, joystick telemetry, and MPU6050 attitude sensing.

## Hardware & MAC Address

- **Tx (Transmitter)**: ESP32 development board (`VRx` -> `GPIO 34`, `VRy` -> `GPIO 35`, `SW` -> `GPIO 32`, powered via `3V3`)
- **Rx (Receiver / Flight Controller)**: ESP32 development board (`d4:e9:f4:a2:2a:18`)
- **IMU Sensor**: GY-521 MPU6050 (`VCC` -> `3V3`, `GND` -> `GND`, `SDA` -> `GPIO 21`, `SCL` -> `GPIO 22`)
- **Joystick**: Dual-axis analog joystick module

## Progress

- [x] Tested both ESP32 boards individually (Blink) and labeled `Tx` / `Rx`
- [x] Verified Rx STA MAC address (`d4:e9:f4:a2:2a:18`)
- [x] Built and tested ESP-NOW counter link (`Tx` -> `Rx`)
- [x] Connected analog joystick to `Tx` and transmitted `X`, `Y`, and `SW` over ESP-NOW (`0` packet loss)
- [x] Scanned I2C bus on `Rx` (`0x68`) and read `Roll` / `Pitch` / `Yaw` using `MPU6050_light`
- [x] Soldered pin headers firmly, verified level calibration (`Roll` & `Pitch` ~ `0°`), and integrated MPU6050 into `Rx` ESP-NOW receiver loop (`~1586 Hz` loop rate, `0` packet loss)
- [ ] Connect ESC / motor or actuator output and test control mapping

## Project Structure

- `01_blink_serial/` — LED blink and Serial Monitor test
- `02_mac_reader/` — ESP32 MAC address reader
- `03_espnow_counter/` — ESP-NOW counter transmitter and receiver
- `04_espnow_joystick/` — ESP-NOW joystick (`X`, `Y`, `SW`) transmitter and receiver
- `05_mpu6050_test/` — I2C scanner and `MPU6050_light` angle reader (`i2c_scanner.ino`, `mpu6050_angles.ino`)
- `06_rx_flight_mvp/` — Integrated `Rx` loop combining ESP-NOW joystick input and `MPU6050_light` attitude output (`rx_flight_mvp.ino`)
- `docs/` — MAC notes, wiring notes, and test logs
