#ifndef _HWP_SDS43_REVB_H5_H_
#define _HWP_SDS43_REVB_H5_H_

#define	STM32H563XX     	    (1)
#include "stm32h5xx_hal.h"   
#include "stm32h5xx_ll_utils.h"
#include "Compatible_API_hal.h"

#define	ENABLE_AUTO_VEF_CALIB	(0)
#define PLATFORM_STM32			(1)

/*==============================================================================
*                                 TIMER
*   NOTE: Network Scan API use timers: 1, 3, 4
*=============================================================================*/
#define TIMER_FREE_CLK_ENABLE()                         __HAL_RCC_TIM2_CLK_ENABLE()
#define TIMER_FREE_BASE                                 (TIM2)
#define TIMER_FREE_INT                                 	(TIM2_IRQn)

#define TIMER_KB_CLK_ENABLE()                           __HAL_RCC_TIM6_CLK_ENABLE()
#define TIMER_KB_BASE                                   (TIM6)
#define TIMER_KB_INT                                 	(TIM6_IRQn)

/*==============================================================================
*                                 LEDs
*=============================================================================*/
#define LED_RED_CLK_ENABLE()            __HAL_RCC_GPIOF_CLK_ENABLE()
#define LED_RED_CLK_DISABLE()           __HAL_RCC_GPIOF_CLK_DISBLE()
#define RED_LED_PIN                       (GPIO_PIN_14)
#define RED_LED_PORT                      (GPIOF)
#define RED_LED_RCC                        RCC_AHB1Periph_GPIOF

#define LED_YELLOW_CLK_ENABLE()            __HAL_RCC_GPIOG_CLK_ENABLE()
#define LED_YELLOW_CLK_DISABLE()           __HAL_RCC_GPIOG_CLK_DISBLE()
#define YELLOW_LED_PIN                    (GPIO_PIN_13)
#define YELLOW_LED_PORT                   (GPIOG)
#define YELLOW_LED_RCC                    RCC_AHB1Periph_GPIOG

#define LED_GREEN_CLK_ENABLE()            __HAL_RCC_GPIOG_CLK_ENABLE()
#define LED_GREEN_CLK_DISABLE()           __HAL_RCC_GPIOG_CLK_DISBLE()
#define GREEN_LED_PIN                     (GPIO_PIN_12)
#define GREEN_LED_PORT                    (GPIOG)
#define GREEN_LED_RCC                      RCC_AHB1Periph_GPIOG

#define LED_AHB1PH_RCC  (RED_LED_RCC|YELLOW_LED_RCC|GREEN_LED_RCC)

/*==============================================================================
*                                 EMMC
*=============================================================================*/
#define EMMC_RST_PIN                          (GPIO_PIN_8)
#define EMMC_RST_PORT                         (GPIOA)
#define EMMC_RST_GPIO_CLK_ENABLE()            __HAL_RCC_GPIOA_CLK_ENABLE()

/*==============================================================================
*                                 BUZZER
*=============================================================================*/
#define BUZZER_PIN                          (GPIO_PIN_13)
#define BUZZER_PORT                         (GPIOF)
#define BUZZER_RCC_AHB1_PERIPH_GPIO_PORT	(RCC_AHB1Periph_GPIOF)
#define BUZZER_GPIO_CLK_ENABLE()            __HAL_RCC_GPIOF_CLK_ENABLE()
#define BUZZER_GPIO_CLK_DISABLE()           __HAL_RCC_GPIOF_CLK_DISBLE()


/*==============================================================================
*                                 KEYPAD
*=============================================================================*/
#define USING_SOFT_KEY_SUPPORT                  (1)
#define ENALBE_GROUP_KEY3_BUTTONS               (1)

#define HOME_KEY_PIN                            (GPIO_PIN_0)
#define HOMEButton_EXTI_Line                    (EXTI_LINE_0)

#define SYSTEM_KEY_PIN                          (HOME_KEY_PIN)
#define FF_KEY_PIN                              (HOME_KEY_PIN)

