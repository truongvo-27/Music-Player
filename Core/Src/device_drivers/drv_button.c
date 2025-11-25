/**
 * @file       drv_button.c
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

/* Includes ----------------------------------------------------------- */
#include "drv_button.h"

/* Private defines ---------------------------------------------------- */
/* Private enumerate/structure ---------------------------------------- */
/* Private macros ----------------------------------------------------- */
/* Public variables --------------------------------------------------- */
/* Private variables -------------------------------------------------- */
/* Private function prototypes ---------------------------------------- */
/* Function definitions ----------------------------------------------- */
btn_err_t button_init(button_t *my_button, GPIO_TypeDef *gpio_x, uint16_t gpio_pin_x)
{
  if ((my_button == 0) || (gpio_x == 0))
  {
    return BUTTON_ERR;
  }

  /* Init button_t variables*/
  my_button->gpio_port    = gpio_x;
  my_button->gpio_pin     = gpio_pin_x;
  my_button->level        = BUTTON_LEVEL_LOW;
  my_button->button_event = NO_EVENT;

  return BUTTON_OK;
}

btn_err_t button_reset_event(button_t *my_button)
{
  if (my_button == 0)
  {
    return BUTTON_ERR;
  }

  my_button->button_event = NO_EVENT;

  return BUTTON_OK;
}

btn_err_t button_read_input(button_t *my_button)
{
  if (my_button == 0)
  {
    return BUTTON_ERR;
  }

  if (HAL_GPIO_ReadPin(my_button->gpio_port, my_button->gpio_pin))
  {
    my_button->level = BUTTON_LEVEL_HIGH;
  }
  else
  {
    my_button->level = BUTTON_LEVEL_LOW;
  }

  return BUTTON_OK;
}

