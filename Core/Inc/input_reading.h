#ifndef INC_INPUT_READING_H_
#define INC_INPUT_READING_H_

#include "main.h"
#include "button.h"

void button_reading (void);
int is_button_pressed(unsigned char index) ;
void button_init_state();
int is_button_pressed(uint8_t index);
int is_button_pressed_1s(uint8_t index);
int is_button_down(uint8_t index);


#endif /* INC_INPUT_READING_H_ */
