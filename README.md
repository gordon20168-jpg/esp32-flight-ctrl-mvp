# esp32-flight-ctrl-mvp
ESP32 flight controller MVP: blink, MAC address check, Wokwi MPU6050 &amp; joystick simulation.

# esp32-flight-ctrl-mvp

ESP32 flight controller MVP: blink, MAC address check, Wokwi MPU6050 & joystick simulation.

## Hardware & MAC Address

- **Board A (`ESP32-D0WD-V3 rev3.1`)**: `d4:e9:f4:a2:2a:18`

## Today's Progress

- [x] Set up Arduino IDE and ESP32 board support; verified serial port (`COM3`)
- [x] Tested onboard LED blink and Serial Monitor output (`01_blink_serial/`)
- [x] Read and recorded ESP32 MAC address (`d4:e9:f4:a2:2a:18`) (`02_mac_reader/`)
- [ ] Wokwi simulation with ESP32, MPU6050 (roll / pitch), and analog joystick (X / Y) (`03_wokwi_imu_joystick/`)
- [ ] Upload code and simulation screenshot to GitHub (`docs/`)

## Project Structure

- `01_blink_serial/` — LED blink and Serial Monitor test
- `02_mac_reader/` — ESP32 MAC address reader
- `03_wokwi_imu_joystick/` — Wokwi MPU6050 attitude + joystick simulation
- `docs/` — MAC notes (`mac_notes.md`) and Wokwi simulation screenshots

# esp32-flight-ctrl-mvp

ESP32 flight controller MVP: dual-ESP32 ESP-NOW wireless link, joystick telemetry, and packet loss / latency checks.

## Hardware & MAC Address

- **Tx (Transmitter)**: ESP32 development board (3.3V supply for joystick; `VRx` -> `GPIO 34`, `VRy` -> `GPIO 35`, `SW` -> `GPIO 32`)
- **Rx (Receiver)**: ESP32 development board (`d4:e9:f4:a2:2a:18`)
- **Joystick**: Dual-axis analog joystick module (powered via `3V3`)

## Today's Progress

- [x] Tested both ESP32 boards individually (Blink) and labeled `Tx` / `Rx`
- [x] Verified Rx STA MAC address (`d4:e9:f4:a2:2a:18`)
- [x] Built and tested ESP-NOW counter link (`Tx` -> `Rx`)
- [x] Connected analog joystick to `Tx` and transmitted `X`, `Y`, and `SW` over ESP-NOW (`0` packet loss on initial test)
- [ ] Complete extended packet-loss, distance, and response latency test (`04_espnow_joystick/`)

## Project Structure

- `01_blink_serial/` — LED blink and Serial Monitor test
- `02_mac_reader/` — ESP32 MAC address reader
- `03_espnow_counter/` — ESP-NOW counter transmitter and receiver
- `04_espnow_joystick/` — ESP-NOW joystick (`X`, `Y`, `SW`) transmitter and receiver
- `docs/` — MAC notes, wiring notes, and test logs

- # esp32-flight-ctrl-mvp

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
- [ ] Solder pin headers firmly, re-verify level calibration (`Roll` & `Pitch` ~ `0°`), and merge MPU6050 readings into `Rx` ESP-NOW receiver loop (`>= 50 Hz`)

## Project Structure

- `01_blink_serial/` — LED blink and Serial Monitor test
- `02_mac_reader/` — ESP32 MAC address reader
- `03_espnow_counter/` — ESP-NOW counter transmitter and receiver
- `04_espnow_joystick/` — ESP-NOW joystick (`X`, `Y`, `SW`) transmitter and receiver
- `05_mpu6050_test/` — I2C scanner and `MPU6050_light` angle reader (`i2c_scanner.ino`, `mpu6050_angles.ino`)
- `docs/` — MAC notes, wiring notes, and test logs