#define KEY1_ALL_PORT                           (GPIOG)
#define KEY1_ALL_PIN                            (HOME_KEY_PIN)
#define ENABLE_KEY1_CLOCK()                     __HAL_RCC_GPIOG_CLK_ENABLE()

#define KEY1_ENABLE_IRQ()                       do {\
                                                    HAL_NVIC_SetPriority(EXTI0_IRQn, 2, 0);\
                                                        HAL_NVIC_EnableIRQ(EXTI0_IRQn);\
                                                } while(0)
                                                    
#define KEY1_DISABLE_IRQ()                       do {\
                                                    HAL_NVIC_DisableIRQ(EXTI0_IRQn);\
                                                } while(0) 

#define RETURN_KEY_PIN                          (GPIO_PIN_1)
#define RETURNButton_EXTI_Line                  (EXTI_LINE_1)

#define OK_KEY_PIN                              (GPIO_PIN_2)
#define OKButton_EXTI_Line                      (EXTI_LINE_2)

#define UP_KEY_PIN                              (GPIO_PIN_5)
#define UPButton_EXTI_Line                      (EXTI_LINE_5)

#define DOWN_KEY_PIN                            (GPIO_PIN_4)
#define DOWNButton_EXTI_Line                    (EXTI_LINE_4)

#define LINK_KEY_PIN                            (GPIO_PIN_6)
#define LINKButton_EXTI_Line                    (EXTI_LINE_6)

#define RIGHT_KEY_PIN                           (GPIO_PIN_15)
#define RIGHTButton_EXTI_Line                   (EXTI_LINE_15)

#define KEY2_ALL_PORT                           (GPIOF)
#define KEY2_ALL_PIN                            (RIGHT_KEY_PIN|UP_KEY_PIN|DOWN_KEY_PIN|LINK_KEY_PIN|OK_KEY_PIN|RETURN_KEY_PIN)
#define ENABLE_KEY2_CLOCK()                     __HAL_RCC_GPIOF_CLK_ENABLE()

#define KEY2_ENABLE_IRQ()                       do {\
                                                    HAL_NVIC_SetPriority(EXTI1_IRQn, 2, 0);\
                                                        HAL_NVIC_EnableIRQ(EXTI1_IRQn);\
                                                            HAL_NVIC_SetPriority(EXTI2_IRQn, 2, 0);\
                                                                HAL_NVIC_EnableIRQ(EXTI2_IRQn);\
                                                                    HAL_NVIC_SetPriority(EXTI4_IRQn, 2, 0);\
                                                                        HAL_NVIC_EnableIRQ(EXTI4_IRQn);\
                                                                            HAL_NVIC_SetPriority(EXTI5_IRQn, 2, 0);\
                                                                                HAL_NVIC_EnableIRQ(EXTI5_IRQn);\
                                                                                    HAL_NVIC_SetPriority(EXTI6_IRQn, 2, 0);\
                                                                                        HAL_NVIC_EnableIRQ(EXTI6_IRQn);\
                                                                                            HAL_NVIC_SetPriority(EXTI15_IRQn, 2, 0);\
                                                                                                HAL_NVIC_EnableIRQ(EXTI15_IRQn);\
                                                } while(0)   
                                                    
#define KEY2_DISABLE_IRQ()                       do {\
                                                        HAL_NVIC_DisableIRQ(EXTI1_IRQn);\
                                                                HAL_NVIC_DisableIRQ(EXTI2_IRQn);\
                                                                        HAL_NVIC_DisableIRQ(EXTI4_IRQn);\
                                                                                HAL_NVIC_DisableIRQ(EXTI5_IRQn);\
                                                                                    HAL_NVIC_DisableIRQ(EXTI6_IRQn);\
                                                                                        HAL_NVIC_DisableIRQ(EXTI15_IRQn);\
                                                } while(0) 
                                                    
#define LEFT_KEY_PIN                           (GPIO_PIN_13)
#define LEFTButton_EXTI_Line                   (EXTI_LINE_13)

