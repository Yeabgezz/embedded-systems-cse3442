//Yeabsra Gebremeskel
//


//-----------------------------------------------------------------------------
// Hardware Target
//-----------------------------------------------------------------------------

// Target Platform: EK-TM4C123GXL Evaluation Board
// Target uC:       TM4C123GH6PM
// System Clock:    40 MHz

// Hardware configuration:
// Red LED:
//   PF1 drives an NPN transistor that powers the red LED
// Green LED:
//   PF3 drives an NPN transistor that powers the green LED
// Pushbutton:
//   SW1 pulls pin PF4 low (internal pull-up is used)

//-----------------------------------------------------------------------------
// Device includes, defines, and assembler directives
//-----------------------------------------------------------------------------

#include <stdint.h>
#include <stdbool.h>
#include "clock.h"
#include "wait.h"
#include "tm4c123gh6pm.h"

// Bitband aliases
#define RED_LED         (*((volatile uint32_t *)(0x42000000 + (0x400073FC-0x40000000)*32 + 0*4)))   // port D
#define YELLOW_LED      (*((volatile uint32_t *)(0x42000000 + (0x400073FC-0x40000000)*32 + 1*4)))   // port D
#define BLUE_LED        (*((volatile uint32_t *)(0x42000000 + (0x400073FC-0x40000000)*32 + 2*4)))   // port D
#define GREEN_LED       (*((volatile uint32_t *)(0x42000000 + (0x400073FC-0x40000000)*32 + 3*4)))   // port D


#define PUSH_BUTTON0    (*((volatile uint32_t *)(0x42000000 + (0x400053FC-0x40000000)*32 + 0*4)))     //port B
#define PUSH_BUTTON1    (*((volatile uint32_t *)(0x42000000 + (0x400053FC-0x40000000)*32 + 1*4)))   // port B

// PortF masks
#define RED_LED_MASK 1          //mask = LED ^ 2 = 0 ^ 2 = 1
#define YELLOW_LED_MASK 2       //mask = LED ^ 2 = 1 ^ 2 = 2
#define BLUE_LED_MASK 4         //mask = LED ^ 2 = 2 ^ 2 = 4
#define GREEN_LED_MASK 8        //mask = LED ^ 2 = 3 ^ 2 = 8

#define PUSH_BUTTON_MASK0 1     //mask = LED ^ 2 = 0 ^ 2 = 1
#define PUSH_BUTTON_MASK1 2     //mask = LED ^ 2 = 1 ^ 2 = 2

//-----------------------------------------------------------------------------
// Subroutines
//-----------------------------------------------------------------------------

// Blocking function that returns only when SW1 is pressed
void waitPb0Press(void)
{
    while(PUSH_BUTTON0);

}

// Blocking function that returns only when SW2 is pressed
void waitPb1Press(void)
{
    while(!PUSH_BUTTON1);

}

// Initialize Hardware
void initHw(void)
{
    // Initialize system clock to 40 MHz
    initSystemClockTo40Mhz();

    // Enable clocks
    SYSCTL_RCGCGPIO_R |= SYSCTL_RCGCGPIO_R1 | SYSCTL_RCGCGPIO_R3; // R1 for port B and R3 for port D, Ro = port A, R1 = B ......
    _delay_cycles(3);

    // Configure LED and pushbutton pins
    GPIO_PORTD_DIR_R |= GREEN_LED_MASK | RED_LED_MASK | BLUE_LED_MASK | YELLOW_LED_MASK;   // bits 1 and 3 are outputs, other pins are inputs
    GPIO_PORTD_DR2R_R |= GREEN_LED_MASK | RED_LED_MASK| BLUE_LED_MASK | YELLOW_LED_MASK;                                   // set drive strength to 2mA (not needed since default configuration -- for clarity)


    GPIO_PORTB_PUR_R |= PUSH_BUTTON_MASK0;                                               // enable internal pull-up for push button
    GPIO_PORTB_PDR_R |= PUSH_BUTTON_MASK1;                                               // enable internal pull-down for push button


    GPIO_PORTB_DEN_R |= PUSH_BUTTON_MASK0 | PUSH_BUTTON_MASK1;                           //enable the port
    GPIO_PORTD_DEN_R |= GREEN_LED_MASK | RED_LED_MASK | BLUE_LED_MASK | YELLOW_LED_MASK; // enable LEDs and pushbuttons


}

//-----------------------------------------------------------------------------
// Main
//-----------------------------------------------------------------------------

int main(void)
{
    // Initialize hardware
    initHw();

    // Turn off all LED
    GREEN_LED = 0;
    BLUE_LED = 0;
    RED_LED = 0;
    YELLOW_LED = 1;  // because active low

    //Turn on RED LED
    RED_LED = 1;

    // Wait for PB press
    waitPb1Press();

    // Turn off red LED, turn on green LED
    RED_LED = 0;
    GREEN_LED = 1;

    //Wait for 1sec
    waitMicrosecond(1000000);  // 1sec = 1000000ms

    //Enable BLUE LED
    BLUE_LED = 1;

    // Wait for PB press
    waitPb0Press();

    //Wait for 500 microsecond
    waitMicrosecond(500);

    //Toggle the yellow LED
    while(true)
    {
        YELLOW_LED ^= 1;
        waitMicrosecond(500000);   //Goto yellow LED will continuously flash
    }
}
