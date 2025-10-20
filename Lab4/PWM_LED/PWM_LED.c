/* Grace Mahoney
 * RBE 200X - HW4 Q10
 * 2/8/2025
 */
#include <stdio.h> // imports stadndard input-output library
#include "pico/stdlib.h" // imports pico's standard library
#include "hardware/gpio.h" // imports GPIO library
#include "hardware/adc.h" // imports ADC library
#include "hardware/pwm.h" // import pwm library

int main() {
    const int POT_PIN = 26; // potentiometer is ADC0
    const float conversion_factor = 3.3f / (1 << 12); // 12-bit conversion, assume max value == 3.3V
    const int PRR_MAX = 10000; // PRR range of 1kHz to 10kHz
    const int F_SYS = 125000000; // RP2040 default system clock frequency is 125 MHz
    
    adc_init(); // initialize ADC
    adc_gpio_init(POT_PIN); // initialize GPI26 pin (potentiometer)
    adc_select_input(0); // setup as input
    
    float PRR; // Pulse rate repetition
    int div = 1; // fractional divider
    int wrap; // Wrap
    int chan; // Channel level
    
    // connect GPIO0 and 1 to the PWM
    gpio_set_function(0, GPIO_FUNC_PWM);
    uint slice_num = pwm_gpio_to_slice_num(0); // find the PWM slice connected to GPIO0
    
    // Red LED set up
    gpio_init(1);
    gpio_set_dir(1, GPIO_OUT);
    
    // Green LED set up
    gpio_init(2);
    gpio_set_dir(2, GPIO_OUT);
    
    // Blue LED set up
    gpio_init(3);
    gpio_set_dir(3, GPIO_OUT);
    
    // Yellow LED set up
    gpio_init(4);
    gpio_set_dir(4, GPIO_OUT);
    
    uint16_t result; // holds ADC value
    int v = -1; // holds converted ADC value to voltage as an int
    int prev_v = -1; // holds previous voltage reading
    while (true) { // infinite loop
        result = adc_read(); // reads ADC value
        v = (result * conversion_factor) * 100; // converts ADC value to voltage
        
        if (prev_v != v) { // Check if voltage changed
            sleep_ms(500);
            
            pwm_set_enabled(slice_num, false); // disables PWM
            
            // PRR is determined on a sliding scale with a max of 10 kHz and a min of 1 kHz
            PRR = ((float)v / 330.0) * (PRR_MAX - 1000) + 1000;
            
            // turn all LEDs off (GPIO 1-4)
            for (int i = 0; i < 4; i++) { 
                gpio_put(i+1, 0);
            }
            
            // Turn corresponding LED on depending on frequency
            if (PRR < 2500) { // turn Red LED on
                gpio_put(1, 1);
            } else if (PRR < 5000) { // turn green LED on
                gpio_put(2, 1); // not reaching
            } else if (PRR < 7500) { // turn blue LED on
                gpio_put(3, 1);
            } else { // turn yellow LED on
                gpio_put(4, 1);
            }
            
            wrap = (int) (F_SYS / PRR) -1;
            // Checks wrap value is within range
            if (wrap > 65535) { // max wrap val
                div = (int) ((F_SYS)/(60000*PRR));
                wrap = 60000 - 1;
            } else {
                div = 1;
            }
            
            chan = (int)(wrap * .75);
            
            // wrap and channel level are calculated for a duty cycle of 75%
            pwm_set_wrap(slice_num, wrap);
            pwm_set_chan_level(slice_num, PWM_CHAN_A, chan);
            pwm_set_clkdiv(slice_num, div); // set fractional division (default 1);
            
            pwm_set_enabled(slice_num, true); // Enables PWM
            prev_v = v;
            
        }

    }
    return 0;
}
