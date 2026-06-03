#include "stm32f103xb.h"

#define pinInterrupt 3
#define led 2

int main(void) {
    // 1. Habilitar reloj para GPIOA, GPIOB y AFIO
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;   
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;   
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN;   

    // 2. Configurar I/O
    GPIOA->CRL &= ~(1 << (pinInterrupt * 4))  & ~(1 << (pinInterrupt * 4)+1)
               &  ~(1 << (pinInterrupt * 4)+2)& ~(1 << (pinInterrupt * 4)+3);   
    GPIOA->CRL |=  (1 << (pinInterrupt * 4+2));   // CNF3 = 01 , MODE3 = 00

    GPIOB->CRL &= ~(1 << (led * 4))  & ~(1 << (led * 4)+1)
               &  ~(1 << (led * 4)+2)& ~(1 << (led * 4)+3);   
    GPIOB->CRL |=  (1 << (led * 4));   // CNF2 = 00 , MODE2 = 01


    // 3. Configurar EXTI3 para usar PA3 - A EXTI3 lo asocio con PA3
    
    /* EXTICR[n]
     n = 0:EXTICR1 - 1:EXTICR2 - 2:EXTICR3 - 3:EXTICR4
    */

    AFIO->EXTICR[0] &= ~(0xF << (3 * 4)); // EXTICR[0] controla EXTI0–3, y PA = 0000
   
    /* PARA USAR PINES DEL 4 EN ADELANTE USAR ESTA LÍNEA DE CÓDIGO
    
    AFIO->EXTICR[n] &= ~(0xF << (n%4 * 4)); -> Pongo todo en 0
    AFIO->EXTICR[n] |=  (bitsPuerto << (n%4 * 4)); 

    Donde bitsPuerto va a ser: 0x0 PA - 0x1 PB - 0x2 PC - 0x3 PD - 0x4 PE - 0x5 PF - 0x6 PG 

    */


    // 4. Configurar interrupción por flanco de subida
    EXTI->IMR  |= (1 << 3);   // No enmascarar EXTI3 (dejar que EXTI3 sea interrupción)
    EXTI->RTSR |= (1 << 3);   // Habilitar flanco de subida
    EXTI->FTSR &= ~(1 << 3);  // Deshabilitar flanco de bajada

    // 5. Habilitar interrupción EXTI3 en NVIC
    NVIC_EnableIRQ(EXTI3_IRQn);
    NVIC_SetPriority(EXTI3_IRQn, 1);  // Prioridad baja (0 = más alta)
    
    while (1) {

    }
    return 0;
}

// 6. ISR para EXTI3
void EXTI3_IRQHandler(void) {
    if (EXTI->PR & (1 << 3)) {    // Pregunto por bandera
        GPIOB->BSRR = (1 << 2);   // Encender LED en PB2
        EXTI->PR |= (1 << 3);     // Limpiar bandera de EXTI3
    }
}