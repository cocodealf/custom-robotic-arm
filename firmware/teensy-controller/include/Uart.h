#ifndef UART_H
#define UART_H

bool initializeUART(uint32_t timeout);
bool requestUART(uint8_t requestCode, uint8_t requestBits, uint8_t value[6]);
void incncomingUART(float dt);
void UARTDebugSent();

#endif