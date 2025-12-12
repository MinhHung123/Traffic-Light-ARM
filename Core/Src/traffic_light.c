#include "traffic_light.h"

enum TrafficState {
	INIT,
	AUTO_RED_GRE,
	AUTO_RED_YEL,
	AUTO_GRE_RED,
	AUTO_YEL_RED,
	RED_CONFIG,
	YEL_CONFIG,
	GRE_CONFIG
};

int red = 10000, yel = 2000, gre = 8000;
int red_tmp = 10000, yel_tmp = 2000, gre_tmp = 8000;
uint16_t counter1 = 0, counter2 = 0;
uint8_t config = 0;
enum TrafficState status = INIT;

void show_counter_on_7seg_1(uint16_t num) {
    int value = num;
    if (value < 0) value = 0;
    int d0 = value % 10;
    int d1 = value / 10;
    led_7seg_set_digit(d0, 3, 0);
    led_7seg_set_digit(d1, 2, 0);
}

void show_counter_on_7seg_2(uint16_t num) {
    int value = num;
    if (value < 0) value = 0;
    int d0 = value % 10;
    int d1 = value / 10;
    led_7seg_set_digit(d0, 1, 0);
    led_7seg_set_digit(d1, 0, 0);
}

void init_config(){
	if(!config){
		red_tmp = red;
		gre_tmp = gre;
		yel_tmp = yel;
		config = 1;
	}
}

void show_config_value(){
	uint16_t v = 0;
	switch (status){
	case RED_CONFIG:
		v = red_tmp/1000;
		break;
	case YEL_CONFIG:
		v = yel_tmp/1000;
		break;
	case GRE_CONFIG:
		v = gre_tmp/1000;
		break;
	default:
		break;
	}
	show_counter_on_7seg_1(v);
}

void short_press_increase(){
	switch (status){
	case RED_CONFIG:
		red_tmp += 1000; if (red_tmp > 99000) red_tmp = 1000;
		show_config_value();
		break;
	case YEL_CONFIG:
		yel_tmp += 1000; if (yel_tmp > 99000) yel_tmp = 1000;
		show_config_value();
		break;
	case GRE_CONFIG:
		gre_tmp += 1000; if (gre_tmp > 99000) gre_tmp = 1000;
		show_config_value();
		break;
	default:
		break;
	}
}

void ensure_red_logic(){
	int tmp =  red_tmp - yel_tmp;
	if(tmp < 0){
		gre_tmp = 0;
		yel_tmp = red_tmp - gre_tmp;
	}
	else{
		gre_tmp = red_tmp - yel_tmp;
	}
}

void ensure_gre_logic(){
	int tmp =  yel_tmp + gre_tmp;
	if(tmp > 99000){
		red_tmp = 99000;
		yel_tmp = red_tmp - gre_tmp;
	}
	else{
		yel_tmp = red_tmp - gre_tmp;
	}
}

void ensure_yel_logic(){
	int tmp =  yel_tmp + gre_tmp;
	if(tmp > 99000){
		red_tmp = 99000;
		gre_tmp = red_tmp - yel_tmp;
	}
	else{
		gre_tmp = red_tmp - yel_tmp;
	}
}

void turn_red_gre_on(){
	HAL_GPIO_WritePin(LED_RED_GPIO_Port, LED_RED_Pin, SET);
	HAL_GPIO_WritePin(LED_GREEN_GPIO_Port, LED_GREEN_Pin, RESET);
	HAL_GPIO_WritePin(LED_YELLOW_GPIO_Port, LED_YELLOW_Pin, RESET);
	HAL_GPIO_WritePin(LED_RED_1_GPIO_Port, LED_RED_1_Pin, RESET);
	HAL_GPIO_WritePin(LED_YELLOW_1_GPIO_Port, LED_YELLOW_1_Pin, RESET);
	HAL_GPIO_WritePin(LED_GREEN_1_GPIO_Port, LED_GREEN_1_Pin, SET);
}

void turn_red_yel_on(){
	HAL_GPIO_WritePin(LED_RED_GPIO_Port, LED_RED_Pin, SET);
	HAL_GPIO_WritePin(LED_GREEN_GPIO_Port, LED_GREEN_Pin, RESET);
	HAL_GPIO_WritePin(LED_YELLOW_GPIO_Port, LED_YELLOW_Pin, RESET);
	HAL_GPIO_WritePin(LED_RED_1_GPIO_Port, LED_RED_1_Pin, RESET);
	HAL_GPIO_WritePin(LED_YELLOW_1_GPIO_Port, LED_YELLOW_1_Pin, SET);
	HAL_GPIO_WritePin(LED_GREEN_1_GPIO_Port, LED_GREEN_1_Pin, RESET);
}

