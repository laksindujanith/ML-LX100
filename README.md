# MonoLeaf LX100 — Multi Protocol IoT Controller

![Version](https://img.shields.io/badge/Firmware-v1.0.0-059669?style=for-the-badge)
![Platform](https://img.shields.io/badge/Platform-ESP32-2563eb?style=for-the-badge)
![Mode](https://img.shields.io/badge/Operation-Standalone%20AP%20%7C%20Wi--Fi%20%7C%20MQTT-10b981?style=for-the-badge)

**MonoLeaf LX100** is a custom ESP32-S3 based industrial Multi Protocol IoT Controller.

---

## Key Features

- **100% Local Operation Without Wi-Fi Credentials:** Boots directly into Access Point mode (`LX100`) when no Wi-Fi credentials are configured, allowing full local dashboard access, manual/switch relay control, sensor monitoring, and edge automation with zero external network or router.
- **Automatic Wi-Fi Outage Failover:** When Wi-Fi credentials are saved and the network drops, the LX100 enables its fallback Access Point (`lx100`) while continuing local switch inputs, relay outputs, sensor reads, and non-blocking threshold automations.
- **4-Channel Configurable Digital Inputs:** Supports mechanical switches, buttons, or active-HIGH / active-LOW digital sensors, using a **PC817 optocoupler** and **4 jumpers** per channel so users can select between shared system power/GND and external sensor power.
- **4-Channel Relay Control:** Local switch/button/sensor triggers, web dashboard toggles, MQTT control, and NVS flash state persistence (`Preferences`).
- **6-Channel Programmable Digital I/O (`CH1–CH6`):** Configure each channel as an `Output` or as an `Input` that triggers another channel (`HIGH` or `LOW`) locally.
- **Dual Auto-Scanning I²C Buses & 1-Wire:** Automatically detects I²C environmental/air-quality sensors across `Wire` and `Wire1`, and supports `DS18B20` 1-Wire temperature probes.
- **RS-485 Modbus RTU Master:** Polls up to 20 Modbus slave sensors via `MAX485` with one-click Slave ID assignment (`Add new`).
- **mDNS, MQTT & OTA:** Accessible locally via the AP IP (`http://192.168.4.1`) or mDNS (`http://monoleaf.local`), supports custom MQTT brokers using the device MAC address, and includes **ElegantOTA** (`/update`).

---

## Hardware Architecture & Jumper Configuration

### 1. Power Supply Requirements
- **System 5V Power Input:** Use a **5V 2A** power supply connected to the system `5V` power input (`5V` / `GND`) to reliably drive the onboard relays, RS-485 transceiver, and connected sensors.
- **ESP32-S3 USB-C Input:** Use **USB-C power** connected directly to the ESP32 S3 USB-C port for power the ESP32 S3, firmware flashing.

### 2. PC817 Optocoupler Digital Inputs (4 Jumpers per Channel)
Each of the 4 digital inputs (`IN1–IN4` mapped to `GPIO 6, 7, 8, 42`) includes a **PC817 optocoupler** and **4 jumpers** for flexible sensor wiring:

| Jumper Configuration | Sensor Power & Ground Setup | Use Case |
| :--- | :--- | :--- |
| **Short first 2 jumpers** (other 2 open) | Uses the LX100's **same power and GND** reference | Standard switches, buttons, or sensors powered directly from the LX100 supply |
| **Open first 2 jumpers, short other 2** | Uses **external power** / isolated supply through the PC817 optocoupler | Sensors running on an external PSU or requiring galvanic isolation from the controller rail |

> **Wiring Note:** Always verify jumper positions before applying power to external sensors so power rails are not shorted together.

### 3. Core Pinout Reference
| Subsystem | Function / Label | ESP32 GPIO | Notes |
| :--- | :--- | :--- | :--- |
| **Relays** | Relay 1 – Relay 4 | `1, 2, 4, 5` | Active-HIGH relay driver outputs |
| **Digital Inputs** | Switch / IN 1 – 4 | `6, 7, 8, 42` | PC817 opto-isolated + 4 jumpers/ch; `INPUT_PULLUP` |
| **Expansion I/O** | `CH1 – CH6` | `10, 11, 12, 13, 14, 15` | Programmable Input / Output channels |
| **I²C Bus 1** | `SDA1 / SCL1` | `16 / 17` | 100 kHz hardware I²C (`Wire`) |
| **I²C Bus 2** | `SDA2 / SCL2` | `18 / 21` | 100 kHz hardware I²C (`Wire1`) |
| **RS-485 UART** | `TX / RX` | `38 / 39` | `Serial1` at 9600 baud (`8N1`) |
| **RS-485 Flow** | `DE / RE` | `40` | Half-duplex `MAX485` direction control |
| **1-Wire Bus** | `1-Wire Data` | `9` | DS18B20 temperature sensor bus |
| **System** | `RST` Button | `41` | Short press: Reboot \| Hold ≥ 5s: Factory Reset |
| **Indicator** | Status RGB LED | `48` | WS2812B LED via FastLED |

---

## Supported Sensors

- **I²C Bus 1 & Bus 2 (`Wire` / `Wire1`):**
  - `AHT10 / AHT20` (`0x38`) — Temperature & Humidity
  - `SHT30 / SHT31` (`0x44`, `0x45`) — Temperature & Humidity
  - `SGP30` (`0x58`) — TVOC & eCO₂
  - `BME680 / BME688` (`0x76`, `0x77`) — Environmental / Pressure / Gas
- **RS-485 Modbus RTU:** Multi-node sensors (e.g., XY-MD02 temperature/humidity nodes) read from input register `0x0001`.
- **1-Wire:** `DS18B20` temperature probes (°C and °F).

---

## Operating Modes: Standalone AP, Wi-Fi & MQTT

1. **Standalone Local Mode (No Wi-Fi Credentials):**
   - Powers up with AP SSID `LX100`. Connect a phone or laptop directly to the AP and open the embedded web UI (`http://192.168.4.1` or `http://monoleaf.local`) to control relays, configure inputs/I/O, inspect sensors, and run local automations with no external network.
2. **Wi-Fi and MQTT Integration:**
   - Click **Connect WiFi** and enter your Wi-Fi SSID, Wi-Fi Password, MQTT Broker IP, and MQTT Broker Port. The LX100 connects to your network and uses mDNS (`http://monoleaf.local`). When connected to Wi-Fi and a configured broker, it publishes telemetry and listens for commands under MAC-scoped topics. If the Wi-Fi connection drops later, the firmware re-enables the `lx100` AP while keeping local automation loops active.

---

## MQTT Topic Structure

Once connected to your MQTT broker, the LX100 uses its hardware MAC address (`<MAC>`) to publish telemetry and listen for JSON commands. See `JSON.txt` for topic and payload examples.

You can find the MAC address under `System Diagnostics` on the Web Dashboard after connecting to Wi-Fi

| Direction | Topic | Description |
| :--- | :--- | :--- |
| **Subscribe** | `lx100/<MAC>/sub` | Accepts JSON payloads for `relay`, `DIO`, `IIC`, and `OW` control/config |
| **Publish** | `lx100/<MAC>/relays` | Live state of Relays 1–4 (`r_1` to `r_4`) |
| **Publish** | `lx100/<MAC>/DIO` | States and target mappings for Expansion Channels 1–6 |
| **Publish** | `lx100/<MAC>/iic_env` | Live I²C sensor readings (`temp`, `hum`, `tvoc`, `eco2`) |
| **Publish** | `lx100/<MAC>/iic_config` | Active I²C automation threshold configuration |
| **Publish** | `lx100/<MAC>/modbus_env` | Live telemetry from all polled RS-485 Modbus slave nodes |
| **Publish** | `lx100/<MAC>/OWenv` | Live 1-Wire DS18B20 temperature (`TempC`, `TempF`) |
| **Publish** | `lx100/<MAC>/OWconfig` | Active 1-Wire automation threshold configuration |

---

## LED Status Codes & Reset Behavior

- **Yellow:** Attempting Wi-Fi connection.
- **Blue:** Connected to Wi-Fi station network.
- **Green:** MQTT broker connected.
- **Purple:** Wi-Fi connection lost; fallback AP (`lx100`) active.
- **Reset Button (`GPIO 41`):** Press `50 ms – 5 s` to reboot; hold `≥ 5 s` to clear all NVS storage namespaces and factory reset.
