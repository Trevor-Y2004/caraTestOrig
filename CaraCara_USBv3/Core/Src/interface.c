/*
 * interface.c
 *
 *  Created on: Apr 10, 2026
 *      Author: henryto
 */

#include "interface.h"
#include "usb_data.h"
#include "main.h"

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

void Interface_ButtonPressedEvent(uint8_t *powerDown, uint8_t *checkRedMode, uint8_t *greenPressed, uint8_t *bluePressed, uint8_t *lockColor, uint8_t *buttonPushedAlready, uint8_t *buttonReleased, uint8_t color){
	GPIO_PinState buttonState = HAL_GPIO_ReadPin(GPIOC, BUTTON_IN_Pin); // read the button status
	static uint32_t wentLowTime, wentHighTime;

	if (buttonState == GPIO_PIN_RESET && (*buttonPushedAlready == 0)){ // if the button gets pulled low (pushed) and it wasn't pulled low on the previous cycle
		wentLowTime = HAL_GetTick();
		*lockColor = 1; // lock the current led color so that we can blink it repeatedly
		*buttonPushedAlready = 1; // this lets us know the button it already pushed so it doesn't get stuck if the button is held down

		if (color == RED){
			/*we will use red to turn the sub off.
			* The red led will flash slowly and the user will have to push it a
			* second time in order to avoid accidentally powering the sub off
			*/

			__HAL_TIM_SET_AUTORELOAD(&htim6, 7500); // give a longer period for the red led
			*checkRedMode = 1; // enter checkRedMode (we check for the second button push)
		}
		else {
			if (color == GREEN){
				//CDC_Transmit_FS((uint8_t *)"Green\r\n", 7);
				*greenPressed = 1;
				// fix me transmit something over USB so software can know we want to enter autonomous mode or whatever
			}
			else if (color == BLUE){
				//CDC_Transmit_FS((uint8_t *)"Blue\r\n", 6);
				*bluePressed = 1;
				// fix me transmit something over USB so software can know we want to enter autonomous mode or whatever
			}
			__HAL_TIM_SET_AUTORELOAD(&htim6, 2000); // for non red colors we blink the leds faster
		}
		__HAL_TIM_SET_COUNTER(&htim6, __HAL_TIM_GET_AUTORELOAD(&htim6) - 1); // force the previous timer to overflow, otherwise the led might stay on for a bit before the blink starts
	}

	else if ((*buttonPushedAlready == 1) && (buttonState == GPIO_PIN_SET) && ((HAL_GetTick() - wentLowTime) > 200)){
		wentHighTime = HAL_GetTick();
		*buttonReleased = 1; // we know the button was released
	}

	if ((*checkRedMode == 1) && (*buttonReleased == 1) && (buttonState == GPIO_PIN_RESET) && ((HAL_GetTick() - wentHighTime) > 200)){
		*powerDown = 1; // power down if the red led is flashing and gets pressed a second time
		//CDC_Transmit_FS((uint8_t *)"Power Off\r\n", 11);
		// note that switch bounce is an issue with a standard push button. Hopefully the piezo button won't have any issues
	}
}

void Interface_HandleKillState(KillStates *killStates, uint8_t *okayToRunMotorsYet){
    killStates->extKillState = HAL_GPIO_ReadPin(EXT_KILL_GPIO_Port, EXT_KILL_Pin);

    if ((killStates->extKillState == 1) && (killStates->prevExtKillState == 0)){
        killStates->prevExtKillState = 1;

        // if the ext kill state is high then set the motor values to zero
        // so that hopefully the motors don't immediately spin after kill magnet is replaced.
        USB_ClearMotorData();
        // fixme send usb data telling computer the sub is supposed to be killed
        // so that the motors don't continue running after un-killing
    }

    if (((killStates->prevExtKillState == 1) && (killStates->extKillState == 0) && (killStates->intKillState == 0)) ||
        ((killStates->intKillState == 0) && (killStates->prevIntKillState == 1) && (killStates->extKillState == 0))){
        // if we were killed before and now we aren't and neither of the kills are triggered anymore then calibrate the ESC's
        killStates->prevExtKillState = 0;
        killStates->prevIntKillState = 0;
        *okayToRunMotorsYet = 0;

        // set all motors to 1500uS so they can be calibrated after being re-powered
        __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, 35999);
        __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 35999);
        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 35999);
        __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, 35999);
        __HAL_TIM_SET_COMPARE(&htim5, TIM_CHANNEL_1, 35999);
        __HAL_TIM_SET_COMPARE(&htim15, TIM_CHANNEL_1, 35999);
        __HAL_TIM_SET_COMPARE(&htim16, TIM_CHANNEL_1, 35999);
        __HAL_TIM_SET_COMPARE(&htim17, TIM_CHANNEL_1, 35999);

        __HAL_TIM_CLEAR_FLAG(&htim7, TIM_FLAG_UPDATE);
        __HAL_TIM_SET_COUNTER(&htim7, 0);
        HAL_TIM_Base_Start_IT(&htim7); // start 3 second timer to calibrate ESC's
    }
}
