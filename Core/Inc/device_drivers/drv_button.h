/**
 * @file       drv_button.h
 * @copyright  Copyright (C) 2019 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    1.0.0
 * @date       2025-08-12
 * @author     Dieu Vo
 * @author     Truong Vo
 * @author     Quyen Manh
 *             
 * @brief      A Push Button driver 
 *             
 * @note       None
 * @example    None
 */

/* Define to prevent recursive inclusion ------------------------------ */
#ifndef __DRV_BUTTON_H
#define __DRV_BUTTON_H

/* Includes ----------------------------------------------------------- */
#include "stm32f4xx_hal.h"

/* Public defines ----------------------------------------------------- */
#define DEBOUNCE_TIME 50  /* Debounce time is 50ms */
#define ONE_CLICK_INTERVAL 400     /* Interval between 2 click or between press   */
                         /* and release */
#define DOUBLE_CLICK_INTERVAL 300
#define HOLD_TIME 1500   /* Input threshold for HOLD input */

#define DELAY_COEFFICIENT 18 /* 4 * UINT8_MAX = appropriate delay time for 50 MHz */
#define SLEEP_COEFFICIENT 8 /* 8 * UINT8_MAX = appropriate sleep timeout for 50 MHz */
/* Public enumerate/structure ----------------------------------------- */
/**
 * @brief Define button error returns
 */
typedef enum 
{
	BUTTON_OK ,
	BUTTON_ERR 
}
btn_err_t;

/**
 * @brief Define button levels
 */
typedef enum 
{
  BUTTON_LEVEL_LOW, 
  BUTTON_LEVEL_HIGH
}
btn_level_t;

/**
 * @brief Input types definitions for FSM
 */
typedef enum
{
  NO_EVENT,    /* Zero input */
  ONE_CLICK,   /* Click once , a click interval is 300ms */
  DOUBLE_CLICK,/* Click twice, interval between click is 300ms */
  HOLD         /* Hold button, hold interval is 1.5s */
}
btn_event_t;

/**
 * @brief States for button FSM event detector
 */
typedef enum
{
  SLEEP,
  IDLE,
  DEBOUNCE_1,
  DEBOUNCE_2,
  HALF_CLICK,
  PROB_DOUBLE,
  CLICK,
  HALF_DOUBLE,
  DOUBLE_CLK,
  DOUBLE_CHK,
  PROB_HOLD,
  RELEASE,
  HOLD_CHK,
  HALF_TRIPLE,
  TRIPLE_CLICK_CHK,
  DEBOUNCE_3
}
btn_fsm_state_t;

/**
 * @brief Button struct definition
 */
typedef struct 
{
  GPIO_TypeDef *gpio_port;
  uint16_t gpio_pin;
  btn_level_t level;
  btn_event_t button_event;
  /*---------------------------------------------------------------------*/
}
button_t;

/* Public macros ------------------------------------------------------ */
/* Public variables --------------------------------------------------- */
/* Public function prototypes ----------------------------------------- */
/**
 * @brief  Initialize button_t struct my_button by initalizing gpio_port, gpio_pin
 *         levels, current_state and button_event
 *
 * @param[in]     my_button  button_t struct
 *
 * @attention  A button must be initialized before usage 
 * @return  
 *  - 0: Success
 *  - 1: Error
 */
btn_err_t button_init(button_t *my_button, GPIO_TypeDef *gpio_x, uint16_t gpio_pin_x);

/**
 * @brief  Reset button event
 *
 * @param[inout]     my_button  button_t struct
 *
 * @attention  A button must be initialized before usage 
 * @return  
 *  - 0: Success
 *  - 1: Error
 */
btn_err_t button_reset_event(button_t *my_button);

 /**
 * @brief Read the current pin level of button
 *
 * @param[inout]    my_button  button_t struct
 *
 * @attention  None
 *
 * @return  
 *  - 0: Success
 *  - 1: Error
 */
 btn_err_t button_read_input(button_t *my_button);

 /**
 * @brief  Detect button input events : Single Click, Double Click and Hold 
 *
 * @param[inout]    my_button  button_t struct
 * @param[inout]    flag  sleep flag signal
 *
 * @attention Time required for one hold is 1.5 sec
 *
 * @return  
 *  - 0: Success
 *  - 1: Error
 */
btn_err_t button_event_detect(button_t *my_button, volatile uint16_t *flag);

#endif // __DRV_BUTTON_H

/* End of file -------------------------------------------------------- */
