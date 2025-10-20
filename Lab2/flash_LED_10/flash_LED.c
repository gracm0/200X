/* Grace Mahoney
 * RBE 200X - HW2 Q10
 * 1/24/2025
 */
#include "pico/stdlib.h" // imports pico's standard library

int main() {
	// IO_PIN_GREEN = 0;
	// IO_PIN_RED = 1;
	// IO_PIN_BLUE = 2;
	// IO_PIN_YELLOW = 3;
	// IO_PIN_WHITE = 4;
	
	for(int i = 0; i < 5; i++) { // iterates through IO pin 0 - 4
	        gpio_init(i); // initialize RP2040 gpio pin
	        gpio_set_dir(i, GPIO_OUT); // setup each pin as output
	}
	
	while(true) {
	        for(int i = 0; i < 5; i++) { // iterates through each LED
	                gpio_put(i, 1); // set IO_PIN high
			sleep_ms(200); // 200 ms delay
			gpio_put(i, 0); // set IO_PIN low
	        }
	        
	        sleep_ms(1000); // all LEDs stay dark for 1 sec
	}
}
