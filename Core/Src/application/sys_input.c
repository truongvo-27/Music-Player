/**
 * @file       <file_name>.c
 * @copyright  Copyright (C) 2019 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    1.0.0
 * @date       2025-08-25
 * @author     Dieu Vo
 *
 * @brief      sys_input defines the next state of the system
 *
 */

/* Includes ----------------------------------------------------------- */
#include "sys_input.h"

/* Private defines ---------------------------------------------------- */
/* Private enumerate/structure ---------------------------------------- */
/* Private macros ----------------------------------------------------- */
/* Public variables --------------------------------------------------- */
/* Private variables -------------------------------------------------- */
static bsp_button_event_t button_1;
static bsp_button_event_t button_2;
static bsp_button_event_t button_3;
static bsp_button_event_t button_4;
static uint8_t            finish_track_flag;
/* Private prototype -------------------------------------------------- */
/* Function definitions ----------------------------------------------- */
void sys_input_init(input_system_states_t *system_state)
{
  if (system_state == 0)
  {
    return;
  }

  bsp_button_init();
  button_1          = NO_INPUT_EVENT;
  button_2          = NO_INPUT_EVENT;
  button_3          = NO_INPUT_EVENT;
  button_4          = NO_INPUT_EVENT;
  finish_track_flag = 0;


  system_state->pause_flag        = 0;
  system_state->finish_playback_flag   = 0;
  system_state->main_function_state = SYSTEM_INIT;
  system_state->mode_control_state  = NORMAL;
}

void sys_input_finite_state_machine(input_system_states_t *system_state)
{
  if (system_state == 0)
  {
    return;
  }

  button_1 = bsp_button_return_event(BUTTON_1);
  button_2 = bsp_button_return_event(BUTTON_2);
  button_3 = bsp_button_return_event(BUTTON_3);
  button_4 = bsp_button_return_event(BUTTON_4);
  finish_track_flag = bsp_button_get_finish_flag();

  switch (system_state->main_function_state)
  {
  case SYSTEM_INIT: system_state->main_function_state = SELECT_INIT; break;

  case SELECT_INIT: system_state->main_function_state = SELECT_IDLE; break;

  case SELECT_IDLE:
    if (button_2 == SINGLE_CLICK_EVENT)
    {
      system_state->main_function_state = SELECT_UP;
    }
    else if (button_4 == SINGLE_CLICK_EVENT)
    {
      system_state->main_function_state = SELECT_DOWN;
    }
    else if (button_3 == SINGLE_CLICK_EVENT)
    {
      system_state->main_function_state = PLAYBACK_INIT;
    }
    break;

  case SELECT_UP: system_state->main_function_state = SELECT_IDLE; break;

  case SELECT_DOWN: system_state->main_function_state = SELECT_IDLE; break;

  case PLAYBACK_INIT:
	  system_state->main_function_state = PLAYBACK_IDLE;
	  break;

  case PLAYBACK_IDLE:
    if (button_1 == DOUBLE_CLICK_EVENT)
    {
      system_state->main_function_state = SELECT_INIT;
    }
    else if ((button_3 == SINGLE_CLICK_EVENT) & (!system_state->pause_flag))
    {
      system_state->main_function_state = PAUSE;
      system_state->pause_flag                = 1;
    }
    else if ((button_3 == SINGLE_CLICK_EVENT) & (system_state->pause_flag))
    {
      system_state->main_function_state = PLAY;
      system_state->pause_flag                        = 0;
    }
    else if (button_2 == DOUBLE_CLICK_EVENT)
    {
      system_state->main_function_state = SKIP_PREV;
    }
    else if (button_4 == DOUBLE_CLICK_EVENT)
    {
      system_state->main_function_state = SKIP_NEXT;
    }
    else if ((finish_track_flag) & (system_state->mode_control_state == NORMAL))
    {
      system_state->main_function_state = SKIP_NORMAL;
    }
    else if ((finish_track_flag) & (system_state->mode_control_state == REPEAT))
    {
      system_state->main_function_state = SKIP_REPEAT;
    }
    else if ((finish_track_flag) & (system_state->mode_control_state == REPEAT_SINGLE))
    {
      system_state->main_function_state = SKIP_LOOP;
    }
    else if ((finish_track_flag) & (system_state->mode_control_state == SHUFFLE))
    {
      system_state->main_function_state = SKIP_RANDOM;
    }
    else if ((button_1 == SINGLE_CLICK_EVENT) & (system_state->mode_control_state == NORMAL))
    {
      system_state->main_function_state = REPEAT_MODE;
      system_state->mode_control_state  = REPEAT;
    }
    else if ((button_1 == SINGLE_CLICK_EVENT) & (system_state->mode_control_state == REPEAT))
    {
      system_state->main_function_state = REPEAT_SINGLE_MODE;
      system_state->mode_control_state  = REPEAT_SINGLE;
    }
    else if ((button_1 == SINGLE_CLICK_EVENT) & (system_state->mode_control_state == REPEAT_SINGLE))
    {
      system_state->main_function_state = SHUFFLE_MODE;
      system_state->mode_control_state  = SHUFFLE;
    }
    else if ((button_1 == SINGLE_CLICK_EVENT) & (system_state->mode_control_state == SHUFFLE))
    {
      system_state->main_function_state = NORMAL_MODE;
      system_state->mode_control_state  = NORMAL;
    }
    else if ((button_2 == SINGLE_CLICK_EVENT))
    {
      system_state->main_function_state = VOLUME_DOWN;
    }
    else if ((button_4 == SINGLE_CLICK_EVENT))
    {
      system_state->main_function_state = VOLUME_UP;
    }
    break;

  case PLAY: system_state->main_function_state = PLAYBACK_IDLE; break;

  case PAUSE: system_state->main_function_state = PLAYBACK_IDLE; break;

  case SKIP_NEXT: system_state->main_function_state = PLAYBACK_IDLE; break;

  case SKIP_PREV: system_state->main_function_state = PLAYBACK_IDLE; break;

  case SKIP_RANDOM:
	  system_state->main_function_state = PLAYBACK_IDLE;
	  break;

  case SKIP_NORMAL:
	  system_state->main_function_state = PLAYBACK_IDLE;

  break;

  case SKIP_REPEAT:
	  system_state->main_function_state = PLAYBACK_IDLE;
	  break;

  case SKIP_LOOP:
	  system_state->main_function_state = PLAYBACK_IDLE;

	  break;

  case VOLUME_UP:
	  system_state->main_function_state = PLAYBACK_IDLE;
	  break;

  case VOLUME_DOWN: system_state->main_function_state = PLAYBACK_IDLE; break;

  case NORMAL_MODE: system_state->main_function_state = PLAYBACK_IDLE; break;

  case REPEAT_MODE: system_state->main_function_state = PLAYBACK_IDLE; break;

  case REPEAT_SINGLE_MODE: system_state->main_function_state = PLAYBACK_IDLE; break;

  case SHUFFLE_MODE: system_state->main_function_state = PLAYBACK_IDLE; break;
  }
}
/* Private definitions ----------------------------------------------- */
/* End of file -------------------------------------------------------- */
