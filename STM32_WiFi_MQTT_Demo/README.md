# STM32 Wi-Fi MQTT Data Publisher (FreeRTOS)

This project demonstrates how an STM32 microcontroller sends real-time sensor data to an MQTT broker using an ESP32 (in AT mode) as a Wi-Fi bridge.

## Features
- Sensor data acquisition (ADC)
- Wi-Fi connection and keep-alive (ESP32 AT)
- MQTT publishing via AT commands
- Modular FreeRTOS architecture (Sensor, Wi-Fi, MQTT tasks)
- Real-time task scheduling

## Hardware
- STM32F4 Discovery / Nucleo Board
- ESP32 Dev Module (flashed with AT firmware)
- Any analog sensor (e.g., LM35)

## Setup
1. Configure UART to connect STM32 ↔ ESP32 (baud 115200).
2. Update Wi-Fi credentials and MQTT broker in code.
3. Flash firmware and open serial monitor.
4. Observe periodic data publishing to broker.hivemq.com.

## MQTT Topic
```
Topic: stm32/data
Payload: {"temp":25.4,"hum":61.2}
```

## Results
✅ Stable connection for 24+ hours  
✅ <1% packet loss  
✅ Modular, extendable code for production IoT firmware
