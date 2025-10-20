/* Grace Mahoney
 * RBE 200X - HW6 Q9
 * 2/22/2025
 */
 #include <stdio.h> // imports standard input-output library
 #include "pico/stdlib.h" // imports pico's standard library
 #include "hardware/gpio.h" // imports GPIO library
 #include "hardware/pwm.h" // import pwm library
 
 #define MOTOR_PIN 0 // pwm pin for motor
 #define ENCODER_PIN 3 // encoder pin to count encoder pulses
 
 #define wrap 12499 // PWM max value
 #define SYS 125000000 // Hz, system frequency
 
 #define SET_POINT 100 // desired rpm
 #define WINDOW 1000 // ms, time for each cycle
 
 uint freq_slice; // slice used to read encoder pulses
 const float kp = 0.2f; // Proportional gain
 const float ki = 0.1f; // Integral gain
 
 const int SP_PWM = (int) ((SET_POINT * 49.809f) + 1860.6f); // Set point conversion to pwm value
 
 void init_counter(int pin_in) {
   gpio_set_function(pin_in, GPIO_FUNC_PWM);
   
   freq_slice = pwm_gpio_to_slice_num(pin_in);
   
   pwm_config cfg = pwm_get_default_config(); // configures to default settings
   pwm_config_set_clkdiv_mode(&cfg, PWM_DIV_B_RISING); // sets clock divider mode to apply to count B rising edge
   pwm_config_set_clkdiv(&cfg, 1); // sets clock divider to 1
   pwm_init(freq_slice, &cfg, false); // initialize without enabling counter
 }
 
 uint16_t read_freq(int msec) {
   pwm_set_counter(freq_slice, 0);
   pwm_set_enabled(freq_slice, true);
   sleep_ms(msec);
   pwm_set_enabled(freq_slice, false);
   return (uint16_t) pwm_get_counter(freq_slice);
 }
 
 // Develop a PI controller to maintain approx. 100 RPM
 // adjust the PWM duty cycle every 1 second to accommodate changes in load
 int main() {
     stdio_init_all(); // initialize standard input/output lib
 
     // ENCODER SETUP
     init_counter(ENCODER_PIN); // initialize counter
   
     uint16_t count = 0; // holds encoder pulses
     
     /*
     1. set an initial duty cycle (init_dc) to achieve that set point
     2. read the encoder counts
     3. determine the error
     4. new_dc = init_dc + pid_out;
     5. init_dc = new_dc
     6. repeat
     */
     
     // MOTOR / PWM SETUP
     gpio_set_function(MOTOR_PIN, GPIO_FUNC_PWM); // connect GPIO0  to the PWM
     
     uint slice_num = pwm_gpio_to_slice_num(MOTOR_PIN); // Start the motor
     
     pwm_set_wrap(slice_num, wrap); // Set the max pwm value
     pwm_set_clkdiv(slice_num, 1); // No division
     pwm_set_chan_level(slice_num, PWM_CHAN_A, SP_PWM); // Set channel level to desired pwm
     pwm_set_enabled(slice_num, true); // Enable PWM output
 
     // PI CONTROLLER VARIABLES
     int error = 0; // current error
     int prev_error = 0; // error from the previous cycle
     
     int current_pwm = SP_PWM; // initialize current pwm to desired pwm
     int next_pwm = 0; // the pwm the motor will be set to
     
     int p_out = 0; // Proportional value
     int i_out = 0; // Integral value
   
     while (true) { // infinite loop
         count = (int) read_freq(WINDOW); // read encoder frequency       
         error = SP_PWM - (int)((3.6211f * count) + 1843.9f); // find error by subtracting the measured pwm from the desired pwm
         
         printf("count: %d\n", count); // Debugging
       
         // calculate P and I terms
         p_out = (int) (kp * error);
         i_out = (int) (ki * (error + prev_error));
         
         next_pwm = current_pwm + p_out + i_out; // apply correction
         printf("next pwm: %d", next_pwm); // Debugging
         
         // set max and min for pwm value
         if (next_pwm > wrap) {
           next_pwm = wrap;
         } else if (next_pwm < 0) {
           next_pwm = 0;
         }
         
         //printf("Error: %d\n", error); // Debugging
         
         pwm_set_chan_level(slice_num, PWM_CHAN_A, next_pwm); // set new duty cycle
 
         // Update previous pwm and error
         current_pwm = next_pwm;
         prev_error = error;
       
         printf("dc = %d\n", current_pwm); // Debugging
     }
     
     return 0;
 }
