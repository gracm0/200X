#include "pico/stdlib.h"

int main() {
    //Q9
    const int IO_PIN = 22; // select gpio pin 22 as output
    
    gpio_init(IO_PIN); // initialize RP2040 gpio pin
    gpio_set_dir(IO_PIN, GPIO_OUT); // setup as output
          
    while(true) { // infinite loop
            // flashes the LED at a 1Hz rate 5 times
      for (int i = 0; i < 5; i++) {
        gpio_put(IO_PIN, 1); // set IO_PIN high
        sleep_ms(500); // 500 ms delay
        gpio_put(IO_PIN, 0); // set IO_PIN low
        sleep_ms(500); // 500 ms delay
      }
      // flashes the LED at a 5 Hz rate 5 times
      for (int i = 0; i < 5; i++) {
        gpio_put(IO_PIN, 1); // set IO_PIN high
        sleep_ms(100); // 100 ms delay
        gpio_put(IO_PIN, 0); // set IO_PIN low
        sleep_ms(100); // 100 ms delay
      }
      
      return 0;
    }
}
