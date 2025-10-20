/* Grace Mahoney
 * RBE 200X - HW5 Q9
 * 2/8/2025
 */
#include <stdio.h> // imports standard input-output library
#include "pico/stdlib.h" // imports pico's standard library
#include "hardware/gpio.h" // imports GPIO library
#include "hardware/adc.h" // imports ADC library
#include "hardware/pwm.h" // import pwm library

// adjustable duty cycle (0%-100%)
// PRR = 10 kHz
// PWM output GPIO0
int main() {
    stdio_init_all(); // initialize standard input/output lib

    const unsigned int POT_PIN = 26; // potentiometer is ADC0
    const unsigned int F_SYS = 125000000; // RP2040 default system clock frequency is 125 MHz
    
    adc_init(); // initialize ADC
    adc_gpio_init(POT_PIN); // initialize GPI26 pin (potentiometer)
    adc_select_input(0); // setup as input
    
    const unsigned int PRR = 10000; // Hz, Pulse rate repetition
    const unsigned int wrap = 100; // Wrap
    unsigned int chan; // Channel level
    unsigned int div; // fractional divider
    unsigned int dc; // Duty Cycle
    unsigned int dc_prev = -1; // previous duty cycle
    
    // connect GPIO0 to the PWM
    gpio_set_function(0, GPIO_FUNC_PWM);
    uint slice_num = pwm_gpio_to_slice_num(0); // find the PWM slice connected to GPIO0
        
    uint16_t result; // holds ADC value
    unsigned int v; // mV, holds converted ADC value to voltage as an int
    while (true) { // infinite loop        
        result = adc_read(); // read ADC value (13-4095)
        v = ((result-13) * 330 )/ (4095-13); // 12-bit conversion to voltage (mV), assume max value == 330 mV
        dc = (v*100) / 330; // %, sliding scale based on the ADC value (0%-100%)
        
        if (dc != dc_prev) { // check if duty cycle changed
            dc_prev = dc;
            
            pwm_set_enabled(slice_num, false); // disable PWM to edit values
        
            // calculate chan_level based on duty cycle
            if (dc == 0) {
                chan = 0;
            } else if (dc == 100) {
                chan = wrap;
            } else {
                chan = (wrap * dc) / 100; 
            }
            
            // calculate clock divider
            div = (F_SYS)/(wrap*PRR); 
            
            // set wrap, channel level, and clock divider
            pwm_set_wrap(slice_num, wrap);
            pwm_set_chan_level(slice_num, PWM_CHAN_A, chan);
            pwm_set_clkdiv(slice_num, div);
            
            pwm_set_enabled(slice_num, true); // Enables PWM
            /*
            // Debugging
            printf("chan_level: %d\nwrap: %d\nduty cycle: %d\n", chan, wrap, dc);
            sleep_ms(1000);
            */
        }

    }
    
    return 0;
}
