# Dual-Axis Solar Tracking System ☀️🔋

An Arduino Uno–based dual-axis solar tracking system that maximizes solar panel efficiency by automatically adjusting orientation along both axes.  
The system uses LDR sensors for sun tracking, a 4-channel relay module to drive actuators, and a multiplexer to extend analog input capability for voltage/current sensing.  
All measurements are logged to an SD card with timestamps provided by a DS1307 RTC, and system status is displayed in real time on a 20×4 I²C LCD.

## 🔹 Key Features
- ☀️ Dual-axis tracking: Uses four LDR sensors (N, S, E, W) to orient the solar panel toward the brightest direction.  
- 🔁 Relay-based actuation: 4-channel relay module controls panel movement along two axes.  
- 🧭 Multiplexer (CD4051/74HC4051): Expands Arduino analog input to read extra sensors (LDR4, voltage, current).  
- 🕒 RTC timekeeping: DS1307 provides accurate time/date for data logs.  
- 💾 SD card logging: Saves sensor values, voltage, current, and power to `datalog.txt`.  
- 📟 LCD monitoring: 20×4 I²C LCD shows time, LDR values, voltage, current, and power in real time.  
- ⚡ Panel performance measurement: Calculates instantaneous panel power (W).  

## 🔹 Components Used
- Arduino Uno R3 (ATmega328P)  
- 4 × LDR sensors (North, South, East, West)  
- 4-channel relay module (active HIGH logic)  
- CD4051 / 74HC4051 multiplexer(3 select lines, 8:1)  
- ACS712 current sensor (5A/20A variant – depending on your setup)  
- Voltage divider circuit (scaled for solar panel voltage)  
- DS1307 RTC module with coin cell backup  
- SD card module (SPI)
- I²C LCD (20×4, address 0x27) 
- Linear actuators / DC motors(for tilt and rotation, controlled by relays)  
- Power supply (12V battery, regulator, safety fuse, etc.)  

## 🔹 Pin Mapping (from `RP.ino`)
 Component                Arduino Pin(s) 

LDR1 (North)             A0             
LDR2 (South)             A1             
LDR3 (East)              A2             
LDR4 (via multiplexer)   A3 (MUX OUT)   
Multiplexer S0, S1, S2   D8, D9, D10    
Relay 1–4                D2, D3, D4, D5 
SD card CS               D7             
SD card MOSI/MISO/SCK    D11, D12, D13  
RTC DS1307 (SDA, SCL)    A4, A5 (I²C)   
LCD (I²C, addr 0x27)     A4, A5 (shared I²C bus) 
Voltage sensor (via MUX) A3             
Current sensor (via MUX) A3             


## 🔹 How It Works
1. Sensor Reading 
   - LDR1–3 read directly via A0–A2.  
   - LDR4, voltage, and current are read via the multiplexer on A3.  
   - Multiplexer channels are selected using pins D8–D10.

2. Relay Control  
   - The system compares the four LDR values every 3 seconds (`relayInterval`).  
   - The relay corresponding to the brightest LDR (> threshold = 650) is activated.  
   - This drives actuators/motors to move the panel toward that direction.  
   - If no LDR is above threshold → all relays are OFF.

3. Data Logging 
   - Voltage is scaled from ADC with `(sensorValue * 25.0 / 1023.0)` → assumes a divider for 0–25V.  
   - Current is computed from ACS712 sensor reading.  
   - Power = Voltage × Current.  
   - Values logged every cycle to `datalog.txt` with timestamp.

4. Display  
   - LCD is refreshed every 5 seconds (`displayUpdateInterval`).  
   - Shows: Time, LDR values, voltage, current, power.

## 🔹 Calibration & Configuration
- Threshold (LDR sensitivity):  
  `const int threshold = 650;`  
  Adjust depending on resistor divider values and light conditions.

- Relay interval:  
  `const unsigned long relayInterval = 3000;`  
  Set higher to reduce mechanical wear and oscillation.

- Voltage scaling:  
  In `readVoltage()`, adjust `25.0` to match your voltage divider range.

- Current sensor sensitivity:  
  In `readCurrent()`, set sensitivity to `0.185` (5A ACS712) or `0.100` (20A ACS712).

## 🔹 Data Logging & RTC
- SD card module uses SPI → CS pin D7. Format card FAT32.  
- File: `datalog.txt` → appends new entries.  
- RTC: DS1307 on I²C bus.  
- To manually set RTC, uncomment `setRTCDateTime(year, month, day, hour, minute, second)` in `setup()`.  

## 🔹 Limitations
- Reactive only: No astronomical algorithm — movement depends solely on LDR readings.  
- Relay-based motion: Movement is coarse and lacks fine control (no PWM).  
- Open-loop control: No feedback from actuators → system cannot verify actual panel position.  
- Oscillation risk: In cloudy conditions, panel may “hunt” back and forth if thresholds aren’t tuned.  
- Blocking setup(): If RTC or SD initialization fails, code halts (`while(1)`).  
- Multiplexer drawbacks: Possible signal cross-talk, small delay required after switching channels.  
- Voltage/Current accuracy: Depends heavily on calibration; not precise for research-grade logging.  

## 🔹 Future Improvements
- 🔋 Replace relays with motor driver (H-bridge + PWM) for smoother panel tracking.  
- 🧭 Add limit switches or encoders for safe movement and absolute position control.  
- ☁️ Combine LDR sensing with astronomical time-based tracking for more reliable results in low-light.  
- 🌐 Add IoT support (MQTT, Blynk, Firebase, ThingSpeak) for cloud-based monitoring.  
- ⚡ Improve power monitoring with high-precision ADC (ADS1115) and calibrated shunt resistor.  
- 🛡 Add failsafe mode if RTC/SD fails (instead of halting).  
- 🔄 Implement hysteresis control to prevent constant relay toggling under fluctuating light.  
- ☀️ Integrate solar charging management system for closed-loop renewable system.

## 🔹 Safety & Practical Notes
- Use optocoupler-isolated relays to protect Arduino from motor noise.  
- Motors/actuators should have limit switches to avoid mechanical damage.  
- Power system should include fuse and surge protection.  
- Always common ground between Arduino, relay module, and power electronics.  
- Calibrate voltage divider and ACS712 sensor** before deploying on high-power panels.  

## 🔹 Author
👤 Adedayo Oluwasegun Dada 
Undergraduate Research Project – Renewable Energy / Embedded Systems  

