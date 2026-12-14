//
// Created by mitch on 12/3/2026.
//

#ifndef STM32_MOTION_FLUID_CONTROLLER_RCC_H
#define STM32_MOTION_FLUID_CONTROLLER_RCC_H
#include <stdint.h>

//typedef lets us just type RCC instead of struct RCC
typedef struct {
    volatile uint32_t CR,
    PLLCFGR,
    CFGR,
    CIR,
    AHB1RSTR,
    AHB2RSTR,
    RES0,
    RES1,
    APB1RSTR,
    APB2RSTR,
    RES2,
    RES3,
    AHB1ENR,
    AHB2ENR,
    RES4,
    RES5,
    APB1ENR,
    APB2ENR;
} RCC;
//use a macro to access. a variable is not needed since the address will never change
#define RCC1 ((RCC*) 0x40023800)
//telling C: "there exists a struct RCC at this location, rather than a void"






#endif //STM32_MOTION_FLUID_CONTROLLER_RCC_H
