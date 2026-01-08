# Watering Reminder

A little device to keep track of the last time plants were watered.

Components:
- Arduino Uno
- [16x2 I2C LCD from Freenove](https://docs.freenove.com/projects/fnk0093/en/latest/fnk0093/codes/C/20_I2C_LCD1602.html), connected to:
    - GND -> Arduino GND
    - VCC -> Arduino VCC  
    - SDA -> Arduino A4 pin
    - SCL -> Arduino A5 pin
- 2x Momentary push buttons for reset & backlight on/off
    - Reset button connected to ground and pin D2
    - Backlight button connected to ground and pin D3 
- Battery box for 3x AAA batteries (wired to GND and VCC)
    - Connected to ground and VCC pins
