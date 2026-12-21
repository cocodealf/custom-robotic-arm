#ifndef UART_ESP_H
#define UART_ESP_H

void initializeUARTEsp();
void UARTRequested(bool* debug);
void UARTPrintDebug(uint8_t debug);

#endif