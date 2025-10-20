/* Grace Mahoney
 * RBE 200X - HW5 Q10
 * 2/18/2025
 */
#include <stdio.h> // imports standard input-output library
#include <stdint.h> // imports uint16_t

uint16_t right_justified_temp(uint16_t twelve) {
    twelve &= 0x0FFF;
    return twelve;
}

int main() {
    uint16_t temp = 0x123;
    uint16_t rj_temp = right_justified_temp(temp);
    
    printf("0x%X as a right-justified uint16_t => 0x%X\n", temp, rj_temp);
    
    return 0;
}
