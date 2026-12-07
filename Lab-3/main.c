// Yeabsra Gebremeskel
//

#include <stdint.h>
#include <stdbool.h>
#include "wait.h"
#include "clock.h"
#include "tm4c123gh6pm.h"

void wait5Seconds(void)
{

    __asm("x: .field   10000001");              //
    __asm("            LDR R1, x");             // 1 clock
    __asm("WMS_LOOP1:  SUB  R1, #1");           // x clocks
    __asm("            CBZ  R1, WMS_DONE1");    // x - 1 loop
    __asm("            NOP");                   // x - 1 loop
    __asm("            NOP");                   // x - 1 loop
    __asm("            NOP");                   // x - 1 loop
    __asm("            NOP");                   // x - 1 loop
    __asm("            NOP");                   // x - 1 loop
    __asm("            NOP");                   // x - 1 loop
    __asm("            NOP");                   // x - 1 loop
    __asm("            NOP");                   // x - 1 loop
    __asm("            NOP");                   // x - 1 loop
    __asm("            NOP");                   // x - 1 loop
    __asm("            NOP");                   // x - 1 loop
    __asm("            NOP");                   // x - 1 loop
    __asm("            NOP");                   // x - 1 loop
    __asm("            NOP");                   // x - 1 loop
    __asm("            NOP");                   // x - 1 loop
    __asm("            NOP");                   // x - 1 loop
    __asm("           B WMS_LOOP1");            // x - 2  loop
    __asm("WMS_DONE1:      ");
}


int main(void)
{
    initSystemClockTo40Mhz();

    while(true)
    {
        wait5Seconds();
    }
}
