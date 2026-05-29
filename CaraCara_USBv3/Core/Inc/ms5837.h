#ifndef __MS5837_H
#define __MS5837_H

#include "main.h"
#include <stdint.h>

/* MS5837 command definitions */
#define MS5837_ADDR              0x76
#define MS5837_RESET             0x1E
#define MS5837_ADC_READ          0x00
#define MS5837_PROM_READ         0xA0
#define MS5837_CONVERT_D1_8192   0x4A
#define MS5837_CONVERT_D2_8192   0x5A

/* Function prototypes */
void MS5837_CheckStatus(uint8_t *usb_tx_buffer);
void MS5837_ReadPROM(uint8_t usb_tx_buffer[64], uint16_t coefficients[8]);
void MS5837_StartD1(void);
uint32_t MS5837_ReadPressure(void);
uint32_t MS5837_ReadTemp(void);
void MS5837_StartD2(void);
float MS5837_ComputeDepth(uint32_t D1_pressure, uint32_t D2_temperature, uint16_t coefficients[8]);
uint8_t crc4(uint16_t coefficients[8]);

#endif /* __MS5837_H */
