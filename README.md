# Arduino-Bluetooth-Robot-Car

Arduino project for a Bluetooth-controlled robot car (slave module) using the HC-05 Bluetooth module. The car receives commands from a master device (mobile app, PC, or another Arduino) to move forward, backward, left, right, boost, or stop.

---

## 📦 Features

- Move robot forward, backward, left, right, and boost.
- Stop motors on unrecognized commands.
- Serial Monitor logs received commands.
- Easy to integrate with Bluetooth apps for remote control.

---

## 🔧 Hardware Requirements

- Arduino Uno (or compatible board)
- HC-05 Bluetooth module
- L298N Motor Driver or H-bridge setup
- DC motors with wheels
- Jumper wires
- Power supply for motors

---

## 📌 Wiring

**Bluetooth Module**
| HC-05 Pin | Arduino Pin |
|-----------|-------------|
| TXD       | 2 (RX SoftwareSerial) |
| RXD       | 3 (TX SoftwareSerial) |
| VCC       | 5V          |
| GND       | GND         |

**Motors (H-Bridge/L298N)**
| Motor Pin | Arduino Pin |
|-----------|-------------|
| ENA       | 5           |
| IN1       | 7           |
| IN2       | 8           |
| ENB       | 6           |
| IN3       | 9           |
| IN4       | 10          |

---

## 📝 Installation

1. Connect all components according to the wiring table.
2. Open Arduino IDE.
3. Copy or open the `Bluetooth_Robot_Slave.ino` code.
4. Upload to Arduino.

---

## 🚀 Usage

1. Pair the HC-05 module with a mobile app or PC.
2. Send commands like:
   - `FORWARD`
   - `BACKWARD`
   - `LEFT`
   - `RIGHT`
   - `BOOST`
3. Observe the robot moving accordingly.
4. Serial Monitor logs received commands for debugging.

---

## 💡 Extending the Project

- Combine with ultrasonic sensor for obstacle avoidance.
- Integrate with IR or smartphone joystick control.
- Add speed control based on distance or command type.

---

## ⚡ License

This project is licensed under the MIT License – see the [LICENSE](LICENSE) file for details.
