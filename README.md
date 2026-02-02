# Proyecto DS18B20 con MQTT y LED Control

Este proyecto ESP32 publica la temperatura del sensor DS18B20 cada segundo al broker EMQX y controla un LED mediante MQTT.

## Hardware
* ESP32 (cualquier modelo)
* Sensor DS18B20 (conectado al pin GPIO 21)
* LED (conectado al pin GPIO 18)
* Resistencia 4.7kΩ (pull-up para DS18B20)
* Resistencia 220Ω-330Ω (limitadora para LED)

## Funcionalidad
* **Publicación:** Temperatura en tópico `test/temp` cada 1 segundo
* **Suscripción:** Control de LED mediante tópico `test/led` (ON/OFF)

## Configuración MQTT
* **Broker:** EMQX
* **Tópico publicación:** `test/temp`
* **Tópico suscripción:** `test/led`
* **Payloads para control LED:**
  - `"ON"` → Enciende el LED
  - `"OFF"` → Apaga el LED

## Conexiones
* **DS18B20:**
  - VCC → 3.3V
  - GND → GND
  - DATA → GPIO 21 (con resistencia pull-up 4.7kΩ a 3.3V)
* **LED:**
  - Ánodo (+) → GPIO 18 (con resistencia limitadora 220Ω)
  - Cátodo (-) → GND