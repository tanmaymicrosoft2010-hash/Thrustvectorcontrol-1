# Thrust vector control (TVC) Gimbal 
This is a dual - axis Thrust control gimbal that helps the rocket fly stay in an upward direction. the stabalisation was done by the MPU6050 which is a 6 axis gyroscope. it sends the commands to mg90s servo motors to tilt the mount in the opposite direction to balance it.
### CAD Assembly
![TVC CAD Assembly](./photos/Cad.png) 

## Why i made it 
I had always interest in the rockets and so the main thing that attracted me actually a F22 Raptor jet that how it uses thrust vector control to fly very low and fly very efficiently and i found it cool then i thought to make this. 

## Demo- 
I haven't built the physical prototype yet because I currently don't have all the required components or access to a 3D printer for the gimbal body. For now, the full CAD assembly (`.stl` and `.step`), schematics, BOM, and firmware are complete and ready in this repo. I plan to build and test the IRL version once I get the parts and prints.

## features 
- Dual axis stablisation 
- Exploded design (easy to understand)
- Easy to make 

## Tech Stack & Hardware - Recommended 
### schematic / Target Design 
- **Microcontroller** ESP32 DevKit V1 or Arduino uno 
- **Sensors & Actuator:** MPU6050 (6-axis IMU), 2x MG90S servo 
- **Power:** 2S 7.4v Lipo Battery, LM2596 Buck converter 

## Physical Prototype (IRL Build)
*IMP NOTE - Because i had limited resources such as components available during the time, i built the physical prototype using an Arduino uno and a normal laptop battery*. 
 - **Microcontroller:** Arduino Uno 
 - **Sensors & Actuators** MPU6050 (6-axis IMU), 2x MG90S Servos 
 - **Power:** Laptop Battery 

## Software & Tools:
 Arduino ide, EasyEDA PRO, ONshape, `ESP32Servo`, `Adafruit_MPU6050`

## parts list & How to build / Run it 
Full parts list with quantities and links is in [`BOM.csv`](./BOM.csv). 

### Wiring / pinout 
| Component | Pin  | ESP 32 PIN | 
|:---|:---|:---|
|MPU6050 | SDA / SCL | `GPIO 21` / `GPIO 22` |
| Servo X (Pitch) | Signal | `[GPIO 07]` |
| Servo Y (Roll) | Signal | `[GPIO 08]` |
|Power (LM2596) | 5V Out / GND |`VIN` / `GND` (shared with servos) |

### Flashing the Firmware
1. Clone this repository: 
```sh
git clone https://github.com/tanmaymicrosoft2010-hash/Thrustvectorcontrol-1.git
cd Thrustvectorcontrol-1
```
2. Open `firmware/[your-file-name.ino]` in Arduino IDE. 
3. Install the required libraries (`ESP32Servo` and `Adafruit MPU6050`) from the Library Manager.
4. Select `ESP32 Dev Module`or the microcontroller you used , pick your COM port, and click **Upload**. 

## How it works 
The MPU6050 continuously sends pitch and roll data to the ESP32 over I2C. The ESP32 compares the current angle to `0°` (upright) and runs a PID calculation to figure out how much correction is needed. 

## What I learned 
every thing that i made this time i learned like the algorithm that dual axis gimbal - thrust vector controlled uses, the correlation of the x and y axis and etc. 

## credits 
- `ESP32Servo` and `Adafruit MPU6050` Library maintainers.
- [Gemini](https://gemini.google.com) - research