void turn_gre_red_on(){
	HAL_GPIO_WritePin(LED_RED_GPIO_Port, LED_RED_Pin, RESET);
	HAL_GPIO_WritePin(LED_GREEN_GPIO_Port, LED_GREEN_Pin, SET);
	HAL_GPIO_WritePin(LED_YELLOW_GPIO_Port, LED_YELLOW_Pin, RESET);
	HAL_GPIO_WritePin(LED_RED_1_GPIO_Port, LED_RED_1_Pin, SET);
	HAL_GPIO_WritePin(LED_YELLOW_1_GPIO_Port, LED_YELLOW_1_Pin, RESET);
	HAL_GPIO_WritePin(LED_GREEN_1_GPIO_Port, LED_GREEN_1_Pin, RESET);
}

void turn_yel_red_on(){
	HAL_GPIO_WritePin(LED_RED_GPIO_Port, LED_RED_Pin, RESET);
	HAL_GPIO_WritePin(LED_GREEN_GPIO_Port, LED_GREEN_Pin, RESET);
	HAL_GPIO_WritePin(LED_YELLOW_GPIO_Port, LED_YELLOW_Pin, SET);
	HAL_GPIO_WritePin(LED_RED_1_GPIO_Port, LED_RED_1_Pin, SET);
	HAL_GPIO_WritePin(LED_YELLOW_1_GPIO_Port, LED_YELLOW_1_Pin, RESET);
	HAL_GPIO_WritePin(LED_GREEN_1_GPIO_Port, LED_GREEN_1_Pin, RESET);
}

void turn_red_blinky(){
	HAL_GPIO_WritePin(LED_GREEN_GPIO_Port, LED_GREEN_Pin, RESET);
	HAL_GPIO_WritePin(LED_YELLOW_GPIO_Port, LED_YELLOW_Pin, RESET);
	HAL_GPIO_WritePin(LED_YELLOW_1_GPIO_Port, LED_YELLOW_1_Pin, RESET);
	HAL_GPIO_WritePin(LED_GREEN_1_GPIO_Port, LED_GREEN_1_Pin, RESET);
	if(isTimerExpired(3)){
		HAL_GPIO_TogglePin(LED_RED_1_GPIO_Port, LED_RED_1_Pin);
		HAL_GPIO_TogglePin(LED_RED_GPIO_Port, LED_RED_Pin);
		setTimer(3, 500);
	}
}

void turn_yel_blinky(){
	HAL_GPIO_WritePin(LED_GREEN_GPIO_Port, LED_GREEN_Pin, RESET);
	HAL_GPIO_WritePin(LED_RED_GPIO_Port, LED_RED_Pin, RESET);
	HAL_GPIO_WritePin(LED_RED_1_GPIO_Port, LED_RED_1_Pin, RESET);
	HAL_GPIO_WritePin(LED_GREEN_1_GPIO_Port, LED_GREEN_1_Pin, RESET);
	if(isTimerExpired(3)){
		HAL_GPIO_TogglePin(LED_YELLOW_1_GPIO_Port, LED_YELLOW_1_Pin);
		HAL_GPIO_TogglePin(LED_YELLOW_GPIO_Port, LED_YELLOW_Pin);
		setTimer(3, 500);
	}
}

