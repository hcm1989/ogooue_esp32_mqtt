# ESP32-S2 Remote Module — Smart HVAC Energy Management

**Firmware for the ESP32-S2 remote modules** of the Smart HVAC Energy Management system.

This code runs on the ESP32-S2 boards that control contactors and relays, read sensors, and communicate with the central unit via MQTT. It also provides a local fallback web interface when the central unit is unavailable.

It is the remote-module software component of the prototype documented in the main repository:

**[Smart-HVAC-Energy-Management](https://github.com/hcm1989/Smart-HVAC-Energy-Management)**

## Main Features

- MQTT client (publish sensor data, subscribe to control commands)
- Control of relays and contactors via GPIO
- Digital and analog sensor reading (temperature via DHT11, door/window status, etc.)
- Local web interface (SPIFFS) for configuration and monitoring
- Access Point or Station mode support
- Wi-Fi configuration via captive portal
- Real-time status updates via WebSockets
- OTA update support

## Local Web Interface

![ESP32 Local Dashboard](images/dashboard.png)

*Local dashboard running on the ESP32-S2 showing Wi-Fi status, MQTT connection, analog inputs, digital inputs and outputs.*

The ESP32 hosts a local web interface (stored in the `data/` folder and served from SPIFFS). It allows:

- Wi-Fi and MQTT configuration
- Viewing digital input/output status
- Manual control when the central unit is offline
- Device information and reboot

## Technology Stack

| Component          | Technology                          |
|--------------------|-------------------------------------|
| Microcontroller    | ESP32-S2                            |
| Language           | C / C++ (Arduino framework)         |
| Communication      | MQTT (PubSubClient), Wi-Fi          |
| Local interface    | AsyncWebServer, WebSockets, SPIFFS  |
| Sensors            | DHT11 (temperature/humidity)        |
| Frontend (local)   | HTML, CSS, JavaScript (Materialize) |

## Project Structure

```
├── ogooue_esp32_mqtt.ino     # Main firmware
├── connect.h                 # Wi-Fi / connection helpers
├── data/                     # SPIFFS web files (HTML, CSS, JS, images)
│   ├── *.html                 # Local web pages
│   ├── css/
│   ├── js/
│   └── image/
└── WF_S_S_4@2x.png          # Project image
```

## Related Repositories

- Full system overview, architecture and prototype photos:  
  **[Smart-HVAC-Energy-Management](https://github.com/hcm1989/Smart-HVAC-Energy-Management)**

- Django central unit (Raspberry Pi):  
  **[djangoProjectOgooueBackupV2](https://github.com/hcm1989/djangoProjectOgooueBackupV2/tree/master)**

## Notes

- This firmware runs on the ESP32-S2 remote modules of the prototype.
- Configuration (Wi-Fi credentials, MQTT broker, etc.) is stored in SPIFFS and should never contain real secrets in the repository.
- The local web interface was originally developed with Portuguese labels for the thesis prototype. The application logic is language-independent.

---

*Part of the Master's thesis project by Hélder Mateus — Smart HVAC Energy Management System.*
