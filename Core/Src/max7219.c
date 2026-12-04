#include "max7219.h"
#include "main.h"

#define MAX7219_REG_NOOP        0x00
#define MAX7219_REG_DIGIT0      0x01
#define MAX7219_REG_DIGIT1      0x02
#define MAX7219_REG_DIGIT2      0x03
#define MAX7219_REG_DIGIT3      0x04
#define MAX7219_REG_DIGIT4      0x05
#define MAX7219_REG_DIGIT5      0x06
#define MAX7219_REG_DIGIT6      0x07
#define MAX7219_REG_DIGIT7      0x08
#define MAX7219_REG_DECODEMODE  0x09
#define MAX7219_REG_INTENSITY   0x0A
#define MAX7219_REG_SCANLIMIT   0x0B
#define MAX7219_REG_SHUTDOWN    0x0C
#define MAX7219_REG_DISPLAYTEST 0x0F

/* Initialize MAX7219 configuration registers */
void MAX7219_Init(void) {
    MAX7219_Write(MAX7219_REG_DISPLAYTEST, 0x00); // Disable display test
    MAX7219_Write(MAX7219_REG_SCANLIMIT,   0x07); // Scan all 8 rows (0-7)
    MAX7219_Write(MAX7219_REG_DECODEMODE,  0x00); // Raw matrix mode (no BCD decoding)
    MAX7219_Write(MAX7219_REG_INTENSITY, 0x00);
    // MAX7219_Write(MAX7219_REG_INTENSITY,   0x03); // Set brightness level (0x00 to 0x0F)
    MAX7219_Write(MAX7219_REG_SHUTDOWN,    0x01); // Wake up display (normal operation)
    
    // Clear matrix display memory
    uint8_t row;
    for (row = 1; row <= 8; row++) {
        MAX7219_Write(row, 0x00);
    }
}

/* Send a 16-bit address/data pair over SPI */
void MAX7219_Write(uint8_t address, uint8_t data) {
    uint8_t packet[2] = {address, data};
    
    // Pull CS low to begin frame
    HAL_GPIO_WritePin(MAX7219_CS_GPIO_Port, MAX7219_CS_Pin, GPIO_PIN_RESET);
    
    // Transmit 2 bytes over SPI1
    HAL_SPI_Transmit(&hspi1, packet, 2, HAL_MAX_DELAY);
    
    // Pull CS high to latch data into MAX7219
    HAL_GPIO_WritePin(MAX7219_CS_GPIO_Port, MAX7219_CS_Pin, GPIO_PIN_SET);
}

  const uint8_t number_zero[8] = {
    0b01111110,
    0b01111110,
    0b01100110,
    0b01100110,
    0b01100110,
    0b01100110,
    0b01111110,
    0b01111110,
  };

  const uint8_t number_one[8] = {
    0b00011000,
    0b00111000,
    0b01111000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b01111110,
    0b01111110
  };

  const uint8_t number_two[8] = {
    0b01111110,
    0b01111110,
    0b00000110,
    0b01111110,
    0b01111110,
    0b01100000,
    0b01111110,
    0b01111110
  };

  const uint8_t number_three[8] = {
    0b01111110,
    0b01111110,
    0b00000110,
    0b01111110,
    0b01111110,
    0b00000110,
    0b01111110,
    0b01111110
  };

  const uint8_t number_four[8] = {
    0b01100110,
    0b01100110,
    0b01100110,
    0b01111110,
    0b01111110,
    0b00000110,
    0b00000110,
    0b00000110
  };

  const uint8_t number_five[8] = {
    0b01111110,
    0b01111110,
    0b01100000,
    0b01111110,
    0b01111110,
    0b00000110,
    0b01111110,
    0b01111110
  };

  const uint8_t number_six[8] = {
    0b01111110,
    0b01111110,
    0b01100000,
    0b01111110,
    0b01111110,
    0b01100110,
    0b01111110,
    0b01111110
  };

  const uint8_t number_seven[8] = {
    0b01111110,
    0b01111110,
    0b00000110,
    0b00001100,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
  };

  const uint8_t number_eight[8] = {
    0b01111110,
    0b01111110,
    0b01100110,
    0b01111110,
    0b01111110,
    0b01100110,
    0b01111110,
    0b01111110,
  };

  const uint8_t number_nine[8] = {
    0b01111110,
    0b01111110,
    0b01100110,
    0b01111110,
    0b01111110,
    0b00000110,
    0b00000110,
    0b00000110,
  };

  const uint8_t* number_patterns[10] = {
    number_zero,
    number_one,
    number_two,
    number_three,
    number_four,
    number_five,
    number_six,
    number_seven,
    number_eight,
    number_nine
  };