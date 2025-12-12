#include "main.h"
#include "traffic_light.h"
#include "button.h"

#define NO_OF_BUTTONS 3

#define DURATION_FOR_AUTO_INCREASING  100

#define BUTTON_IS_PRESSED  GPIO_PIN_RESET
#define BUTTON_IS_RELEASED GPIO_PIN_SET

static GPIO_PinState buttonBuffer[NO_OF_BUTTONS];

static GPIO_PinState debounceButtonBuffer1[NO_OF_BUTTONS];
static GPIO_PinState debounceButtonBuffer2[NO_OF_BUTTONS];
static GPIO_PinState debounceButtonBuffer3[NO_OF_BUTTONS];
static GPIO_PinState lastStable[NO_OF_BUTTONS];

static uint8_t pressed_flag[NO_OF_BUTTONS];
static uint8_t flagForButtonPress1s[NO_OF_BUTTONS];

static uint16_t counterForButtonPress1s[NO_OF_BUTTONS];

void button_init_state(){
	for (uint8_t i = 0; i < NO_OF_BUTTONS; i++) {
		debounceButtonBuffer1[i] = debounceButtonBuffer2[i] = BUTTON_IS_RELEASED;
		buttonBuffer[i] = BUTTON_IS_RELEASED;
		lastStable[i] = BUTTON_IS_RELEASED;
		pressed_flag[i] = 0;
		counterForButtonPress1s[i] = 0;
		flagForButtonPress1s[i] = 0;
	}
}


void button_reading(void) {
    for (uint8_t i = 0; i < NO_OF_BUTTONS; i++) {
        // Dịch buffer debounce
        debounceButtonBuffer3[i] = debounceButtonBuffer2[i];
        debounceButtonBuffer2[i] = debounceButtonBuffer1[i];

        // Chuyển từ button_count[] -> trạng thái nhấn/thả
        GPIO_PinState currentState = BUTTON_IS_RELEASED;

        switch (i) {
            case 0:
                // nếu count > 0 nghĩa là nút đang được giữ, coi là PRESSED
                currentState = (button_count[0] > 0) ? BUTTON_IS_PRESSED : BUTTON_IS_RELEASED;
                break;
            case 1:
                currentState = (button_count[1] > 0) ? BUTTON_IS_PRESSED : BUTTON_IS_RELEASED;
                break;
            case 2:
                currentState = (button_count[2] > 0) ? BUTTON_IS_PRESSED : BUTTON_IS_RELEASED;
                break;
            default:
                break;
        }

        debounceButtonBuffer1[i] = currentState;

        // Nếu 3 mẫu giống nhau thì coi là đã ổn định
        if (debounceButtonBuffer1[i] == debounceButtonBuffer2[i] &&
            debounceButtonBuffer2[i] == debounceButtonBuffer3[i]) {
            buttonBuffer[i] = debounceButtonBuffer1[i];
        }

        // phát hiện cạnh xuống: RELEASED -> PRESSED => ấn 1 lần
        if (lastStable[i] == BUTTON_IS_RELEASED && buttonBuffer[i] == BUTTON_IS_PRESSED) {
            pressed_flag[i] = 1;
        }

        if (buttonBuffer[i] == BUTTON_IS_PRESSED) {
			// If a button is pressed, we start counting
			if (counterForButtonPress1s[i] < DURATION_FOR_AUTO_INCREASING) {
				counterForButtonPress1s[i]++;
			} else {
				// The flag is turned on when 1 second has passed
				// since the button was pressed
				flagForButtonPress1s[i] = 1;
				// TODO: Handle long-press action
			}
		} else {
			counterForButtonPress1s[i] = 0;
			flagForButtonPress1s[i] = 0;
		}

        // cập nhật trạng thái ổn định cuối cùng
        lastStable[i] = buttonBuffer[i];
    }
}


int is_button_pressed(uint8_t index) {
	if(index >= NO_OF_BUTTONS) return 0;
	if (pressed_flag[index]) {
		pressed_flag[index] = 0;
		return 1;
	}
	return 0;
}

int is_button_pressed_1s(unsigned char index){
	if(index >= NO_OF_BUTTONS) return 0;
	if(flagForButtonPress1s[index] == 1) return 1;
	return 0;
}

int is_button_down(uint8_t index){
    if(index >= NO_OF_BUTTONS) return 0;
    return buttonBuffer[index] == BUTTON_IS_PRESSED;
}