void turn_gre_blinky(){
	HAL_GPIO_WritePin(LED_RED_GPIO_Port, LED_RED_Pin, RESET);
	HAL_GPIO_WritePin(LED_YELLOW_GPIO_Port, LED_YELLOW_Pin, RESET);
	HAL_GPIO_WritePin(LED_YELLOW_1_GPIO_Port, LED_YELLOW_1_Pin, RESET);
	HAL_GPIO_WritePin(LED_RED_1_GPIO_Port, LED_RED_1_Pin, RESET);
	if(isTimerExpired(3)){
		HAL_GPIO_TogglePin(LED_GREEN_1_GPIO_Port, LED_GREEN_1_Pin);
		HAL_GPIO_TogglePin(LED_GREEN_GPIO_Port, LED_GREEN_Pin);
		setTimer(3, 500);
	}
}
void traffic_light_fsm(){
	switch (status) {
		case INIT:
			lcd_clear(WHITE);
			lcd_show_string_center(0, 80, "NORMAL MODE", BLACK, WHITE, 16, 0);
			lcd_draw_circle(120, 160, BLACK, 60 , 1);
			setTimer(0, 1000);
			setTimer(1, gre);
			counter1 = red/1000;
			counter2 = gre/1000;
			show_counter_on_7seg_1(counter1);
			show_counter_on_7seg_2(counter2);
			status = AUTO_RED_GRE;
			break;
		case AUTO_RED_GRE:
			//TODO turn on red
			turn_red_gre_on();
			if(isTimerExpired(0)){
				counter1--;
				counter2--;
				show_counter_on_7seg_1(counter1);
				show_counter_on_7seg_2(counter2);
				setTimer(0, 1000);
			}
			if(is_button_pressed(0)){
				lcd_clear(WHITE);
				lcd_show_string_center(0, 80, "RED CONFIG", RED, WHITE, 16, 0);
				lcd_draw_circle(120, 160, RED, 60 , 1);
				init_config();
				led_7seg_clear_pos(0);
				led_7seg_clear_pos(1);
				status = RED_CONFIG;
			}
			if(isTimerExpired(1)){
				setTimer(0, 1000);
				setTimer(1, yel);
				counter1 = yel/1000;
				counter2 = yel/1000;
				show_counter_on_7seg_1(counter1);
				show_counter_on_7seg_2(counter2);
				status = AUTO_RED_YEL;
			}
			break;
		case AUTO_RED_YEL:
			//TODO turn on yel
			turn_red_yel_on();
			if(isTimerExpired(0)){
				counter1--;
				counter2--;
				show_counter_on_7seg_1(counter1);
				show_counter_on_7seg_2(counter2);

				setTimer(0, 1000);
			}
			if(is_button_pressed(0)){
				lcd_clear(WHITE);
				lcd_show_string_center(0, 80, "RED CONFIG", RED, WHITE, 16, 0);
				lcd_draw_circle(120, 160, RED, 60 , 1);
				init_config();
				led_7seg_clear_pos(0);
				led_7seg_clear_pos(1);
				status = RED_CONFIG;
			}
			if(isTimerExpired(1)){
				counter1 = gre/1000;
				counter2 = red/1000;
				setTimer(0, 1000);
				setTimer(1, gre);
				show_counter_on_7seg_1(counter1);
				show_counter_on_7seg_2(counter2);
				status = AUTO_GRE_RED;
			}
			break;
		case AUTO_GRE_RED:
			turn_gre_red_on();
			//TODO
			if(isTimerExpired(0)){
				counter1--;
				counter2--;
				show_counter_on_7seg_1(counter1);
				show_counter_on_7seg_2(counter2);
				setTimer(0, 1000);
			}
			if(is_button_pressed(0)){
				lcd_clear(WHITE);
				lcd_show_string_center(0, 80, "RED CONFIG", RED, WHITE, 16, 0);
				lcd_draw_circle(120, 160, RED, 60 , 1);
				init_config();
				led_7seg_clear_pos(0);
				led_7seg_clear_pos(1);
				status = RED_CONFIG;
			}
			if(isTimerExpired(1)){
				setTimer(0, 1000);
				setTimer(1, yel);
				counter1 = yel/1000;
				counter2 = yel/1000;
				show_counter_on_7seg_1(counter1);
				show_counter_on_7seg_2(counter2);
				status = AUTO_YEL_RED;
			}
			break;
		case AUTO_YEL_RED:
			turn_yel_red_on();
			if(isTimerExpired(0)){
				counter1--;
				counter2--;
				show_counter_on_7seg_1(counter1);
				show_counter_on_7seg_2(counter2);
				setTimer(0, 1000);
			}
			if(is_button_pressed(0)){
				lcd_clear(WHITE);
				lcd_show_string_center(0, 80, "RED CONFIG", RED, WHITE, 16, 0);
				lcd_draw_circle(120, 160, RED, 60 , 1);
				init_config();
				led_7seg_clear_pos(0);
				led_7seg_clear_pos(1);
				status = RED_CONFIG;
			}
			if(isTimerExpired(1)){
				status = INIT;
			}
			break;
		case RED_CONFIG:
			turn_red_blinky();
			//TODO turn blinky red
			show_config_value();
			if(is_button_pressed(0)){
				lcd_clear(WHITE);
				lcd_show_string_center(0, 80, "YELLOW CONFIG", YELLOW, WHITE, 16, 0);
				lcd_draw_circle(120, 160, YELLOW, 60 , 1);
				status = YEL_CONFIG;
			}
			if(is_button_pressed(2)){
				ensure_red_logic();
					config = 0;
					red = red_tmp;
					yel = yel_tmp;
					gre = gre_tmp;

				status = INIT;
			}
			break;
		case YEL_CONFIG:
			turn_yel_blinky();
			show_config_value();
			if(is_button_pressed(0)){
				lcd_clear(WHITE);
				lcd_show_string_center(0, 80, "GREEN CONFIG", GREEN, WHITE, 16, 0);
				lcd_draw_circle(120, 160, GREEN, 60 , 1);
				status = GRE_CONFIG;
			}
			if(is_button_pressed(2)){
				ensure_yel_logic();
					config = 0;
					red = red_tmp;
					yel = yel_tmp;
					gre = gre_tmp;

				status = INIT;
			}
			break;
		case GRE_CONFIG:
			turn_gre_blinky();
			show_config_value();
			if(is_button_pressed(0)){
				status = INIT;
			}
			if(is_button_pressed(2)){
				ensure_gre_logic();
					config = 0;
					red = red_tmp;
					yel = yel_tmp;
					gre = gre_tmp;

				status = INIT;
			}
			break;
		default:
			break;
	}
}
