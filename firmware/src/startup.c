// Copyright (c) 2022 Cesanta Software Limited
// All rights reserved

// Startup code
__attribute__((naked, noreturn)) void _reset(void) {
    //enable fpu
    *(volatile unsigned long *)0xE000ED88 |= (0xFUL << 20);
    __asm volatile ("dsb");
    __asm volatile ("isb");

    // Initialise memory
    extern long _sbss, _ebss, _sdata, _edata, _sidata;
    for (long *dst = &_sbss; dst < &_ebss; dst++) *dst = 0;
    for (long *dst = &_sdata, *src = &_sidata; dst < &_edata;) *dst++ = *src++;

    // Call main()
    extern void main(void);
    main();
    for (;;) (void) 0;  // Infinite loop
}

extern void SysTick_Handler(void);  // Defined in scheduler.h
extern void _estack(void);          // Defined in link.ld
//extern void TIM2_Handler(void);     //defined in main.c
extern void EXTI1_IRQHandler(void);
extern void EXTI0_IRQHandler(void);


// 16 standard and 91 STM32-specific handlers
__attribute__((section(".vectors"))) void (*const tab[16 + 85])(void) = {
    [0] = _estack,
    [1] = _reset,
    [22] = EXTI0_IRQHandler,
    [23] = EXTI1_IRQHandler
};