# Human Following Suitcase (IoT Project)

An autonomous IoT-based suitcase designed to follow its user hands-free and detect theft attempts. Developed as a 3rd Semester project for the IoT Programming course at NIT Kurukshetra.

##  Abstract
This project implements a smart suitcase that utilizes Arduino technology to provide support for movement and theft protection. It uses IR sensors for directional tracking and ultrasonic sensors for distance maintenance (5cm - 30cm). A unique feature is the bottom-mounted infrared sensor that detects if the luggage is lifted, automatically locking the motors and triggering a buzzer alarm.

##  Key Features
* **Automatic Following:** Tracks the user and maintains a safe distance.
* **Obstacle Avoidance:** Stops automatically if the user is too far or too close.
* **Anti-Theft System:** Detects if the suitcase is lifted off the ground and triggers an alarm.
* **Directional Control:** Uses dual IR sensors to turn left or right based on user movement.

##  Hardware Components
| Component | Specification | Purpose |
| :--- | :--- | :--- |
| **Microcontroller** | Arduino Uno (ATmega328P) | Main CPU |
| **Distance Sensor** | Ultrasonic (HC-SR04) | Range: 5-30 cm |
| **Tracking Sensors** | 2x IR Sensors | Left/Right navigation |
| **Theft Sensor** | 1x IR Sensor | Bottom-mounted surface detection |
| **Motor Driver** | L298N | Controls DC motor speed/direction |
| **Motors** | DC Gear Motors | Movement |
| **Alarm** | 5V Piezo Buzzer | Theft alert |

##  Circuit & Schematics
*Please refer to the `/schematics` folder for the detailed pinout and Proteus simulation diagram.*

**Pin Configuration:**
* **Motors:** Pins 8, 9, 10, 11 (IN1-IN4)
* **PWM Speed:** Pins 3, 5 (ENA, ENB)
* **IR Sensors:** Pins 7 (Left), 6 (Right), 2 (Theft Interrupt)
* **Ultrasonic:** A3 (Trig), A4 (Echo)

##  Future Improvements
* Integration of GPS and Camera modules for complex path planning.
* PWM-based smooth speed control.
* Wireless monitoring via Bluetooth/Wi-Fi.
* Battery management system for longer operating time.

## Team Members
* **Sahil Rizvi** (Group Leader)
* Akshit Goyal
* Nitin Punetha
* Kaushal Raj
* Om Prakash