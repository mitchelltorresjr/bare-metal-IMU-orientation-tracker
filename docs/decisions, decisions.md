# SELECTED USART2
## Alternatives considered: USART1, USART6
### Reason: Ease of Use
Typically, you would need to use a usb to uart adapter and wire the connection between the tx and the rx pins manually through the
pins on the stm32. USART2, however, uses st-link (a seperate mcu) in place of that adapter and handles all the wiring internally making it easy to use. It provides no other advantages over the other options

# SELECTED SPI1
## Alternatives considered: SPI2, SPI3
### Reason: Accessible pins
The pins that correspond to the arduino headers are easy to access and route to SPI1's functions using GPIOAF. I also wanted to minimize the 
amount of GPIO banks I need to use to save time, and keeping the SPI within PA0 - PA16 was perfectly reasonable here.

# SELECTED TIM2
## Alternatives considered : TIM1,3-x
### Reason: 32 bit timer
Using a 32 bit timer makes it so we need not worry about accounting for a wraparound since it takes much longer to overflow compared to a 16 bit timer.

# General Method for Problem Solving
Whenever you work with a new peripheral, ask:
1. What clock does it need?
2. What physical connections does it require?
3. What operating configuration does it need?
4. What enables its functionality?
5. How do I send/receive data?
6. How do I know an operation has completed?