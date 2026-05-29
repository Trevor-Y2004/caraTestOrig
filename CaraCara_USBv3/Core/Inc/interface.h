/*
 * interface.h
 *
 *  Created on: Apr 10, 2026
 *      Author: henryto
 */

#ifndef INC_INTERFACE_H_
#define INC_INTERFACE_H_

#define RED   'G'  // if the red led is on, the 'G' is confusing but this is what the color variable gets set to when the red led is on
#define GREEN 'B'  // same for green
#define BLUE  'R'  // same for blue

#include <stdint.h>
#include "main.h"
/* Function prototypes */
void Interface_ButtonPressedEvent(uint8_t *powerDown, uint8_t *checkRedMode, uint8_t *greenPressed, uint8_t *bluePressed, uint8_t *lockColor, uint8_t *buttonPushedAlready, uint8_t *buttonReleased, uint8_t color);
void Interface_HandleKillState(KillStates *killStates, uint8_t *okayToRunMotorsYet);

#endif /* INC_INTERFACE_H_ */
