# Smart-temperature-controller
An embedded environmental monitoring and automated cooling controller built with Arduino (`C++`), a **DHT11** temperature sensor, a **16x2 I2C LCD**, a cooling fan actuator, an overheat warning LED, and **Serial UART** manual override support.


 ##Overview

This project monitors ambient temperature in real time and automatically manages cooling based on programmable thermal thresholds, while allowing manual control via a serial connection.

##Key Features

Real-Time Temperature Sensing: Reads ambient temperature in degrees Celsius (°C ) using a DHT11 sensor.

Local LCD Readout: Displays live temperature readings on a `16x2` I2C character LCD (`0x27`).

Automated Cooling & Overheat Alert:
  Below 
28.2 °C: Cooling fan and warning LED remain OFF.
28.2 °C to 38.6 °C (Hysteresis Band): Retains the current fan state to prevent rapid switching near threshold boundaries.
38.7 °C and above: Automatically activates the cooling fan ( HIGH ) and flashes the red overheat alert LED.

Serial UART Override & Telemetry: Streams temperature logs at `9600 baud` and accepts `ON` / `OFF` newline-terminated commands via the Serial Monitor to manually toggle the fan.








BIMENYIMANA Rebero Tite  

Electronics & Telecommunications Engineering Student — Rwanda Polytechnic  

GitHub: [@reberotite](https://github.com/reberotite)
  
Contact: reberotite@gmail.com


