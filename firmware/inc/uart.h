//
// Created by mitch on 12/3/2026.
//

#ifndef STM32_MOTION_FLUID_CONTROLLER_UART_H
#define STM32_MOTION_FLUID_CONTROLLER_UART_H
#include <stdint.h>
#include <stddef.h>


/* lesson learned:
you MUST declare these volatile, or else the compiler will assume their values cannot change
during while loops with empty bodies outside of the standard flow of the program and therefore optimize the whole loop away.
*/

typedef struct{
    volatile uint32_t SR,
    DR,
    BRR,
    CR1,
    CR2,
    CR3,
    GTPR;
} USART;

#define UART2 ((USART*) 0x40004400)

//we want this accessed outside of uart.h and .c, so we do not declare it static
void UART_init();


void UART_write(uint8_t data);

uint32_t UART_read();

void UART_write_buf(uint8_t *ptr, size_t len);



#endif //STM32_MOTION_FLUID_CONTROLLER_UART_H
