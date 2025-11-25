/**
 * @file       system_manager.c
 * @copyright  Copyright (C) 2019 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    1.0.0
 * @date       2025-08-27
 * @author     Dieu Vo
 * @author     Truong Vo
 * @author     Quyen Manh
 *
 * @brief      This handles system fucntionality
 *
 * @note       None
 */

/* Includes ----------------------------------------------------------- */
#include "system_manager.h"

/* Private defines ---------------------------------------------------- */
/* Private enumerate/structure ---------------------------------------- */
/* Private macros ----------------------------------------------------- */
/* Public variables --------------------------------------------------- */
/* Private variables -------------------------------------------------- */
static input_system_states_t my_system_state;
static sys_player_manager_t my_player;
/* Function definitions ----------------------------------------------- */
void system_manager_init (void)
{
  sys_input_init(&my_system_state);
  sys_player_manager_init(&my_player);
}

void system_manager_output(void)
{
  sys_input_finite_state_machine(&my_system_state);

  switch (my_system_state.main_function_state)
  {
  case SYSTEM_INIT: 

  break;

  case SELECT_INIT: 
	  sys_pause_song();
	  my_system_state.pause_flag  = 0;
	  my_system_state.finish_playback_flag = 1;
  break;

  case SELECT_IDLE:
  
  break;

  case SELECT_UP:
break;

  case SELECT_DOWN:

	  break;

  case PLAYBACK_INIT:
	  bsp_button_reset_finish_flag();
	  my_player.cur_song = 1;
	  sys_play_song(&my_player);
	  break;

  case PLAYBACK_IDLE: break;

  case PLAY:
	  if (my_system_state.finish_playback_flag)
	  {
		 sys_play_song(&my_player);
		 my_system_state.finish_playback_flag = 0;
	  }
	  else {
	  sys_resume_song();
	  }
	  break;

  case PAUSE:
	  sys_pause_song();
	  bsp_button_reset_finish_flag();
	  break;

  case SKIP_NEXT:
	  sys_next_song(&my_player);
	  bsp_button_reset_finish_flag();
  break;

  case SKIP_PREV:
	  sys_previous_song(&my_player);
	  bsp_button_reset_finish_flag();
	  break;

  case SKIP_NORMAL:
	  sys_play_normal_mode(&my_player);
	  bsp_button_reset_finish_flag();
	  if (my_player.cur_song = MAX_SONG)
	  {
		  my_player.cur_song = 1;
		  my_system_state.pause_flag  = 1;
		  my_system_state.finish_playback_flag = 1;
	  }
    break;

  case SKIP_REPEAT:
	 sys_play_loop_all_mode(&my_player);
	  bsp_button_reset_finish_flag();
    break;

  case SKIP_LOOP:
	  sys_play_loop_song_mode(&my_player);
	  bsp_button_reset_finish_flag();
   break;

  case SKIP_RANDOM:
	  sys_play_random_mode(&my_player);
	  bsp_button_reset_finish_flag();
   break;

  case VOLUME_UP: 
	  sys_volume_up();
  break;

  case VOLUME_DOWN:
	  sys_volume_down();
  break;

  case NORMAL_MODE:
  break;

  case REPEAT_MODE:
	  break;

  case REPEAT_SINGLE_MODE:
	  break;

  case SHUFFLE_MODE:
	  break;
  }
}
/* Private definitions ----------------------------------------------- */
/* End of file -------------------------------------------------------- */
