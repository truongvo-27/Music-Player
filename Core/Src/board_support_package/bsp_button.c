/**
 * @file       bsp_button.c
 * @copyright  Copyright (C) 2019 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    1.0.0
 * @date       2025-08-14
 * @author     Dieu Vo
 *
 * @brief      Board Support Package wrapper code for drv_button
 *
 * @note
 * @example   None
 **/

/* Includes ----------------------------------------------------------- */
#include "bsp_button.h"
/* Private defines ---------------------------------------------------- */
/* Private enumerate/structure ---------------------------------------- */
/* Private macros ----------------------------------------------------- */
/* Public variables --------------------------------------------------- */
/* Private variables -------------------------------------------------- */
static bsp_button_set_t button_set;
/* Private function prototypes ---------------------------------------- */
/* Function definitions ----------------------------------------------- */
btn_err_t bsp_button_init(void)
{

  button_init(&(button_set.button_1), BUTTON_GPIO_PORT_1, BUTTON_GPIO_PIN_1);
  button_init(&(button_set.button_2), BUTTON_GPIO_PORT_2, BUTTON_GPIO_PIN_2);
  button_init(&(button_set.button_3), BUTTON_GPIO_PORT_3, BUTTON_GPIO_PIN_3);
  button_init(&(button_set.button_4), BUTTON_GPIO_PORT_4, BUTTON_GPIO_PIN_4);
  button_init(&(button_set.busy_pin), BUSY_GPIO_PORT, BUSY_GPIO_PIN);

  button_set.exti_flag_1 = 0;
  button_set.exti_flag_2 = 0;
  button_set.exti_flag_3 = 0;
  button_set.exti_flag_4 = 0;

  button_set.finish_flag = 0;

  return BUTTON_OK;
}

btn_err_t bsp_button_set_isr_flag (bsp_button_id_t button_id, uint16_t gpio_pin)
{
	switch (button_id)
	  {
	  case BUTTON_1:
		  button_set.exti_flag_1 = gpio_pin;
	    break;

	  case BUTTON_2:
		  button_set.exti_flag_2 = gpio_pin;
	    break;

	  case BUTTON_3:
		  button_set.exti_flag_3 = gpio_pin;
	    break;

	  case BUTTON_4:
		  button_set.exti_flag_4 = gpio_pin;
	    break;
	  }

	return BUTTON_OK;
}

bsp_button_event_t bsp_button_return_event(bsp_button_id_t button_id)
{

  btn_event_t temp_event = NO_EVENT;

  switch (button_id)
  {
  case BUTTON_1:
	  if (button_set.button_1.gpio_pin != button_set.exti_flag_1)
	  {
		  return NO_INPUT_EVENT;
	  }

	    button_set.exti_flag_2 = 0;
	    button_set.exti_flag_3 = 0;
	    button_set.exti_flag_4 = 0;

    button_read_input(&(button_set.button_1));
    button_event_detect(&(button_set.button_1), &(button_set.exti_flag_1));
    temp_event = button_set.button_1.button_event;

    break;

  case BUTTON_2:
	  if (button_set.button_2.gpio_pin != button_set.exti_flag_2)
	  {
		  return NO_INPUT_EVENT;
	  }

	    button_set.exti_flag_1 = 0;
	    button_set.exti_flag_3 = 0;
	    button_set.exti_flag_4 = 0;

	    button_read_input(&(button_set.button_2));
	    button_event_detect(&(button_set.button_2), &(button_set.exti_flag_2));
	    temp_event = button_set.button_2.button_event;
    break;

  case BUTTON_3:
	  if (button_set.button_3.gpio_pin != button_set.exti_flag_3)
	  {
		  return NO_INPUT_EVENT;
	  }

	    button_set.exti_flag_1 = 0;
	    button_set.exti_flag_2 = 0;
	    button_set.exti_flag_4 = 0;

	    button_read_input(&(button_set.button_3));
	    button_event_detect(&(button_set.button_3), &(button_set.exti_flag_3));
	    temp_event = button_set.button_3.button_event;
    break;

  case BUTTON_4:
	  if (button_set.button_4.gpio_pin != button_set.exti_flag_4)
	  {
		  return NO_INPUT_EVENT;
	  }

	    button_set.exti_flag_1 = 0;
	    button_set.exti_flag_2 = 0;
	    button_set.exti_flag_3 = 0;

	    button_read_input(&(button_set.button_4));
	    button_event_detect(&(button_set.button_4), &(button_set.exti_flag_4));
	    temp_event = button_set.button_4.button_event;
    break;
  }

  button_reset_event(&(button_set.button_1));
  button_reset_event(&(button_set.button_2));
  button_reset_event(&(button_set.button_3));
  button_reset_event(&(button_set.button_4));
   
  switch (temp_event)
  {
  case NO_EVENT: return NO_INPUT_EVENT; break;

  case ONE_CLICK: return SINGLE_CLICK_EVENT; break;

  case DOUBLE_CLICK: return DOUBLE_CLICK_EVENT; break;

  case HOLD: return HOLD_BUTTON_EVENT; break;
  }
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	if (GPIO_Pin == BUTTON_GPIO_PIN_1)
	{
		bsp_button_set_isr_flag (BUTTON_1, GPIO_Pin);
	}
	else if (GPIO_Pin == BUTTON_GPIO_PIN_2)
	{
		bsp_button_set_isr_flag (BUTTON_2, GPIO_Pin);
	}
	else if (GPIO_Pin == BUTTON_GPIO_PIN_3)
	{
		bsp_button_set_isr_flag (BUTTON_3, GPIO_Pin);
	}
	else if (GPIO_Pin == BUTTON_GPIO_PIN_4)
	{
		bsp_button_set_isr_flag (BUTTON_4, GPIO_Pin);
	}
	else if (GPIO_Pin == BUSY_GPIO_PIN)
	{
			bsp_button_set_finish_flag();
	}
}

uint16_t bsp_button_get_busy_flag(void)
{
	button_read_input(&button_set.busy_pin);
	return (uint16_t)button_set.busy_pin.level;
}

uint16_t bsp_button_get_finish_flag(void)
{
	return button_set.finish_flag;
}

void bsp_button_set_finish_flag()
{
  button_set.finish_flag = 1;
}

void bsp_button_reset_finish_flag()
{
  button_set.finish_flag = 0;
}
/* Private definitions ----------------------------------------------- */
/* End of file -------------------------------------------------------- */
