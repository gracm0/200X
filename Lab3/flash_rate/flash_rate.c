/* Grace Mahoney
 * RBE 200X - HW2 Q8
 * 1/31/2025
 */
#include <stdio.h> // imports stadndard input-output library
#include "pico/stdlib.h" // imports pico's standard library
#include "hardware/gpio.h" // imports GPIO library
#include "hardware/adc.h" // imports ADC library

int main() {
    const int LED_PIN = 20; // red LED is GPIO20
    const int POT_PIN = 26; // potentiometer is adc GPIO26
    const float conversion_factor = 3.3f / (1 << 12); // 12-bit conversion, assume max value == 3.3V
    // 0 Hz - 50 Hz
    const int MAX_FREQ = 50; // Hz
    
    gpio_init(LED_PIN); // initialize GPI20 pin (LED)
    gpio_set_dir(LED_PIN, GPIO_OUT); // setup as output
    
    adc_init();
    adc_gpio_init(POT_PIN); // initialize GPI26 pin (potentiometer)
    adc_select_input(0); // setup as input
    
    uint16_t result; // holds ADC value
    float v; // holds converted ADC value to voltage
    float freq; // holds frequency of LED
    float time; // holds time
    while (true) { // infinite loop
        result = adc_read(); // reads ADC value
        v = result * conversion_factor; // converts ADC value to voltage
        
        freq = (v / 3.3) * MAX_FREQ; // calculate frequency of LED using the percent of max voltage (3.3V)
      
        // Check if GPIO26 does not output lowest voltage
        if (freq >= 1) {
            time = (1/freq)*1000; // ms, calculate period LED is on and off to flash at the given frequency
            
            gpio_put(LED_PIN, 1); // set LED_PIN low
	    sleep_ms(time/2); // delay
	    gpio_put(LED_PIN, 0); // set LED_PIN high
	    sleep_ms(time/2); // delay
        } else { // freq == 0
            gpio_put(LED_PIN, 1); // set LED_PIN low
        }
        
        
    }

    return 0;
}