#define KEY3_ALL_PORT                           (GPIOD)
#define KEY3_ALL_PIN                            (LEFT_KEY_PIN)
#define ENABLE_KEY3_CLOCK()                     __HAL_RCC_GPIOD_CLK_ENABLE()

#define KEY3_ENABLE_IRQ()                       do {\
                                                    HAL_NVIC_SetPriority(EXTI13_IRQn, 2, 0);\
                                                        HAL_NVIC_EnableIRQ(EXTI13_IRQn);\
                                                } while(0)
                                                    
#define KEY3_DISABLE_IRQ()                       do {\
                                                    HAL_NVIC_DisableIRQ(EXTI13_IRQn);\
                                                } while(0) 

#if USING_SOFT_KEY_SUPPORT
#define SOFT_KEY_1_PIN                          LEFT_KEY_PIN
#define SOFT_KEY_2_PIN                          RIGHT_KEY_PIN
#define Soft1_Button_EXTI_Line                  LEFTButton_EXTI_Line
#define Soft2_Button_EXTI_Line                  RIGHTButton_EXTI_Line
#endif

/*==============================================================================
*                                 CABLE ID - POWER
*=============================================================================*/
/*Unremoveable cable*/
#define     HW_USING_FIXED_GENERIC_CABLE        0
#define     HW_USE_DIFF_PIN_PORT_CABLE_ID       0

#if HW_USING_FIXED_GENERIC_CABLE

#else
#define CABLEID0_PIN                            (GPIO_PIN_1)
#define CABLEID0_PORT                           (GPIOG)

#define CABLEID1_PIN                            (GPIO_PIN_4)
#define CABLEID1_PORT                           (GPIOG)

#define CABLEID2_PIN                            (GPIO_PIN_5)
#define CABLEID2_PORT                           (GPIOG)

#define CABLEID3_PIN                            (GPIO_PIN_7)
#define CABLEID3_PORT                           (GPIOG)

#define CABLEID4_PIN                            (GPIO_PIN_11)
#define CABLEID4_PORT                           (GPIOG)

#endif /* end of #if HW_USING_FIXED_GENERIC_CABLE */

/* PowerEN - power enable pin */
#define POWER_ENABLE_PIN                        (GPIO_PIN_12)
#define POWER_ENABLE_PORT                       (GPIOF) 
#define POWER_ENABLE_GPIO_CLK_ENABLE()          __HAL_RCC_GPIOF_CLK_ENABLE()
                                                                              
#define VTOADCVAL(v)                            ((uint32)(((v)*(40950/99))))        //12bits data
                                                    
/* VbatDiv - V-Battery ADC --> measure battery voltage (from VbatMonitor)*/

#define VBATTERY_PIN                            (GPIO_PIN_5)
#define VBATTERY_PORT                           (GPIOC)
#define	VBATTERY_ADC_PH				            (ADC1)
#define VBATTERY_ADC_CHANNEL                    (ADC_CHANNEL_8)
#define VBATTERY_ADC_IRQ                        (ADC1_IRQn)     
#define VBATTERY_ADC_CLK_ENABLE()               __HAL_RCC_GPIOC_CLK_ENABLE()

#define PERIPHERAL_POWER_ENABLE_PIN             (GPIO_PIN_6)
#define PERIPHERAL_POWER_ENABLE_PORT            (GPIOG)
#define PERIPHERAL_POWER_GPIO_CLK_ENABLE()      __HAL_RCC_GPIOG_CLK_ENABLE()

//#define MCU_WKUP_PIN                  (GPIO_Pin_1)
//#define MCU_WKUP_PORT                 (GPIOC)
//
///* VecuMonitor - just used to check whether V-ECU from vehicle is available*/
////#define VECU_PIN                          (GPIO_Pin_14)
////#define VECU_PORT                         (GPIOC)
////#define VECU_EXTI_LINE                     EXTI_Line14
////#define VECU_EXTI_PORT_SRC                  (EXTI_PortSourceGPIOC)
////#define VECU_EXTI_PIN_SRC                   (GPIO_PinSource14)
//
                                                    
