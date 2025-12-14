Smart Water Controller using ESP32 & Blynk IoT

Project Overview

The Smart Water Controller is an IoT-based automatic water pump control system designed to prevent water wastage and reduce manual intervention.
Using an ESP32, water level sensor, relay module, and Blynk 2.0, the system automatically controls a water pump based on tank water level and also allows manual control via a mobile app.


Objectives

Automatically turn ON/OFF the water pump based on water availability
Prevent overflow and dry running of the motor
Enable remote monitoring and manual control through Blynk
Ensure stable operation using debouncing and timed top-up logic


Working Principle

The water level sensor detects the presence or absence of water in the tank.
When no water is detected, the pump turns ON automatically.
When water is detected again, the pump runs for an additional 5 seconds (top-up) before turning OFF.
The system avoids false triggering using stable signal detection.
Users can manually control the pump using the Blynk mobile app.


Components Used

ESP32 Development Board
Water Level Sensor
Relay Module
Water Pump (AC / DC)
Power Supply
WiFi Connection
Blynk IoT Platform


Pin Configuration

Component	                 ESP32 Pin
Water Level Sensor         GPIO 14
Relay Control	             GPIO 26
Blynk Water Level Display	 V0
Manual Pump Control	       V1
Status Display	           V2


Blynk Features

Real-time water level indication
Manual ON/OFF pump control
System status messages
Cloud-based monitoring using Blynk 2.0

