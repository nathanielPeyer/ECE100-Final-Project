# 🚨 ESP32 Emergency Lighting Control System

This project implements a **Wi-Fi enabled emergency lighting controller** using an **ESP32**. It creates a web-based control panel that allows remote operation of vehicle lights and siren modes, simulating a Federal Signal-style ELS (Emergency Lighting System).  

The ESP32 hosts its own Wi-Fi access point, providing a web interface for toggling flood lights, selecting light patterns, and switching siren modes.  

---

## ✨ Features
- **Wi-Fi Access Point**  
  - SSID: `LBFRD Medic 354`  - this is customizable
  - Password: `StudcomOps1`  - this is customizable
- **Web UI Controls**  
  - Floodlights (Front, Rear, Left, Right)  
  - Park light mode  
  - Emergency lighting positions **0, 1, 2, 3** (exclusive selector)  
  - Siren mode selection (OFF, WAIL, YELP, PRIORITY, MANUAL, Q2B, POWER CALL)  
  - Volume control knob (UI only)  
- **Lighting Patterns**  
  - **Position 1**: Slow flash sequence  
  - **Position 2**: Fast alternating red/blue + regular lights  
  - **Position 3**: Alternating left/right side lights  
- **Hardware Test**  
  - All lights turn on briefly at startup to verify wiring.

---

## 🛠️ Hardware Setup
The system uses digital output pins on the ESP32 to control LEDs (or relays/mosfets for real lights).  
Update pin mappings if your wiring differs.

### Pin Assignments
| Function        | Pin |
|-----------------|-----|
| RED1            | 23  |
| BLUE1           | 22  |
| RED2            | 32  |
| BLUE2           | 13  |
| FRONT FLOOD     | 1   |
| LEFT REG1/2     | 3, 18 |
| LEFT FLOOD1/2   | 21, 19 |
| RIGHT REG1/2    | 33, 27 |
| RIGHT FLOOD     | 25  |
| REAR REG1–6     | 5, 17, 16, 35, 14, 12 |
| REAR FLOOD      | 4   |

---

## 🚀 Getting Started

### Prerequisites
- ESP32 board  
- Arduino IDE (or PlatformIO)  
- Install ESP32 board package in Arduino IDE  

### Upload Instructions
1. Open the sketch in Arduino IDE.  
2. Select **ESP32 board** under *Tools → Board*.  
3. Flash the code to your ESP32.  

### Access the Web Panel
1. Power on the ESP32.  
2. Connect to Wi-Fi network:  
   - SSID: `LBFRD Medic 354`  
   - Password: `StudcomOps1`  
3. Open browser → go to ESP32 AP IP (shown in Serial Monitor, usually `192.168.4.1`).  

---

## 🌐 Web Interface
The control panel includes:
- **Flood Buttons** (toggle front, left, right, rear floods)  
- **PARK Button** (static pattern)  
- **Rotary Volume Knob** (demo only, no backend volume control)  
- **Siren Controls** (exclusive button group for siren tones)  
- **Position Selector (0–3)** for emergency lighting patterns  

---

## 📐 Wiring Diagram
coming soon!


---

## ⚡ Notes
- The UI state (selected buttons) persists via **localStorage** in the browser.  
- The rotary knob is **visual only** (does not control actual audio).  
- For high-power vehicle lights, use MOSFETs or relays instead of driving LEDs directly.  

---
