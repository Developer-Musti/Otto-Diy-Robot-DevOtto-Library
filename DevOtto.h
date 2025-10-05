#ifndef DEVOTTO_H
#define DEVOTTO_H

#include <Arduino.h>
#include <Servo.h>
#include <EEPROM.h>

class DevOtto {
public:

    DevOtto();

    
    void init(int YL, int YR, int RL, int RR, bool load_calibration = false, int Buzzer = 13);
    void init(int YL, int YR, int RL, int RR, int Buzzer);
    void setTrims(int YL, int YR, int RL, int RR);
    void saveTrims();
    void loadTrims();

    void walk(int steps = 1, int T = 1000, int dir = FORWARD);
    void turn(int steps = 1, int T = 1000, int dir = LEFT);
    void bend(int steps = 1, int T = 1400, int dir = LEFT);
    void shakeLeg(int steps = 1, int T = 2000, int dir = LEFT);
    void updown(float steps = 1, int T = 1000, int h = 20);
    void swing(float steps = 1, int T = 1000, int h = 20);
    void tiptoeSwing(float steps = 1, int T = 900, int h = 20);
    void jitter(float steps = 1, int T = 500, int h = 20);
    void ascendingTurn(float steps = 1, int T = 900, int h = 20);

    void moonwalker(int steps = 1, int T = 900, int h = 20, int dir = LEFT);
    void crusaito(int steps = 1, int T = 900, int h = 20, int dir = LEFT);
    void flapping(int steps = 1, int T = 1000, int h = 20, int dir = FORWARD);

    void jump(int steps = 1, int T = 2000);
    void home();
    void zero();

    void beep();
    void beep(int frequency, int duration);
    void sing(int songName);
    void _tone(float noteFrequency, long noteDuration, int silentDuration = 0);

    void setSpeed(int speed); 
    void setSensitivity(int sensitivity); 
    void ledBlink(int pin, int duration, int times = 1);
    void obstacleAvoidance(int trigPin, int echoPin);
    void lineFollower(int leftSensor, int rightSensor);
    float getDistance(int trigPin, int echoPin);
    int readLineSensors(int leftSensor, int rightSensor);

    bool isMoving();
    int getBatteryLevel();
    void sleep();
    void wakeUp();

    static const int FORWARD = 1;
    static const int BACKWARD = -1;
    static const int LEFT = 1;
    static const int RIGHT = -1;

private:
    Servo servo[4];
    int servo_pins[4];
    int servo_trim[4];
    int servo_position[4];
    int pinBuzzer;

    int moveSpeed;
    int moveSensitivity;
    bool isSleeping;
    unsigned long lastActionTime;

    void execute(int A[4], int O[4], int T, double phase_diff[4], float steps);
    void oscillate(int A[4], int O[4], int T, double phase_diff[4]);
    void moveServos(int time, int target[4]);

    int mapSpeed(int speed);
    void playNote(int note, int duration);
};

DevOtto::DevOtto() {
    moveSpeed = 5;
    moveSensitivity = 5;
    isSleeping = false;
    lastActionTime = 0;

    for(int i=0; i<4; i++) {
        servo_trim[i] = 0;
        servo_position[i] = 90;
    }
}

void DevOtto::init(int YL, int YR, int RL, int RR, bool load_calibration, int Buzzer) {
    servo_pins[0] = YL;
    servo_pins[1] = YR;
    servo_pins[2] = RL;
    servo_pins[3] = RR;
    pinBuzzer = Buzzer;

    for(int i=0; i<4; i++) {
        servo[i].attach(servo_pins[i]);
    }

    if(load_calibration) {
        loadTrims();
    }

    pinMode(Buzzer, OUTPUT);
    home();
}

void DevOtto::init(int YL, int YR, int RL, int RR, int Buzzer) {
    init(YL, YR, RL, RR, false, Buzzer);
}

void DevOtto::setTrims(int YL, int YR, int RL, int RR) {
    servo_trim[0] = YL;
    servo_trim[1] = YR;
    servo_trim[2] = RL;
    servo_trim[3] = RR;
}

void DevOtto::saveTrims() {
    for(int i=0; i<4; i++) {
        EEPROM.write(i, servo_trim[i]);
    }
}

void DevOtto::loadTrims() {
    for(int i=0; i<4; i++) {
        servo_trim[i] = EEPROM.read(i);
    }
}

void DevOtto::walk(int steps, int T, int dir) {
    int A[4] = {30, 30, 20, 20};
    int O[4] = {0, 0, 4, -4};
    double phase_diff[4] = {0, 0, DEG2RAD(dir * 90), DEG2RAD(dir * 90)};

    for(int i=0; i<steps; i++) {
        oscillate(A, O, T, phase_diff);
    }
}

void DevOtto::turn(int steps, int T, int dir) {
    int A[4] = {30, 30, 20, 20};
    int O[4] = {0, 0, 4, -4};
    double phase_diff[4] = {0, 0, DEG2RAD(-90 * dir), DEG2RAD(-90 * dir)};

    for(int i=0; i<steps; i++) {
        oscillate(A, O, T, phase_diff);
    }
}

void DevOtto::home() {
    int home_pos[4] = {90, 90, 90, 90};
    moveServos(500, home_pos);
}

void DevOtto::beep() {
    _tone(1000, 100);
}

void DevOtto::beep(int frequency, int duration) {
    _tone(frequency, duration);
}

void DevOtto::setSpeed(int speed) {
    moveSpeed = constrain(speed, 1, 10);
}

void DevOtto::setSensitivity(int sensitivity) {
    moveSensitivity = constrain(sensitivity, 1, 10);
}

void DevOtto::ledBlink(int pin, int duration, int times) {
    pinMode(pin, OUTPUT);
    for(int i=0; i<times; i++) {
        digitalWrite(pin, HIGH);
        delay(duration);
        digitalWrite(pin, LOW);
        if(i < times-1) delay(duration);
    }
}

float DevOtto::getDistance(int trigPin, int echoPin) {
    pinMode(trigPin, OUTPUT);
    pinMode(echoPin, INPUT);

    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    long duration = pulseIn(echoPin, HIGH);
    return duration * 0.034 / 2;
}

void DevOtto::obstacleAvoidance(int trigPin, int echoPin) {
    float distance = getDistance(trigPin, echoPin);

    if(distance < 15) {
        turn(1, 500, RIGHT);
    } else {
        walk(1, 600, FORWARD);
    }
}

void DevOtto::_tone(float noteFrequency, long noteDuration, int silentDuration) {
    if(silentDuration==0) silentDuration=1;

    for (long i=0; i<noteDuration*1000L; i+=noteFrequency*2) {
        digitalWrite(pinBuzzer, HIGH);
        delayMicroseconds(noteFrequency);
        digitalWrite(pinBuzzer, LOW);
        delayMicroseconds(noteFrequency);
    }

    delay(noteDuration / 10);
}

void DevOtto::moveServos(int time, int target[4]) {
    if(time > 10) {
        for(int i=0; i<4; i++) {
            servo[i].write(target[i] + servo_trim[i]);
        }
        delay(time);
    }
}

void DevOtto::oscillate(int A[4], int O[4], int T, double phase_diff[4]) {
    for(int i=0; i<4; i++) {
        servo[i].write(90 + O[i] + A[i] * sin(phase_diff[i]));
    }
    delay(T/4);
    for(int i=0; i<4; i++) {
        servo[i].write(90 + O[i]);
    }
    delay(T/4);
}

#endif