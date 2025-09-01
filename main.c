#include <stdint.h>
#define SYSCTL_RCGCGPIO_R   (*((volatile uint32_t *)0x400FE608)) // Run mode clock gating
#define SYSCTL_PRGPIO_R     (*((volatile uint32_t *)0x400FEA08)) // Peripheral ready status
#define GPIO_PORTF_LOCK_R   (*((volatile uint32_t *)0x40025520)) // Lock register
#define GPIO_PORTF_CR_R     (*((volatile uint32_t *)0x40025524)) // Commit register
#define GPIO_PORTF_DIR_R    (*((volatile uint32_t *)0x40025400)) // Direction
#define GPIO_PORTF_DEN_R    (*((volatile uint32_t *)0x4002551C)) // Digital enable
#define GPIO_PORTF_PUR_R    (*((volatile uint32_t *)0x40025510)) // Pull-up
#define GPIO_PORTF_DATA_R   (*((volatile uint32_t *)0x400253FC)) // Data register
#define RED_LED   (1 << 1)  // PF1
#define SW1       (1 << 4)  // PF4
#define PORTF_CLK 0x20       // Port F clock mask
#define LOCK_KEY 0x4C4F434B // Unlock key for GPIO
int main(void)
{
    // Enable clock for Port F
    SYSCTL_RCGCGPIO_R |= PORTF_CLK;
    while ((SYSCTL_PRGPIO_R & PORTF_CLK) == 0); // Wait for clock

    // Unlock and commit changes to PF4 (SW1)
    GPIO_PORTF_LOCK_R = LOCK_KEY;
    GPIO_PORTF_CR_R |= (RED_LED | SW1);

    //Set directions: PF1 = output (LED), PF4 = input (SW1)
    GPIO_PORTF_DIR_R |= RED_LED;
    GPIO_PORTF_DIR_R &= ~SW1;

    GPIO_PORTF_DEN_R |= (RED_LED | SW1); //Enable digital function for PF1 & PF4

    GPIO_PORTF_PUR_R |= SW1; //Enable internal pull-up for SW1

    //Infinite loop to control LED based on switch
    while (1) {
        if ((GPIO_PORTF_DATA_R & SW1) == 0) { // Switch pressed (active-low)
            GPIO_PORTF_DATA_R |= RED_LED;     // Turn ON red LED
        } else {
            GPIO_PORTF_DATA_R &= ~RED_LED;    // Turn OFF red LED
        }
    }
}
