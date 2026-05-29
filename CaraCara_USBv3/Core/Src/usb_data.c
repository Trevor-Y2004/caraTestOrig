/*
 * usb_data.c
 *
 *  Created on: Apr 2, 2026
 *      Author: henryto
 */

#include "usb_data.h"
#include "main.h"
#include "usbd_cdc_if.h"

extern TIM_HandleTypeDef htim1;
extern TIM_HandleTypeDef htim2;
extern TIM_HandleTypeDef htim3;
extern TIM_HandleTypeDef htim4;
extern TIM_HandleTypeDef htim5;
extern TIM_HandleTypeDef htim6;
extern TIM_HandleTypeDef htim7;
extern TIM_HandleTypeDef htim15;
extern TIM_HandleTypeDef htim16;
extern TIM_HandleTypeDef htim17;
extern UART_HandleTypeDef huart2;

extern int32_t usbBuffer[16];

void USB_SendData(uint8_t *greenPressed, uint8_t *bluePressed, KillStates killState, float depth){
    uint8_t packet[TELEMETRY_PACKET_SIZE];
    packet[0] = TELEMETRY_HEADER;
    packet[1] = *greenPressed;
    packet[2] = *bluePressed;
    packet[3] = killState.extKillState;
    packet[4] = killState.intKillState;
    memcpy(&packet[5], &depth, sizeof(float));
    packet[9] = '\r';
    packet[10] = '\n';

    CDC_Transmit_FS(packet, sizeof(packet));

    //reset events
    *greenPressed = 0;
    *bluePressed  = 0;
}

void USB_ControlPullup(){
	  GPIO_PinState usbPresent = HAL_GPIO_ReadPin(GPIOC, VBUS_DETECT_Pin);
	  if (usbPresent){
		  HAL_GPIO_WritePin(GPIOC, LED_RED_Pin, GPIO_PIN_RESET);
		  HAL_GPIO_WritePin(GPIOA, D__PU_Pin, GPIO_PIN_SET);
	  }
	  else {
		  HAL_GPIO_WritePin(GPIOA, D__PU_Pin, GPIO_PIN_RESET);
		  HAL_GPIO_WritePin(GPIOC, LED_RED_Pin, GPIO_PIN_SET);
	  }
}

void USB_UpdateMotorsFromUSB(uint8_t okayToRunMotorsYet, uint8_t* test){
	//update the 8 motor values
	if (okayToRunMotorsYet == 1){
		*test += 1;
	  Set_TIM_Compare(&htim1, usbBuffer[USB_IDX_MOTOR0]);
	  Set_TIM_Compare(&htim2, usbBuffer[USB_IDX_MOTOR1]);
	  Set_TIM_Compare(&htim3, usbBuffer[USB_IDX_MOTOR2]);
	  Set_TIM_Compare(&htim4, usbBuffer[USB_IDX_MOTOR3]);
	  Set_TIM_Compare(&htim5, usbBuffer[USB_IDX_MOTOR4]);
	  Set_TIM_Compare(&htim15, usbBuffer[USB_IDX_MOTOR5]);
	  Set_TIM_Compare(&htim16, usbBuffer[USB_IDX_MOTOR6]);
	  Set_TIM_Compare(&htim17, usbBuffer[USB_IDX_MOTOR7]);
	}
}

void USB_UpdateKillStateFromUSB(KillStates *killState){
	if (usbBuffer[USB_IDX_KILL] !=0){ // if the kill value isn't zero then set the internal kill pin high
	  HAL_GPIO_WritePin(GPIOC, INT_KILL_Pin, GPIO_PIN_SET);
	  killState->intKillState = 1;
	  killState->prevIntKillState = 1;
	}
	else {
	  HAL_GPIO_WritePin(GPIOC, INT_KILL_Pin, GPIO_PIN_RESET);
	  killState->intKillState = 0;
	}
}

void USB_UpdatePowerStateFromUSB(uint8_t powerDown){
	if ((usbBuffer[USB_IDX_POWERDOWN] == 1) || (powerDown == 1)){ // if the button or usb packet triggers power down then set power off pin high
	  HAL_GPIO_WritePin(GPIOC, POWER_OFF_Pin, GPIO_PIN_SET);
	}
}

void USB_TransmitRGBLed(int8_t *rgbRed, int8_t *rgbGreen, int8_t *rgbBlue){
	if ((*rgbRed != usbBuffer[10]) || (*rgbGreen != usbBuffer[11]) || (*rgbBlue != usbBuffer[12])){ // If the received color data changes
		*rgbRed = usbBuffer[10];
		*rgbGreen = usbBuffer[11];
		*rgbBlue = usbBuffer[12];

		char uartBuffer[20]; // Enough space for "255 000 010\r\n"

		// Format into ASCII string with leading zeros
		sprintf(uartBuffer, "%03lu %03lu %03lu\n",
			  (unsigned long)*rgbRed, //fixme idk why it's a long
			  (unsigned long)*rgbGreen,
			  (unsigned long)*rgbBlue);

		// Transmit via UART
		HAL_UART_Transmit(&huart2, (uint8_t*)uartBuffer, strlen(uartBuffer), HAL_MAX_DELAY);
	}
}

void USB_ClearMotorData(){
	for (uint8_t i = 0; i < 8; i++) {
	  usbBuffer[i] = 0;
	}
}
