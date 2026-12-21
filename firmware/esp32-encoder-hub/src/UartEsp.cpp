#include <Arduino.h>

#include "UartEsp.h"
#include "Encoders.h"

#define hello 0b01000000
#define ack 0b11000000
#define initialize 0b10000000
#define INITIALIZE_UART 0b10000000
#define REQUEST_ENCODERS 0b00000001
#define READ_SET_PERIOD 0b00000010
#define REQUEST_DEBUG 0b00000100

void initializeUARTEsp() {
    Serial1.write(initialize);
    
    while (true) {

        if (Serial1.available()) {
            uint8_t incomming = Serial1.read();

            if(incomming == initialize){
                incomming = Serial1.read();
            }

            if (incomming == hello) {
                Serial1.write(ack);
                break;
            }
        }
    }
}

// check what command teensy send
void UARTRequested(bool* debug){
    if (!Serial1.available()) {
        return;
    }

    uint8_t requestCode = Serial1.read();
    uint8_t requestBits = 0b00000000;
    uint32_t start = 0;
    uint8_t successBits = 0b00000000;

    switch(requestCode){
        case INITIALIZE_UART:
            initializeUARTEsp();
            break;
        case REQUEST_ENCODERS:
            start = micros();
            while(!Serial1.available() && (micros() - start) < 11){

            }

            if(Serial1.available() < 1) return;

            requestBits = Serial1.read();

            for (int i = 0; i < ENCODER_COUNT; i++) {
                if (requestBits & (1 << i)) {
                    if (encoders[i].error == 0) {
                        successBits |= (1 << i);
                    }
                }
            }

            Serial1.write(requestCode);
            Serial1.write(successBits);
                
            for(int i = 0; i < ENCODER_COUNT; i++) {
                if (successBits & (1 << i)) {
                    uint16_t angle = encoders[i].rawAngle;

                    Serial1.write((uint8_t)(angle >> 8));
                    Serial1.write((uint8_t)(angle & 0xFF));
                }
            }

            break;
        case READ_SET_PERIOD:
            start = micros();

            while(!Serial1.available() && (micros() - start) < 11){

            }

            if(Serial1.available() < 1) return;

            requestBits = Serial1.read();

            for(int i = 0; i < ENCODER_COUNT; i++){
                if(requestBits & (1 << i)){
                    start = micros();

                    while(!Serial1.available() && (micros() - start) < 11){

                    }

                    if(Serial1.available() < 1) return;

                    encoders[i].period = Serial1.read();
                }
            }

            break;
        case REQUEST_DEBUG:
            if(debug != nullptr) *debug = true;

            break;
        default:
            break;
    }
}

void UARTPrintDebug(uint8_t debug) {
    Serial1.write(REQUEST_DEBUG);
    Serial1.write(debug);

    for(int i = 0; i < ENCODER_COUNT; i++){
        if(debug & (1 << i)){
            Serial1.write(encoders[i].error);
        }
    }
}