/*VECU ADC - VECU_AD --> measure VECU voltage (from VBAT)*/
#define VECU_BATTERY_PIN                        (GPIO_PIN_4)
#define VECU_BATTERY_PORT                       (GPIOA)
#define	VECU_BATTERY_ADC_PH		                (ADC1)
#define VECU_BATTERY_ADC_CHANNEL                (ADC_CHANNEL_18)
#define VECU_BATTERY_ADC_IRQ                    (ADC1_IRQn)     
#define VECU_BATTERY_ADC_CLK_ENABLE()           __HAL_RCC_GPIOA_CLK_ENABLE()

extern float VADCRefCalib;                                                         
#if ENABLE_AUTO_VEF_CALIB
#define VECU_ADC_VREF                           (3.3f)
#else
#define VECU_ADC_VREF                           (3.0f)
#endif

#define VECU_ADC_VREF_CALIB                     (VADCRefCalib)
#define VECU_ADC_VREF_LOW                       (VECU_ADC_VREF_CALIB)
                                                    
#define VECU_ADC_CONVERT                        (1.0/4096)*(106.8/6.8)
#define V_ECU_BATTERY_SCALE                     (VECU_ADC_VREF_CALIB*VECU_ADC_CONVERT)
#define VECU_BATTERY_RCC_APB2PH_ADC				(RCC_APB2Periph_ADC1)
#define VECU_BATTERY_RCC_AHB1ENR_PORT			(RCC_AHB1ENR_GPIOAEN)


#define ADDING_VOLTAGE_DROP_OVER_CABLE  0
#if ADDING_VOLTAGE_DROP_OVER_CABLE
#define VOLTAGE_DROP_OVER_CABLE (0.23)
#else
#define VOLTAGE_DROP_OVER_CABLE (0.0)
#endif

/*V-USB monitor - VBusMonitor --> just used to check whether V-USB is available*/
#define VBUS_PIN                                (GPIO_PIN_8)
#define VBUS_PORT                               (GPIOG)
#define VBUS_GPIO_CLK_ENABLE()                  __HAL_RCC_GPIOG_CLK_ENABLE()
//
////#define	POWER_RCC_AHB1PH_PORT	(RCC_AHB1Periph_GPIOD|RCC_AHB1Periph_GPIOE\
////									|RCC_AHB1Periph_GPIOG|RCC_AHB1Periph_GPIOF)

/*==============================================================================
*                                 LCD
*=============================================================================*/
//chip select
#define LCDCS_PIN     							(GPIO_PIN_10) // EXMC_NE2
#define LCDCS_PORT                              (GPIOG)

//data/command signal
#define LCD_DCX_PIN   							(GPIO_PIN_0) // EXMC_A0
#define LCD_DCX_PORT                            (GPIOF)

//write latch
#define LCD_WRX_PIN   							(GPIO_PIN_5) // EXMC_NWE
#define LCD_WRX_PORT                            (GPIOD)

//RD
#define LCDRD_PIN     							(GPIO_PIN_4) // EXMC_NOE
#define LCDRD_PORT                              (GPIOD)

//Reset
#define LCDRES_PIN                              (GPIO_PIN_3)
#define LCDRES_PORT                             (GPIOD)

// Data[0-3]
#define LCD_D0_PIN                              (GPIO_PIN_14) // EXMC_D0
#define LCD_D0_PORT                             (GPIOD)
#define LCD_D1_PIN                              (GPIO_PIN_15) // EXMC_D1
#define LCD_D1_PORT                             (GPIOD)
#define LCD_D2_PIN                              (GPIO_PIN_0) // EXMC_D2
#define LCD_D2_PORT                             (GPIOD)
#define LCD_D3_PIN                              (GPIO_PIN_1) // EXMC_D3
#define LCD_D3_PORT                             (GPIOD)

