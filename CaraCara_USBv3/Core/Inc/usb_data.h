/*
 * usb_data.h
 *
 *  Created on: Apr 2, 2026
 *      Author: henryto
 */

#define TELEMETRY_HEADER 0xAA
#define TELEMETRY_PACKET_SIZE 11

/* USB Indexes */
#define USB_IDX_MOTOR0      0
#define USB_IDX_MOTOR1      1
#define USB_IDX_MOTOR2      2
#define USB_IDX_MOTOR3      3
#define USB_IDX_MOTOR4      4
#define USB_IDX_MOTOR5      5
#define USB_IDX_MOTOR6      6
#define USB_IDX_MOTOR7      7
#define USB_IDX_KILL        8
#define USB_IDX_POWERDOWN   9
#define USB_IDX_RGB_RED     10
#define USB_IDX_RGB_GREEN   11
#define USB_IDX_RGB_BLUE    12

#include <stdint.h>
#include "main.h"
/* Function prototypes */
void USB_SendData(uint8_t *greenPressed, uint8_t *bluePressed, KillStates killState, float depth);
void USB_ControlPullup(void);
void USB_UpdateMotorsFromUSB(uint8_t okayToRunMotorsYet, uint8_t* test);
void USB_UpdateKillStateFromUSB(KillStates *killState);
void USB_UpdatePowerStateFromUSB(uint8_t powerDown);
void USB_TransmitRGBLed(int8_t *rgbRed, int8_t *rgbGreen, int8_t *rgbBlue);
void USB_ClearMotorData(void);