btn_err_t button_event_detect(button_t *my_button, volatile uint16_t *flag)
{
  if ((flag == 0) || (my_button == 0))
  {
    return BUTTON_ERR;
  }

  if ((*flag != my_button->gpio_pin))
  {
    return BUTTON_OK;
  }

  btn_level_t            input         = my_button->level;
  static uint16_t        sleep_counter = 0;
  static btn_fsm_state_t input_state   = SLEEP;
  static uint32_t        delta_t       = 0;

  /* Function delay */
  for (uint16_t i = 0; i < (DELAY_COEFFICIENT * UINT8_MAX); i++);

  /* Enter sleep mode should there be no interrupt in a while*/
  if ((sleep_counter == (SLEEP_COEFFICIENT * UINT8_MAX)) & (!(*flag == my_button->gpio_pin)))
  {
    input_state = SLEEP;
    return BUTTON_OK;
  }

  sleep_counter++;

  /* Button event detect FSM*/
  switch (input_state)
  {
  case SLEEP:
    delta_t = 0;
    if (*flag == my_button->gpio_pin)
    {
      input_state = IDLE;
    }
    break;

  case IDLE:
    delta_t = 0;
    if (input)
    {
      input_state = DEBOUNCE_1;
    }
    else if (!(*flag == my_button->gpio_pin))
    {
      input_state = SLEEP;
    }
    break;

  case DEBOUNCE_1:
    delta_t++;
    if ((delta_t > DEBOUNCE_TIME) & (input))
    {
      input_state = HALF_CLICK;
    }
    else if ((delta_t > DEBOUNCE_TIME) & (!input))
    {
      input_state = IDLE;
    }
    break;

  case HALF_CLICK:
    delta_t++;
    if ((delta_t <= ONE_CLICK_INTERVAL) & (!input))
    {
      input_state = PROB_DOUBLE;
      delta_t     = 0;
    }
    else if ((delta_t > ONE_CLICK_INTERVAL) & (input))
    {
      input_state = PROB_HOLD;
    }
    else if ((delta_t > ONE_CLICK_INTERVAL) & (!input))
    {
      input_state = IDLE;
    }
    break;

  case PROB_DOUBLE:
    delta_t++;
    if ((delta_t > DOUBLE_CLICK_INTERVAL) & (!input))
    {
      input_state = CLICK;
    }
    else if ((delta_t <= DOUBLE_CLICK_INTERVAL) & (input))
    {
      input_state = DEBOUNCE_2;
      delta_t     = 0;
    }
    else if ((delta_t > ONE_CLICK_INTERVAL) & (input))
    {
      input_state = IDLE;
    }
    break;

  case CLICK: input_state = IDLE; break;

  case DEBOUNCE_2:
    delta_t++;
    if ((delta_t > DEBOUNCE_TIME) & (input))
    {
      input_state = HALF_DOUBLE;
    }
    else if ((delta_t > DEBOUNCE_TIME) & (!input))
    {
      input_state = IDLE;
    }
    break;

  case HALF_DOUBLE:
    delta_t++;
    if ((delta_t > ONE_CLICK_INTERVAL) & (input))
    {
      input_state = PROB_HOLD;
    }
    else if ((delta_t > ONE_CLICK_INTERVAL) & (!input))
    {
      input_state = IDLE;
    }
    else if ((delta_t <= ONE_CLICK_INTERVAL) & (!input))
    {
      input_state = DOUBLE_CHK;
      delta_t     = 0;
    }
    break;

  case DOUBLE_CHK:
    delta_t++;

    if ((delta_t <= DOUBLE_CLICK_INTERVAL) & (input))
    {
      input_state = DEBOUNCE_3;
      delta_t     = 0;
    }
    else if ((delta_t > DOUBLE_CLICK_INTERVAL) & (!input))
    {
      input_state = DOUBLE_CLK;
    }
    else if ((delta_t > DOUBLE_CLICK_INTERVAL) & (input))
    {
      input_state = PROB_HOLD;
    }

    break;

  case DOUBLE_CLK: input_state = IDLE; break;

  case DEBOUNCE_3:
    delta_t++;
    if ((delta_t > DEBOUNCE_TIME) & (input))
    {
      input_state = HALF_TRIPLE;
    }
    else if ((delta_t > DEBOUNCE_TIME) & (!input))
    {
      input_state = IDLE;
    }
    break;

  case HALF_TRIPLE:
    delta_t++;
    if ((delta_t > ONE_CLICK_INTERVAL))
    {
      input_state = IDLE;
    }
    else if ((delta_t <= ONE_CLICK_INTERVAL) & (!input))
    {
      input_state = TRIPLE_CLICK_CHK;
    }
    break;

  case TRIPLE_CLICK_CHK: input_state = IDLE; break;

  case PROB_HOLD:
    delta_t++;
    if ((delta_t > HOLD_TIME) & (!input))
    {
      input_state = HOLD_CHK;
    }
    else if ((delta_t > HOLD_TIME) & (input))
    {
      input_state = RELEASE;
    }
    else if ((delta_t <= HOLD_TIME) & (!input))
    {
      input_state = IDLE;
    }
    break;

  case RELEASE:
    if (!input)
    {
      input_state = HOLD_CHK;
    }
    break;

  case HOLD_CHK: input_state = IDLE; break;
  }

  /* Button event assigment */
  switch (input_state)
  {
  case CLICK:
    my_button->button_event = ONE_CLICK;
    *flag                   = 0;
    break;

  case DOUBLE_CLK:
    my_button->button_event = DOUBLE_CLICK;
    *flag                   = 0;
    break;

  case TRIPLE_CLICK_CHK:
    my_button->button_event = NO_EVENT;
    *flag                   = 0;
    break;

  case HOLD_CHK:
    my_button->button_event = HOLD;
    *flag                   = 0;
    break;

  default: break;
  }

  return BUTTON_OK;
}
/* Private definitions ----------------------------------------------- */
/* End of file -------------------------------------------------------- */
