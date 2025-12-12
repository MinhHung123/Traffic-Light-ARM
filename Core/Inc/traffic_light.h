#ifndef INC_TRAFFIC_LIGHT_H_
#define INC_TRAFFIC_LIGHT_H_

#include "software_timer.h"
#include "lcd.h"
#include "button.h"
#include "led_7.h"
#include "input_reading.h"

void traffic_light_fsm();
void show_counter_on_7seg_1(uint16_t num);
void show_counter_on_7seg_2(uint16_t num);
void init_config();
void show_config_value();
void short_press_increase();
void turn_red_gre_on();
void turn_red_yel_on();
void turn_gre_red_on();
void turn_yel_red_on();
void turn_red_blinky();
void turn_yel_blinky();
void turn_gre_blinky();

#endif /* INC_TRAFFIC_LIGHT_H_ */
