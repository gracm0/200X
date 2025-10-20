/* Grace Mahoney
 * RBE 200X - HW7 Q5
 * 3/1/2025
 */
#include <stdio.h> // imports standard input-output library
#include <stdbool.h>
#include <stdint.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"

// Stepper motor control pins
#define MOTOR_PIN_1 14
#define MOTOR_PIN_2 15
#define MOTOR_PIN_3 16
#define MOTOR_PIN_4 17

#define BUTTON_PIN 2 // pin for button

#define SPR 2048 // number of steps for half-rotation

volatile bool pressed = false; // true = on, false, off
volatile bool prev_press = false; // true = on, false, off

uint32_t last_interrupt_time = 0;

// initialize motor pins
void init_motor() {
  gpio_init(MOTOR_PIN_1);
  gpio_init(MOTOR_PIN_2);
  gpio_init(MOTOR_PIN_3);
  gpio_init(MOTOR_PIN_4);
  
  gpio_set_dir(MOTOR_PIN_1, GPIO_OUT);
  gpio_set_dir(MOTOR_PIN_2, GPIO_OUT);
  gpio_set_dir(MOTOR_PIN_3, GPIO_OUT);
  gpio_set_dir(MOTOR_PIN_4, GPIO_OUT);
}

// button 
void button_cb() {
  uint32_t current_time = time_us_32();
  
  if ((current_time - last_interrupt_time) > 500000) { // 500 ms delay
    pressed = !pressed; 
    last_interrupt_time = current_time;
    printf("Button registered\n"); // Debugging
  }
}

void apply_pulse(int step, int in1, int in2, int in3, int in4) {
  gpio_put(MOTOR_PIN_1, in1);
  gpio_put(MOTOR_PIN_2, in2);
  gpio_put(MOTOR_PIN_3, in3);
  gpio_put(MOTOR_PIN_4, in4);
  sleep_ms(step);
}

// Rotate stepper motor, true for counter-clockwise rotation
void rotate_stepper(int steps, bool CCW) {
  int step_delay = 25; // ms, delay between steps
  
  if (CCW) {
    for (int i = 0; i < (steps/4); i++) {
        apply_pulse(step_delay, 1, 0, 0, 1);
        apply_pulse(step_delay, 1, 1, 0, 0);
        apply_pulse(step_delay, 0, 1, 1, 0);
        apply_pulse(step_delay, 0, 0, 1, 1);
    }
  } else {
    for (int i = 0; i < (steps/4); i++) {
        apply_pulse(step_delay, 0, 0, 1, 1);
        apply_pulse(step_delay, 0, 1, 1, 0);
        apply_pulse(step_delay, 1, 1, 0, 0);
        apply_pulse(step_delay, 1, 0, 0, 1);
    }
  }
}

int main() {
  stdio_init_all(); // initialize standard input/output lib

  init_motor(); // initialize motor
  
  // initialize button
  gpio_init(BUTTON_PIN);
  gpio_set_dir(BUTTON_PIN, GPIO_IN);
  gpio_pull_up(BUTTON_PIN);
  
  gpio_set_irq_enabled_with_callback(BUTTON_PIN, GPIO_IRQ_EDGE_FALL, true, &button_cb);

  rotate_stepper(SPR/2, pressed); // rotate stepper to "home" position
  
  while (true) {
    printf("Waiting...\n"); // Debugging
    if (pressed != prev_press) { // check if button state changed
      rotate_stepper(SPR/2, pressed);
      prev_press = pressed;
      printf("Rotating...\n");
    }
  }
  
  return 0;
}