// Data[4-7]
#define LCD_D4_PIN                              (GPIO_PIN_7) // EXMC_D4
#define LCD_D4_PORT                             (GPIOE)
#define LCD_D5_PIN                              (GPIO_PIN_8) // EXMC_D5
#define LCD_D5_PORT                             (GPIOE)
#define LCD_D6_PIN                              (GPIO_PIN_9) // EXMC_D6
#define LCD_D6_PORT                             (GPIOE)
#define LCD_D7_PIN                              (GPIO_PIN_10) // EXMC_D7
#define LCD_D7_PORT                             (GPIOE)

// Data[8-11]
#define LCD_D8_PIN                              (GPIO_PIN_11) // EXMC_D8
#define LCD_D8_PORT                             (GPIOE)
#define LCD_D9_PIN                              (GPIO_PIN_12) // EXMC_D9
#define LCD_D9_PORT                             (GPIOE)
#define LCD_D10_PIN                             (GPIO_PIN_13) // EXMC_D10
#define LCD_D10_PORT                            (GPIOE)
#define LCD_D11_PIN                             (GPIO_PIN_14) // EXMC_D11
#define LCD_D11_PORT                            (GPIOE)

// Data[12-15]
#define LCD_D12_PIN                             (GPIO_PIN_15) // EXMC_D12
#define LCD_D12_PORT                            (GPIOE)
#define LCD_D13_PIN                             (GPIO_PIN_8) // EXMC_D13
#define LCD_D13_PORT                            (GPIOD)
#define LCD_D14_PIN                             (GPIO_PIN_9) // EXMC_D14
#define LCD_D14_PORT                            (GPIOD)
#define LCD_D15_PIN                             (GPIO_PIN_10) // EXMC_D15
#define LCD_D15_PORT                            (GPIOD)

#define LCD_RES_PIN_CLK_ENABLE()                __HAL_RCC_GPIOD_CLK_ENABLE()
#define LCD_RCC_CLK_ENABLE()                    __HAL_RCC_GPIOD_CLK_ENABLE();__HAL_RCC_GPIOG_CLK_ENABLE();__HAL_RCC_GPIOE_CLK_ENABLE();__HAL_RCC_GPIOF_CLK_ENABLE()

/*LCD Backlight*/
#define LCD_BACKLIGHT_CLK_ENABLE()              __HAL_RCC_GPIOF_CLK_ENABLE()
#define LCD_BACKLIGHT_PIN                       (GPIO_PIN_7)
#define LCD_BACKLIGHT_PORT                      (GPIOF)

///*==============================================================================
//*                           BLUETOOTH - WIFI
//*=============================================================================*/
//#if 0 /* temporary disable BLE-WIFI */
//#define BLE_PORT_EN             GPIOG
//#define BLE_PIN_EN              GPIO_Pin_2
//
//#define BLE_PORT_nRST           GPIOG
//#define BLE_PIN_nRST            GPIO_Pin_3
//
//#define BLE_PORT_RTS            GPIOF
//#define BLE_PIN_RTS             GPIO_Pin_11
//
//#define BLE_PORT_CTS            GPIOF
//#define BLE_PIN_CTS             GPIO_Pin_12
//
//
///*bluetooth uart*/
//#define	VDM_BLE_UART_RCC				    RCC_APB2Periph_USART6
//#define	VDM_BLE_UART_GPIO_RCC				RCC_AHB1Periph_GPIOG
//#define	VDM_BLE_UART_TX_PIN				    GPIO_Pin_14
//#define	VDM_BLE_UART_IO_PORT				GPIOG
//#define	VDM_BLE_UART_RX_PIN				    GPIO_Pin_9
//#define	VDM_BLE_UART				        USART6
//#define	VDM_BLE_UART_TX_PIN_SOURCE			GPIO_PinSource14
//#define	VDM_BLE_UART_TX_ALT				    GPIO_AF_USART6
//#define	VDM_BLE_UART_RX_PIN_SOURCE			GPIO_PinSource9
//#define	VDM_BLE_UART_RX_ALT				    GPIO_AF_USART6
//#define	VDM_BLE_UART_IRQn				    USART6_IRQn
//			
//#endif

#endif
