/* Grace Mahoney
 * RBE 200X - HW5 Q10
 * 2/18/2025
 */
#include <stdio.h> // imports standard input-output library
#include "pico/stdlib.h" // imports pico's standard library
#include "hardware/gpio.h" // imports GPIO library
#include "hardware/adc.h" // imports ADC library
#include "hardware/pwm.h" // import pwm library

volatile bool forward = true; // motor direction state

// Interrupt handler (switch debounce)
void button_press(uint gpio, uint32_t events) {
    gpio_set_irq_enabled(gpio, GPIO_IRQ_EDGE_FALL, false); // disables button interrupt
    
    forward = !forward; // toggle motor direction
  
    // Debugging
    printf("pressed - Forward: %s\n", forward ? "true" : "false");
    
    gpio_set_irq_enabled(gpio, GPIO_IRQ_EDGE_FALL, true); // enables button interrupt
}

// adjustable motor speed (~0 rpm - full speed)
// motor reverses direction when button is pressed
// PRR = 1 kHz
// duty cycle varies between 0% and 100% based on the potentiometer
int main() {
    stdio_init_all(); // initialize standard input/output lib

    const unsigned int BUTTON_PIN = 2; // button is GPIO2
    
    // set up switch and interrupt
    gpio_init(BUTTON_PIN); // initialize GPIO2 pin (button)
    gpio_set_dir(BUTTON_PIN, GPIO_IN); // setup as input
    gpio_pull_up(BUTTON_PIN); // enable pull-up resistor
    
    gpio_set_irq_enabled_with_callback(BUTTON_PIN, GPIO_IRQ_EDGE_FALL, true, button_press); // sets up interrupt handler for button

    const unsigned int POT_PIN = 26; // potentiometer is ADC0
    const unsigned int F_SYS = 125000000; // RP2040 default system clock frequency is 125 MHz
    
    adc_init(); // initialize ADC
    adc_gpio_init(POT_PIN); // initialize GPI26 pin (potentiometer)
    adc_select_input(0); // setup as input
    
    const unsigned int PRR = 1000; // Hz, Pulse rate repetition
    const unsigned int wrap = 100; // Wrap
    unsigned int chan; // Channel level
    unsigned int div; // fractional divider
    unsigned int dc; // Duty Cycle
    unsigned int dc_prev = -1; // previous duty cycle
    
    // connect GPIO0 and GPIO 1 to the PWM
    gpio_set_function(0, GPIO_FUNC_PWM);
    gpio_set_function(1, GPIO_FUNC_PWM);
    uint slice_num = pwm_gpio_to_slice_num(0); // find the PWM slice connected to GPIO0
        
    uint16_t result; // holds ADC value
    unsigned int v; // mV, holds converted ADC value to voltage as an int
    
    while (true) { // infinite loop        
        result = adc_read(); // read ADC value
        v = ((result-13) * 330 )/ (4095-13); // 12-bit conversion to voltage (mV), assume max value == 330 mV
        dc = (v*100) / 330; // %, sliding scale based on the ADC value (0%-100%)
      
        if (dc != dc_prev) { // Check if duty cycle changed
            dc_prev = dc;
            
            pwm_set_enabled(slice_num, false); // disable PWM to edit values
        
            // calculate chan_level based on duty cycle
            if (dc == 0) { // duty cycle is 0%, set chan_level to 0
                chan = 0;
            } else if (dc == 100) { // duty cycle is 100%, set chan_level to wrap
                chan = wrap;
            } else {
                chan = (wrap * dc) / 100; 
            }
            
            // calculate clock divider
            div = (F_SYS)/(wrap*PRR); 
            
            // set wrap and clock divider
            pwm_set_wrap(slice_num, wrap);
            pwm_set_clkdiv(slice_num, div);
            
            // if forward is true set chan A, else set chan B
            if (forward) {
                pwm_set_chan_level(slice_num, PWM_CHAN_A, chan); // Channel A gets calculated duty cycle
                pwm_set_chan_level(slice_num, PWM_CHAN_B, 0); // Channel B gets duty cycle of 0%
                printf("True");
                
            } else {
                pwm_set_chan_level(slice_num, PWM_CHAN_A, 0); // Channel A gets duty cycle of 0%
                pwm_set_chan_level(slice_num, PWM_CHAN_B, chan); // Channel B gets calculated duty cycle
                printf("False");
            }            
            
            pwm_set_enabled(slice_num, true); // enable PWM
            
            
            // Debugging
            //printf("duty cycle: %d\nforward: %s\n\n", dc, forward ? "true" : "false");
            //sleep_ms(1000);
            
        }

    }
    
    return 0;
}
