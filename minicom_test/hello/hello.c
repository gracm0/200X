/* Grace Mahoney
 */
#include <stdio.h> // imports standard input-output library
#include "pico/stdlib.h" // imports pico's standard library

int main() {
    stdio_init_all();
    
    while (true) {
        printf("Hello, world!\n");
        sleep_ms(1000);
    }
    
    return 0;
}
