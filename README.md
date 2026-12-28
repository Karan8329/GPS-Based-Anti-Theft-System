# GPS-Based-Anti-Theft-System
A low-cost GPS and GSM-based anti-theft security system for agricultural pumps using vibration detection, real-time location tracking and SMS alerts.

# GPS-Based Anti-Theft Security System for Agricultural Pumps

## Project Overview

The GPS-Based Anti-Theft Security System is a low-cost security solution designed to protect agricultural water pumps from theft and unauthorized movement.

The system uses GPS tracking, GSM communication, vibration detection and current monitoring to detect suspicious activities and inform the pump owner through SMS alerts with location details.

## Problem Statement

Agricultural pumps are often installed in remote fields where continuous monitoring is difficult. Theft and unauthorized movement of pumps can cause financial losses to farmers.

This project aims to develop an affordable security system that detects suspicious activity, tracks the pump location and sends alerts to the owner.

## Objectives

- To prevent theft of agricultural pumps.
- To detect unusual vibrations and physical disturbances.
- To monitor the operating status of the pump.
- To track the pump location using GPS.
- To send SMS alerts to the owner using GSM communication.
- To provide backup power during interruption of the main supply.

## Hardware Components

The project uses the following hardware components:

1. Arduino UNO (ATmega328P)
2. GPS Module (NEO-6M)
3. GSM Module (SIM7600 4G LTE)
4. Vibration Sensor (SW-420)
5. Current Sensor (ACS712)
6. Buzzer
7. Battery (12V, 7Ah)
8. Voltage Regulator (7805)

Detailed component specifications and functions are available in the Components folder.

## Working Principle

1. The SW-420 vibration sensor detects unusual movement or physical disturbance.
2. The ACS712 current sensor monitors the current drawn by the pump.
3. The Arduino UNO processes the sensor signals and identifies suspicious activity.
4. The GPS module provides the geographical location of the pump.
5. The SIM7600 GSM module sends an SMS alert with location information to the owner.
6. The buzzer produces an audible warning when suspicious activity is detected.
7. A rechargeable battery provides backup power to the security system.

## Main Features

- GPS-based location tracking.
- GSM-based SMS alerts.
- Vibration detection.
- Pump current monitoring.
- Audible theft alert.
- Backup power supply.
- Low-cost security solution.

## Applications

- Agricultural water pump protection.
- Remote farm security.
- Monitoring of electrical pump installations.
- Security of equipment in isolated locations.

## Repository Structure

- **Documentation:** Project synopsis and related documents.
- **Presentation:** Project PowerPoint presentation.
- **Components:** Hardware component details and specifications.
- **Circuit_Diagrams:** Circuit diagrams and connection details.
- **Images:** Project photographs and images.
- **Project_Report:** Detailed project report.
- **Source_Code:** Microcontroller program and software code.

## Future Scope

- Mobile application integration.
- Real-time location monitoring.
- Additional security sensors.
- Improved power management.
- Remote monitoring and control.

## Conclusion

The GPS-Based Anti-Theft Security System provides an affordable approach to protecting agricultural pumps. By combining vibration detection, current monitoring, GPS tracking and GSM communication, the system helps detect suspicious activities and notify the owner through SMS alerts.

The project aims to improve the security and monitoring of agricultural pump installations, especially in remote areas.

---

**Project Domain:** Electrical Engineering / Embedded Systems

**Technologies Used:** Arduino, GPS, GSM and Sensor-Based Monitoring

