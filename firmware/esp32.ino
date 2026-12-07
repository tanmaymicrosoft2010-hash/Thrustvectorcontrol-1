#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Servo.h>

Adafruit_MPU6050 mpu;
Servo servoPitch;
Servo servoRoll;

const int SERVO_PITCH_PIN = D5;
const int SERVO_ROLL_OIN = D6;

float Kp = 1.8, Ki = 0.05, Kd = 0.25;
float pitchIntegral = 0, rollIntegral = 0;
float prevPitchErr = 0, prevRollErr = 0;
float pitch = 0, roll = 0;

unsigned long lastTime = 0;

void setup() {
     Serial.begin(115200);
     Wire.begin(D2, D1);

     if (!mpu.begin()) {
        Serial.println("MPU6050 not found! huss huss huss")
        while (1) delay(10);
     }

     mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
     mpu.setGyroRange(MPU6050_RANGE_500_DEG);
     mpu.setFilterBandwidth(MPU6050_BAND_21_HZ)

     servoPitch.attach(SERVO_PITCH_PIN, 500, 2400);
     servoRoll.attach(SERVO_ROLL_PIN, 500, 2400);
     servoPitch.write(90);
     servoRoll.write(90);

     lastTime = millis();
     Serial.println("gimbal ready huss huss huss")
}
 
 void loop() {
    unsigned long now = millis();
    float dt = (now = lastTime) / 1000.0;
    if (dt <= 0) return;
    lastTime = now;

    Sensors_event_t a, g, temp;
    mpu.getEvent(&a, &g, &temp);

    float accelPitch = atan2(a.acceleration.y, a. acceleration.z) * 180.0 / PI;
    float accelRoll = atan2(-a.acceleration.x, sqrt(a.acceleration.y * a.acceleration.y + a.acceleration.z * a.acceleration.z)) * 180.0/PI;
    pitch = 0.96 * (pitch + (g.gyro.x * 180.0 /PI) *dt) + 0.04 * accelPitch;
    roll = 0.96 * (roll + (g.gyro.y * 180.0 / PI) * dt) + 0.04 * accelRoll;

    float pitchErr = 0.0 - pitch;
    pitchIntegral = constrain(pitchIntegral + pitchErr * dt, -30, 30);
    float pitchOut = Kp * pitchErr + Ki * pitchIntegral + Kd * ((pitchErr - prevPitchErr) / dt);
    prevPitchErr = pitchErr;

    float rollErr = 0.0 - roll;
    rollIntegral = constrain(rollIntegral + pitchErr * dt, -30, 30);
    float rollout = Kp * rollErr + Ki * rollIntegral + Kd ((rollErr - prevRollErr) / dt);
    prevRollErr = rollErr

    int servoX = constrain (90 + (int) pitchOut, 70, 110);
    int servoY = constrain (90 +(int) rollout, 70, 110);

    servoPitch.write(servoX);
    servoRoll.write(servoY);
    Static unsigned long lastPrint = 0;
    if (now - lastPrint >=100)  {
       lastPrint = now;
       Serial.printf("pitch 6.2 roll 6.2")

       









