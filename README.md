# RFID Access Control System

## Description
This project is a hardware-based access control system that uses RFID technology to allow or deny access based on authorized cards. The system integrates embedded hardware with programmed logic to simulate a real-world security solution.

The project demonstrates how software and hardware interact to create a functional system capable of reading inputs, processing data, and producing real-time responses.

---

## Features
- RFID card detection and identification
- Access control based on authorized IDs
- Real-time system response (grant or deny access)
- Integration between hardware components and programmed logic
- Practical implementation of embedded systems concepts

---

## Hardware Components
- RFID module
- Arduino R3
- Breadboard and wiring
- LCD screen
- LED indicators / buzzer (if used)
- Potenciometer
- Servo motor
- 3D printed door lock

---

## Demo Video

[https://youtube.com/shorts/7TLIth7O-HU?feature=share](https://www.youtube.com/shorts/7TLIth7O-HU)

---

## How It Works
1. The RFID reader scans a card.
2. The system reads the unique identifier (UID).
3. The program compares the UID with authorized values.
4. If the UID matches:
   - Access is granted. Open door, green led on.
5. If the UID does not match:
   - Access is denied, Try again (up to 3 tries). Door not open, red led on. Alarm activated with sound.
6. The system provides feedback using LEDs or other output devices.

---

## What I Learned
- Integration of hardware and software systems
- Working with RFID modules and microcontrollers
- Designing real-world embedded system solutions
- Implementing conditional logic for security systems
- Debugging and testing physical hardware setups

---

## Future Improvements
- Add database or persistent storage for authorized users
- Integrate mobile or web interface
- Improve security with encryption
- Add logging system for access history
