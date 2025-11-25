/**
 * @file       sys_input.h
 * @copyright  Copyright (C) 2019 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    1.0.0
 * @date       2025-08-25
 * @author     Dieu Vo
 *             
 * @brief      sys_input defines the next state of the system 
 *             
 * @note          

 */

/* Define to prevent recursive inclusion ------------------------------ */
#ifndef __SYS_INPUT_H
#define __SYS_INPUT_H

/* Includes ----------------------------------------------------------- */
#include "stm32f4xx_hal.h"
#include "bsp_button.h"
//#include "bsp_dfplayer.h"

/* Public defines ----------------------------------------------------- */
/* Public enumerate/structure ----------------------------------------- */
/**
 * @brief         Playback modes
 */
typedef enum
{
  NORMAL,
  REPEAT,
  REPEAT_SINGLE,
  SHUFFLE
}
input_mode_control_t;

/**
 * @brief         Finite state machine's states
 */

typedef enum
{
  SYSTEM_INIT,
  /* ------------- */
  SELECT_INIT,
  SELECT_IDLE,
  SELECT_UP,
  SELECT_DOWN,
  /* ------------- */
  PLAYBACK_INIT,
  PLAYBACK_IDLE,
  PLAY,
  PAUSE,
  SKIP_NEXT,
  SKIP_PREV,
  SKIP_NORMAL,
  SKIP_REPEAT,
  SKIP_LOOP,
  SKIP_RANDOM,
  VOLUME_UP,
  VOLUME_DOWN,
  NORMAL_MODE,
  REPEAT_MODE,
  REPEAT_SINGLE_MODE,
  SHUFFLE_MODE
}
input_fsm_state_t;

/**
 * @brief         system state struct handler
 */
typedef struct 
{
  input_fsm_state_t main_function_state;
  input_mode_control_t mode_control_state;
  uint16_t pause_flag;
  uint16_t finish_playback_flag;
}
input_system_states_t;

/* Public macros ------------------------------------------------------ */
/* Public variables --------------------------------------------------- */
/* Public function prototypes ----------------------------------------- */
/**
 * @brief         Initialize the 4 buttons and system states
 * 
 * @param[inout]     system_state    Pointer to system state handler 
 *
 * @return        None
 */
void sys_input_init (input_system_states_t *system_state);

/**
 * @brief         Output system states and playback mode
 * 
 * @param[inout]     system_state    Pointer to system state handler 
 *
 * @return        None
 */
void sys_input_finite_state_machine (input_system_states_t *system_state);
#endif // __SYS_INPUT_H
/* End of file -------------------------------------------------------- */
