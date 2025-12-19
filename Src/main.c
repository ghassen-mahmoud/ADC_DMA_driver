#include "stm32f446xx.h"

volatile uint16_t adc_value = 0;

void GPIO_Init_LED(void);
void ADC1_DMA_Init(void);

int main(void)
{
    GPIO_Init_LED();
    ADC1_DMA_Init();

    uint16_t seuil = 2000;

    while (1)
    {
        if (adc_value < seuil)
            GPIOA->ODR |= (1 << 7);   // LED ON
        else
            GPIOA->ODR &= ~(1 << 7);  // LED OFF
    }
}

/* -------------------- GPIO PA7 OUTPUT -------------------- */
void GPIO_Init_LED(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;

    GPIOA->MODER &= ~(3 << (7 * 2));
    GPIOA->MODER |=  (1 << (7 * 2)); // PA7 en output
}

/* ------------------- ADC1 + DMA2 STREAM0 ------------------ */
void ADC1_DMA_Init(void)
{
    /* Horloges */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;   // PA0
    RCC->APB2ENR |= RCC_APB2ENR_ADC1EN;    // ADC1
    RCC->AHB1ENR |= RCC_AHB1ENR_DMA2EN;    // DMA2

    /* PA0 analog */
    GPIOA->MODER |= (3 << (0 * 2));

    /* ---------- DMA2 Stream0 Channel0 ---------- */
    DMA2_Stream0->CR &= ~DMA_SxCR_EN;

    /* Channel 0 */
    DMA2_Stream0->CR &= ~DMA_SxCR_CHSEL;

    /* Peripheral-to-memory, 16 bits */
    DMA2_Stream0->CR |= DMA_SxCR_PSIZE_0;   // 16 bits
    DMA2_Stream0->CR |= DMA_SxCR_MSIZE_0;   // 16 bits

    /* Mode circular */
    DMA2_Stream0->CR |= DMA_SxCR_CIRC;

    /* Increment memory */
    DMA2_Stream0->CR |= DMA_SxCR_MINC;

    /* Périphérique = ADC1->DR */
    DMA2_Stream0->PAR = (uint32_t)&ADC1->DR;

    /* Mémoire = adc_value */
    DMA2_Stream0->M0AR = (uint32_t)&adc_value;

    /* Nombre de transferts = 1 */
    DMA2_Stream0->NDTR = 1;

    /* Activer DMA */
    DMA2_Stream0->CR |= DMA_SxCR_EN;

    /* ---------------- ADC1 ----------------- */
    ADC1->CR2 = 0;
    ADC1->SQR1 = 0;              // 1 conversion
    ADC1->SQR3 = 0;              // canal 0

    /* Activer DMA + demandes continues */
    ADC1->CR2 |= ADC_CR2_DMA;
    ADC1->CR2 |= ADC_CR2_DDS;

    /* Activer ADC */
    ADC1->CR2 |= ADC_CR2_ADON;

    /* Lancer conversion continue */
    ADC1->CR2 |= ADC_CR2_CONT;      // mode continu
    ADC1->CR2 |= ADC_CR2_SWSTART;   // démarrer
}
