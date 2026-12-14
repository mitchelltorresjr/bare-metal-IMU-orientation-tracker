//
// Created by mitch on 12/3/2026.
//

#include "../inc/uart.h"
#include "../inc/rcc.h"
#include "../inc/util.h"
#include "../inc/gpio.h"
#include <stddef.h>

void UART_init() {
    RCC1->APB1ENR |= BIT(17);



    gpioA_MODER_state(2, GPIO_MODE_ALTERNATE);
    gpioA_AF(2, 7);

    gpioA_MODER_state(3, GPIO_MODE_ALTERNATE);
    gpioA_AF(3, 7);

    /*
    1. Enable the USART by writing the UE bit in USART_CR1 register to 1.
    2. Program the M bit in USART_CR1 to define the word length.
    3. Program the number of stop bits in USART_CR2.
    4. Select DMA enable (DMAR) in USART_CR3 if multibuffer communication is to take
    place. Configure the DMA register as explained in multibuffer communication. STEP 3
    5. Select the desired baud rate using the baud rate register USART_BRR
    6. Set the RE bit USART_CR1. This enables the receiver which begins searching for a
    start bit. */

    UART2->CR1 |= BIT(13);
    // Word length at 8 by default
    // Stop bits configured at 1 by default

    /* BR calculation
    f_ck/(16*BR)
    16MHz/(16*115200)
    =8.68056

    8

    0.68056 * 16 = 11

    BRR = (8 * 16) + 11

    BRR = 139 = 0x8B
    */

    UART2->BRR = 0x8B;
    UART2->CR1 |= BIT(2);
    UART2->CR1 |= BIT(3);



}

void UART_write(uint8_t data) {
    while (!(UART2->SR & BIT(7))){}
    UART2->DR = data;
}

uint32_t UART_read() {
    while (!(UART2->SR & BIT(5))){}
        return UART2->DR;
}

void UART_write_buf(uint8_t *ptr, size_t len) {
for (size_t i = 0; i < len; i++) {
    UART_write(ptr[i]);
}

}
