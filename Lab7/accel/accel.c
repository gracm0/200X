/* Grace Mahoney
 * RBE 200X - HW7 Q6
 * 3/1/2025
 */
#include <stdio.h> // imports standard input-output library
#include "pico/stdlib.h" // imports pico's standard library 
#include "hardware/pwm.h" // import pwm library
#include "hardware/i2c.h" // import i2c library
#include "math.h" // import math library

#define SERVO_PIN 16
#define PWM 125000 // 50 Hz

void check_afs_sel() {
    uint8_t reg = 0x1C; // ACCEL_CONFIG register address
    uint8_t accel_config; 
    
    // Read the ACCEL_CONFIG register
    i2c_write_blocking(i2c_default, 0x68, &reg, 1, true);
    i2c_read_blocking(i2c_default, 0x68, &accel_config, 1, false);
    
    // Extract the AFS_SEL bits (bits 4 and 3)
    uint8_t afs_sel = (accel_config >> 3) & 0x03;
    
    // Check the AFS_SEL value for +/-2g
    if (afs_sel == 0x00) {
        printf("AFS_SEL is set to ±2g\n");
    } else {
        printf("AFS_SEL is not set to ±2g\n");
    }
}

// Initialize the MPU-6050 accelerometer
void init_mpu6050() {
  uint8_t accel_config[] = {0x1C, 0x00}; // Set AFS_SEL to +/- 2g
  i2c_write_blocking(i2c_default, 0x68, accel_config, 2, false);
  sleep_ms(50); // delay for stability
}

// Reset and wake up the MPU-6050
void reset_mpu6050() {
  uint8_t buf[] = {0x6B, 0x80}; // reset command
  i2c_write_blocking(i2c_default, 0x68, buf, 2, false);
  sleep_ms(100);
  
  buf[1] = 0x00; // clear sleep mode
  i2c_write_blocking(i2c_default, 0x68, buf, 2, false);
  sleep_ms(100);
}

// Use the x-axis output of the MPU-6050 accelerometer to the duty 
// cycle of the PWM signal that controls motor speed
// Max CCW when X-axis measures -1g
// Max CW when acceleration is +1g
// Speed varies linearly between 0 and +/-1g
int main() {
    stdio_init_all(); // initialize standard input/output lib
    i2c_init(i2c_default, 400000); // initialize I2C at 400 kHz
    
    uint8_t accel_xout[2]; // {accel_xout_H, accel_xout_L}
    uint16_t accel_x; // 16-bit raw acceleration value
    float accel_g; // accel_x converted to g (-/+1g range)

    const unsigned int F_SYS = 125000000; // RP2040 default system clock frequency is 125 MHz
    const unsigned int wrap = 10000; // Wrap value
    unsigned int div = 250; // clock divider
    unsigned int dc; // Duty Cycle

    // connects GPIO4 and 5 to SDA/SCL
    gpio_set_function(4, GPIO_FUNC_I2C);
    gpio_set_function(5, GPIO_FUNC_I2C);
    gpio_pull_up(4);
    gpio_pull_up(5);
    
    // connect GPIO16 to the PWM
    gpio_set_function(SERVO_PIN, GPIO_FUNC_PWM);
  
    uint slice_num = pwm_gpio_to_slice_num(SERVO_PIN); // get PWM slice number
    
    // set PWM values (PRR of about 500 counts per ms)
    pwm_set_wrap(slice_num, wrap);
    pwm_set_clkdiv(slice_num, div);
    pwm_set_chan_level(slice_num, PWM_CHAN_A, 500); // pulse width is about 500
    pwm_set_enabled(slice_num, true);
    
    reset_mpu6050(); // reset and wake up mpu
    init_mpu6050(); // initialize up mpu
    
    const uint8_t reg = 0x3B; // accel_xOUT_H register address
    
    // infinite loop
    while (true) {
        
        // Read acceleration data
        i2c_write_blocking(i2c_default, 0x68, &reg, 1, true);
        sleep_ms(1000);
        i2c_read_blocking(i2c_default, 0x68, accel_xout, 2, false);

        accel_x = (accel_xout[0] << 8 | accel_xout[1]); // Combine high and low values
        accel_g = accel_x / 16384.0; // convert from 16-bit value to g
        
        
        
        if (accel_g > 2) { accel_g -= 4; } // Handle edge cases range of (-1, 1)
        printf("g: %f\n", accel_g); // Debugging
        
        // calculate pwm values, on a sliding scale based on the accel_g value  
        dc = accel_g < 0 ? (int) (750 - fabs(accel_g*500)) : (int) fabs(accel_g*500) + 750;
        if (dc < 250) { dc = 250; }
        if (dc > 1250) { dc = 1250; }
        
        pwm_set_enabled(slice_num, false);
        printf("dc: %d\n", dc);
        pwm_set_chan_level(slice_num, PWM_CHAN_A, dc);
        pwm_set_enabled(slice_num, true);
        
    }
    
    return 0;
}
