#include "hardware/gpio.h"
#include "pico/stdlib.h"

#define OUT_PIN 0
#define INP_PIN 6

volatile bool btnState = 1;

void cb_button(uint gpio, uint32_t events){
   btnState = !btnState;  // Toggle the button state
}

int main(){
   gpio_init(OUT_PIN); // initialize OUT_PIN, 0
   gpio_set_dir(OUT_PIN, GPIO_OUT); // set OUT_PIN, 0, as an output

   gpio_init(INP_PIN); // initialize INP_PIN, 6
   gpio_set_dir(INP_PIN, GPIO_IN); // set INP_PIN, 6, as an input
   gpio_pull_up(INP_PIN); // enables pull-up resistor for INP_PIN, 6

   // enables an interrupter for when INP_PIN changes to low
   gpio_set_irq_enabled_with_callback(INP_PIN, GPIO_IRQ_EDGE_FALL, true, &cb_button);

   while( true ){ // infinite loop
      if ( btnState == 1 ) 
         gpio_put(OUT_PIN, 0); // set OUT_PIN low (LED off)
      else
         gpio_put(OUT_PIN, 1); // set OUT_PIN high (LED on)
   }
   return(0);
}
