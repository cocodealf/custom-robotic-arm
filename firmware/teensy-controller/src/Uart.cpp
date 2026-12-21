#include <Arduino.h>
#include "Uart.h"
#include "Motor.h"

#define hello 0b01000000
#define ack 0b11000000
#define initialize 0b10000000
#define INITIALIZE_UART 0b10000000
#define REQUEST_ENCODERS 0b00000001
#define READ_SET_PERIOD 0b00000010
#define REQUEST_DEBUG 0b00000100
#define ERROR_I2C 0b00000001
#define ERROR_MAGNET_MISSING 0b00000010
#define ERROR_MAGNET_WEAK 0b00000100
#define ERROR_MAGNET_STRONG 0b00001000

bool initializeUART(uint32_t timeout) {
    uint32_t inicialiyationStart = millis();
    uint32_t lastHello = 0;

    Serial.println("Initializing UART...");
    Serial1.write(initialize);

    while (millis() - inicialiyationStart <= timeout) {

        // send hello every 250ms
        if (millis() - lastHello >= 250) {
            Serial1.write(hello);
            lastHello = millis();
        }

        // check reply drom esp
        if (Serial1.available()) {
            uint8_t incomming = Serial1.read();

            if(incomming == initialize){
                incomming = Serial1.read();
            }

            if (incomming == ack) {
                Serial.println("UART connection established!");
                return true;
            }
        }
    }

    Serial.println("UART timed out");
    return false;
}

// send command to esp
bool requestUART(uint8_t requestCode, uint8_t requestBits, uint8_t value[MOTOR_COUNT]) {
    switch(requestCode){
        case INITIALIZE_UART:
            return initializeUART(1000);
        case REQUEST_ENCODERS:
            Serial1.write(requestCode);
            Serial1.write(requestBits);
            return true;
        case READ_SET_PERIOD:
            Serial1.write(requestCode);
            Serial1.write(requestBits);

            for(int i = 0; i < MOTOR_COUNT; i++){
                if(requestBits & (1 << i)){
                    Serial1.write(value[i]);
                }
            }
            return true;
        case REQUEST_DEBUG:
            Serial1.write(requestCode);
            return true;
        default:
            return false;
    }
}

// check what esp send
void incncomingUART(float dt) {
    if (!Serial1.available()) {
        return;
    }

    uint8_t requestCode = Serial1.read();
    uint8_t succesBits = 0b00000000;
    uint8_t status = 0b00000000;
    uint32_t start = 0;

    switch (requestCode)
    {
    case INITIALIZE_UART:
        initializeUART(1000);
        break;
    case REQUEST_ENCODERS:
        start = micros();

        while(!Serial1.available() && (micros() - start) < 11){

        }

        if(Serial1.available() < 1) return;

        succesBits = Serial1.read();

        for(int i = 0; i < MOTOR_COUNT; i++){
            if(succesBits & (1 << i)){
                start = micros();

                while(Serial1.available() < 2 && (micros() - start) < 22){

                }

                if(Serial1.available() < 2) return;
                uint16_t highByte = Serial1.read();
                uint16_t lowByte = Serial1.read();
                uint16_t rawAngle = (highByte << 8) | lowByte;
                float angle = rawAngle * 360 / 4095;

                float delta = angle - motors[i].encoderAngle;
                // Unwrap 360° -> 0°
                if (delta > 180.0f) delta -= 360.0f;
                // Unwrap 0° -> 360°
                if (delta < -180.0f) delta += 360.0f;
                motors[i].position += delta;
                motors[i].velocity = delta / dt;
                motors[i].encoderAngle = angle;
            }
        }
        break;
    case REQUEST_DEBUG:
        for(int i = 0; i < MOTOR_COUNT; i++){
            start = micros();

            while(!Serial1.available() && (micros() - start) < 11){

            }

            if(Serial1.available() < 1) return;

            status = Serial1.read();

            Serial.print("enkoder");
            Serial.println(i);

            if(status & ERROR_I2C) Serial.println("i2c error");
            if(status & ERROR_MAGNET_MISSING) Serial.println("magnet not detected");
            if(status & ERROR_MAGNET_WEAK) Serial.println("magnet too far");
            if(status & ERROR_MAGNET_STRONG) Serial.println("magnet too close");
        }
    default:
        break;
    }

    /*uint8_t successBits = Serial1.read();
    Serial.print("Success bits: ");
    Serial.println(successBits, BIN);

    for(int i = 0; i < MOTOR_COUNT; i++) {
        if (successBits & (1 << i)) {
            float angle;
            // Počkáme na všechny 4 bajty float
            if (Serial1.readBytes((uint8_t*)&angle, sizeof(float)) != sizeof(float)) {
                return false;
            }
            float delta = angle - motors[i].encoderAngle;
            // Unwrap 360° -> 0°
            if (delta > 180.0f) delta -= 360.0f;
            // Unwrap 0° -> 360°
            if (delta < -180.0f) delta += 360.0f;
            motors[i].position += delta;
            motors[i].velocity = delta / dt;
            motors[i].encoderAngle = angle;
        }
    }
    return true;*/
}

//is not used
void UARTDebugSent(){
    if (Serial1.available()) {
        String data = Serial1.readStringUntil('\n');
        data.trim();
        Serial.println(data);
    }
}