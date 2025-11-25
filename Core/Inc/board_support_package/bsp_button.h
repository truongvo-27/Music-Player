/**
 * @file       bsp_button.h
 * @copyright  Copyright (C) 2019 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    1.0.0
 * @date       2025-08-14
 * @author     Dieu Vo
 *             
 * @brief      Board Support Package wrapper code for drv_button
 *             
 * @note       None
 */

/* Define to prevent recursive inclusion ------------------------------ */
#ifndef ___BSP_BUTTON_H
#define ___BSP_BUTTON_H

/* Includes ----------------------------------------------------------- */
#include "stm32f4xx_hal.h"
#include "drv_button.h"
/* Public defines ----------------------------------------------------- */
#define BUSY_GPIO_PORT GPIOC
#define BUTTON_GPIO_PORT_1 GPIOC
#define BUTTON_GPIO_PORT_2 GPIOC
#define BUTTON_GPIO_PORT_3 GPIOC
#define BUTTON_GPIO_PORT_4 GPIOC

#define BUSY_GPIO_PIN GPIO_PIN_5
#define BUTTON_GPIO_PIN_1 GPIO_PIN_6
#define BUTTON_GPIO_PIN_2 GPIO_PIN_7
#define BUTTON_GPIO_PIN_3 GPIO_PIN_8
#define BUTTON_GPIO_PIN_4 GPIO_PIN_9

/* Public enumerate/structure ----------------------------------------- */
/**
 * @brief Structure containing button_t variables and flags for the project
 */
typedef struct 
{
  button_t button_1;
  button_t button_2;
  button_t button_3;
  button_t button_4;
  button_t busy_pin;

  volatile uint16_t exti_flag_1;
  volatile uint16_t exti_flag_2;
  volatile uint16_t exti_flag_3;
  volatile uint16_t exti_flag_4;
  volatile uint16_t finish_flag;
} 
bsp_button_set_t;

/**
 * @brief Button IDs
 */
typedef enum 
{
    BUTTON_1,
    BUTTON_2,
    BUTTON_3,
    BUTTON_4
}
bsp_button_id_t;

/**
 * @brief Button IDs
 */
typedef enum 
{   
    NO_INPUT_EVENT, 
    SINGLE_CLICK_EVENT,
    DOUBLE_CLICK_EVENT,
    HOLD_BUTTON_EVENT,
    ERR_EVENT
}
bsp_button_event_t;

/* Public macros ------------------------------------------------------ */
/* Public variables --------------------------------------------------- */
/* Public function prototypes ----------------------------------------- */
/* Public macros ------------------------------------------------------ */
/* Public variables --------------------------------------------------- */
/* Public function prototypes ----------------------------------------- */
/* Public macros ------------------------------------------------------ */
/* Public variables --------------------------------------------------- */
/* Public function prototypes ----------------------------------------- */
/**
 * @brief  Initialize bsp_button_set_t
 *
 * @param[in]     None
 *
 * @attention  None
 * @return  
 *  - 0: Success
 *  - 1: Error
 */
btn_err_t bsp_button_init (void);

/**
 * @brief  Set ISR Flag for each button
 *
 * @param[in]     gpio_pin    Input gpio pin
 * @param[in]     button_id   Designated button ID
 *
 * @attention     None 
 * @return  
 *  0 - Success
 *  1 - Set ISR flags fail
 */
btn_err_t bsp_button_set_isr_flag (bsp_button_id_t button_id, uint16_t gpio_pin);


/**
 * @brief  Return the button event for one of the four buttons
 *
 * @param[in]     button_id  Designated button ID
 *
 * @attention  A button must be initialized before usage
 * @return
 * NO_INPUT_EVENT:     0 - No input event
 * SINGLE_CLICK_EVENT: 1 - Single click event
 * DOUBLE_CLICK_EVENT: 2 - Double click event
 * HOLD_BUTTON_EVENT:  3 - Hold button event
 * ERR_EVENT:          4 - Error
 */
bsp_button_event_t bsp_button_return_event (bsp_button_id_t button_id);

/**
 * @brief  EXTI Callback
 *
 * @param[in]     GPIO_Pin   GPIO pin address
 *
 * @attention     None 
 * @return  None
 */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin);

uint16_t bsp_button_get_busy_flag(void);
uint16_t bsp_button_get_finish_flag(void);
void bsp_button_reset_finish_flag(void);
void bsp_button_set_finish_flag(void);
#endif // ___BSP_BUTTON_H
/* End of file -------------------------------------------------------- */
