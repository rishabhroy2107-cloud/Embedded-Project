/*
 * stm32f446xx_gpio_driver.c
 *
 *  Created on: Oct 15, 2026
 *      Author: Dell
 */


#include "stm32f446xx_gpio_driver.h"
/*
 * stm32f446xx_gpio_driver.h
 *
 *  Created on: Oct 15, 2026
 *      Author: Dell
 */



#include "stm32f446xx.h"
/*********************************************************************
 * @fn      		  - GPIO_PeriClockControl
 *
 * @brief             - This function enables or disables peripheral clock for the given GPIO port
 *
 * @param[in]         - base address of the gpio peripheral
 * @param[in]         - ENABLE or DISABLE macros
 * @param[in]         -
 *
 * @return            -  none
 *
 * @Note              -  none

 */

void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx, uint8_t EnorDi)
{
    if(EnorDi == ENABLE){
        if(pGPIOx == GPIOA){
            GPIOA_PCLK_EN();
        }elseif(pGPIOx == GPIOB)
        {
            GPIOB_PCLK_EN();
        }elseif(pGPIOx == GPIOC)
        {
            GPIOC_PCLK_EN();
        }elseif(pGPIOx == GPIOD)
        {
            GPIOD_PCLK_EN();
        }elseif(pGPIOx == GPIOE)
        {
            GPIOE_PCLK_EN();
        }elseif(pGPIOx == GPIOF)
        {
            GPIOF_PCLK_EN();
        }elseif(pGPIOx == GPIOG)
        {
            GPIOG_PCLK_EN();
        }elseif(pGPIOx == GPIOH)
        {
            GPIOH_PCLK_EN();
        }
    }
    else{
        if(*pGPIOx == GPIOA){
            GPIOA_PCLK_DI();
        }elseif(pGPIOx == GPIOB)
        {
            GPIOB_PCLK_DI();
        }elseif(pGPIOx == GPIOC)
        {
            GPIOC_PCLK_DI();
        }elseif(pGPIOx == GPIOD)
        {
            GPIOD_PCLK_DI();
        }elseif(pGPIOx == GPIOE)
        {
            GPIOE_PCLK_DI();
        }elseif(pGPIOx == GPIOF)
        {
            GPIOF_PCLK_DI();
        }elseif(pGPIOx == GPIOG)
        {
            GPIOG_PCLK_DI();
        }elseif(pGPIOx == GPIOH)
        {
            GPIOH_PCLK_DI();
        }
    }

}

/*********************************************************************
 * @fn      		  - GPIO_Init
 *
 * @brief             - This function initializes all the GPIO
 *
 * @param[in]         - address of the gpio_handler 
 * @param[in]         - 
 * @param[in]         -
 *
 * @return            -  none
 *
 * @Note              -  none

 */
void GPIO_Init(GPIO_Handle_t *pGPIOHandle)
{
    //CONFIGURE MODE OF GPIO PIN
    uint32_t temp;
    if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode <= GPIO_MODE_ANALOG)
    {
        temp = (pGPIOHandle->GPIO_PinConfig.GPIO_PinMode << (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber ));
        pGPIOHandle->pGPIOx->MODER &= ~(3 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber)
        pGPIOHandle->pGPIOx->MODER |= temp;
    }else{


    }
    
    temp = 0;
    //CONFIGURE SPEED
    
    temp = (pGPIOHandle -> GPIO_PinConfig.GPIO_PinSpeed << (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber ));
    pGPIOHandle->pGPIOx->OSPEEDER &= ~(3 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber)
    pGPIOHandle->pGPIOx->OSPEEDER |= temp;
    
    temp =0;
    //CONFIGURE THE PUPD SETTINGS
    temp = (pGPIOHandle->GPIO_PinConfig.GPIO_PinPuPdControl << (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber ));
    pGPIOHandle->pGPIOx->PUPDR &= ~(3 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber)
    pGPIOHandle->pGPIOx-> PUPDR |= temp;

    temp = 0;
    //CONFIGURE THE OUTPUTTYPE
    temp = (pGPIOHandle->GPIO_PinConfig.GPIO_PinOPType << (1 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
    pGPIOHandle->pGPIOx->OTYPER &= ~(3 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber)
    pGPIOHandle->pGPIOx-> OTYPER |= temp;

    temp = 0;
    //CONFIGURE THE ALT FUNCTIONALITY
    if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_ALTFN){

        uint32_t temp1, temp2;
        temp1 = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber / 8;
        temp2 = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber % 8;
        pGPIOHandle -> pGPIOx -> AFR[temp1] &= ~(0xF << (4*temp2));
        pGPIOHandle -> pGPIOx -> AFR[temp1] |= pGPIOHandle->GPIO_PinConfig.GPIO_PinAltFunMode << (4 * temp2);
    }

}

void GPIO_DeInit(GPIO_RegDef_t *pGPIOx)
{
        if(*pGPIOx == GPIOA){
            GPIOA_REG_RESET();
        }elseif(pGPIOx == GPIOB)
        {
            GPIOB_REG_RESET();
        }elseif(pGPIOx == GPIOC)
        {
            GPIOC_REG_RESET();
        }elseif(pGPIOx == GPIOD)
        {
            GPIOD_REG_RESET();
        }elseif(pGPIOx == GPIOE)
        {
            GPIOE_REG_RESET();
        }elseif(pGPIOx == GPIOF)
        {
            GPIOF_REG_RESET();
        }elseif(pGPIOx == GPIOG)
        {
            GPIOG_REG_RESET();
        }elseif(pGPIOx == GPIOH)
        {
            GPIOH_REG_RESET();
        }

}

uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber)
{
    uint8_t value;
    value = (pGPIOx -> IDR >> PinNumber) & 0x00000001 ;
    return value;
}

uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx)
{
    uint16_t value;
    value = uint16_t((pGPIOx -> IDR)); 
    return value;

}

void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber, uint8_t value)
{
    if(value == GPIO_PIN_SET)
    {
        pGPIOx -> ODR |= ( 1 << PinNumber );
    }elseif(value == GPIO_PIN_RESET)
    {
        pGPIOx -> ODR &= ~(1 << PinNumber);
    }

}

void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx, uint16_t value)
{
    pGPIO -> ODR = value;

}


void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber)
{
    pGPIOx -> ODR ^= 1<< PinNUmer;

}

void GPIO_IRQConfig(uint8_t IRQNumber, uint8_t IRQPriority, uint8_t EnorDi)
{

}

void GPIO_IRQHandling(uint8_t PinNumber)
{

}
