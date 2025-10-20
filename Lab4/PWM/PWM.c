/* Grace Mahoney
 * RBE 200X - HW4 Q9
 * 2/8/2025
 */
#include <stdio.h> // imports stadndard input-output library
#include "pico/stdlib.h" // imports pico's standard library
#include "hardware/gpio.h" // imports GPIO library
#include "hardware/adc.h" // imports ADC library
#include "hardware/pwm.h" // import pwm library

// 75% duty cycle PWM
// adjustable PRR (1kHz - 10kHz)
// PWM output GPIO0
int main() {
    const int POT_PIN = 26; // potentiometer is ADC0
    const float conversion_factor = 3.3f / (1 << 12); // 12-bit conversion, assume max value == 3.3V
    const int PRR_MAX = 10000; // PRR range of 1kHz to 10kHz
    const int F_SYS = 125000000; // RP2040 default system clock frequency is 125 MHz
    
    adc_init(); // initialize ADC
    adc_gpio_init(POT_PIN); // initialize GPI26 pin (potentiometer)
    adc_select_input(0); // setup as input
    
    float PRR; // Pulse rate repetition
    int wrap; // Wrap
    int chan; // Channel level
    
    // connect GPIO0 and 1 to the PWM
    gpio_set_function(0, GPIO_FUNC_PWM);
    uint slice_num = pwm_gpio_to_slice_num(0); // find the PWM slice connected to GPIO0
    pwm_set_clkdiv(slice_num, 1.0); // set fractional division to 1
    
    // Debugging
    
    const int LED_PIN = 1;
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);
    
    
    uint16_t result; // holds ADC value
    int v = -1; // holds converted ADC value to voltage as an int
    int prev_v = -1; // holds previous voltage reading
    while (true) { // infinite loop
        result = adc_read(); // reads ADC value
        v = (result * conversion_factor) * 100; // converts ADC value to voltage
        
        // Debugging
        
        for (int i = 0; i < v/10; i++) {
            gpio_put(LED_PIN, 1);
            sleep_ms(250);
            gpio_put(LED_PIN, 0);
            sleep_ms(250);
        }
        
        
        if (prev_v != v) { // Check if voltage changed
            sleep_ms(500);
            
            pwm_set_enabled(slice_num, false); // disables PWM
            
            // PRR is determined on a sliding scale with a max of 10 kHz and a min of 1 kHz
            PRR = ((float)v / 330.0) * (PRR_MAX - 1000) + 1000;
            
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
        
        sleep_ms(2000); // Debugging

    }
    return 0;
}
