# 🤖 Autonomous Obstacle Avoidance Car (Arduino & Ultrasonic Sensor)

An autonomous mobile robot designed to navigate an environment by detecting and avoiding obstacles using an HC-SR04 ultrasonic distance sensor.

## ✨ Features

* **Autonomous Navigation:** The car moves forward continuously until an obstacle is detected.
* **Obstacle Avoidance Logic:** Implements a stop-and-turn strategy to reroute when an object is too close.
* **Directional Check:** Performs a spot turn to check the potential new path before committing to a full turn.

---

## 🛠️ Hardware Components

| Component | Description |
| :--- | :--- |
| **Microcontroller** | Arduino Uno (or compatible) |
| **Motor Driver** | L293D Motor Driver Shield |
| **Sensor** | HC-SR04 Ultrasonic Sensor |
| **Actuators** | 4 x DC Gear Motors |
| **Chassis** | 4WD Car Chassis Kit |

---

## 🔌 Circuit and Wiring

The HC-SR04 sensor is the car's "eyes." It is wired directly to the Arduino's digital pins. The motors are connected to the screw terminals on the Motor Shield.

### Pin Configuration:

* **Trig Pin:** Digital Pin **10**
* **Echo Pin:** Digital Pin **9**
* **Motors:** Connected to M1, M2, M3, and M4 ports on the Motor Shield.

circuit Diagram

 ![Circuit Diagram of Obstacle Detection Car](./IMAGES/circuitdiagram.jpeg)


---

## 💾 Software and Dependencies

### 1. Arduino IDE
The project is built and uploaded using the Arduino Integrated Development Environment (IDE).

### 2. Library
This project requires the **AFMotor_R4** library to control the L293D Motor Shield. You can install it via the Arduino Library Manager.

* **Code:** The full source code is located in the **[CODE](./CODE/obstacle_avoidance_car.ino)** folder.

---

## 🧠 Avoidance Logic (The `loop()` Function)

The car's decision-making process follows these steps:

1.  **Check Front:** The car continuously measures the distance (`frontDist`).
2.  **Obstacle Detected:** If `frontDist < 20 cm`:
    * Stop the car for 2 seconds.
    * Execute a brief **Left Turn** and stop again.
    * Measure the distance to the **Left Path** (`leftDist`).
3.  **Path Decision:**
    * If **Left Path is blocked** (`leftDist < 20 cm`), execute a longer **Right Turn** (2 seconds) to pivot away from the obstacle.
    * If **Left Path is clear** or if the initial short turn was enough, the car resumes moving **Forward**.

---

