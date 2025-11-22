# water-level-jsn-sr04m-arduino
Arduino water level meter using JSN-SR04M-2 (UART) and LCD1602 I2C for 1000 ml cylinder tank


# Water Level Meter – JSN-SR04M-2 + Arduino UNO + LCD1602 I2C

โครงงานนี้เป็นเครื่องวัดและแสดงผลระดับน้ำในแนวดิ่งแบบเรียลไทม์
ใช้เซนเซอร์ Ultrasonic JSN-SR04M-2 (โหมด UART) วัดระยะผิวน้ำ และคำนวณปริมาตรน้ำในภาชนะทรงกระบอกขนาด 1000 ml สูง 18.5 cm
ผลลัพธ์แสดงบนจอ LCD1602 I2C

## Hardware

- Arduino UNO R3
- JSN-SR04M-2 Ultrasonic Sensor (UART mode, TX/RX)
- LCD1602 with I2C backpack (0x27)
- ภาชนะทรงกระบอก 1000 ml สูง 18.5 cm

## Wiring

JSN-SR04M-2 → Arduino

- 5V  → 5V
- GND → GND
- TX  → D2
- RX, RST, SWIM → not connected

LCD1602 I2C → Arduino

- VCC → 5V
- GND → GND
- SDA → A4
- SCL → A5
