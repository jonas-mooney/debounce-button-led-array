#ifndef MAX7219_H
#define MAX7219_H

#include <stdint.h>

extern const uint8_t* number_patterns[10];

void MAX7219_Write(uint8_t address, uint8_t data);
void MAX7219_Init(void);
void MAX7219_DisplayBuffer(const uint8_t *buffer);

#endif