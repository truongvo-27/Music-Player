/**
 * @file       sys_player_manager.c
 * @copyright  Copyright (C) 2019 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    1.0.0
 * @date       2025-08-28
 * @author     Truong Vo
 *
 * @brief      Player mode for DFPlayer
 *
 * @note       None
 * @example    None
 */
/* Includes ----------------------------------------------------------- */
#include "sys_player_manager.h"

/* Private defines ---------------------------------------------------- */
/* Private enumerate/structure ---------------------------------------- */
/* Private macros ----------------------------------------------------- */
/* Public variables --------------------------------------------------- */
/* Private variables -------------------------------------------------- */
/* Private function prototypes ---------------------------------------- */
/* Function definitions ----------------------------------------------- */

void sys_player_manager_init(sys_player_manager_t *s_player_manager)
{
	s_player_manager->cur_song = 1;
	s_player_manager->s_mode = SYS_NORMAL_MODE;
	bsp_dfplayer_init();
}

void sys_play_song(sys_player_manager_t *s_player_manager)
{
	if (s_player_manager->cur_song > MAX_SONG)
	{
		return;
	}

	bsp_dfplayer_play_track(s_player_manager->cur_song);
	  for (uint32_t i = 0; i < 10000; i++);
}

void sys_pause_song()
{
	bsp_dfplayer_pause();
	  for (uint32_t i = 0; i < 10000; i++);
}

void sys_next_song(sys_player_manager_t *s_player_manager)
{
	s_player_manager->cur_song++;
	if (s_player_manager->cur_song > MAX_SONG)
	{
		s_player_manager->cur_song = 1;
	}
	bsp_dfplayer_play_track(s_player_manager->cur_song);
	 for (uint32_t i = 0; i < 1000000; i++);
}

void sys_previous_song(sys_player_manager_t *s_player_manager)
{
	s_player_manager->cur_song--;
	if (s_player_manager->cur_song < 1)
	{
		s_player_manager->cur_song = MAX_SONG;
	}
	bsp_dfplayer_play_track(s_player_manager->cur_song);
	 for (uint32_t i = 0; i < 1000000; i++);
}

void sys_volume_up()
{
	bsp_dfplayer_increase_volume();
}

void sys_volume_down()
{
	bsp_dfplayer_decrease_volume();
}

void sys_play_normal_mode(sys_player_manager_t *s_player_manager)
{
	s_player_manager->cur_song++;
	if (s_player_manager->cur_song <= MAX_SONG)
	{
		bsp_dfplayer_play_track(s_player_manager->cur_song);
	}
	else
	{
		s_player_manager->cur_song = 1;
	}
}

void sys_play_loop_song_mode(sys_player_manager_t *s_player_manager)
{
	bsp_dfplayer_play_track(s_player_manager->cur_song);
}

void sys_play_loop_all_mode(sys_player_manager_t *s_player_manager)
{
	s_player_manager->cur_song++;
	if (s_player_manager->cur_song > MAX_SONG)
	    {
	    	s_player_manager->cur_song = 1;
	    }
	bsp_dfplayer_play_track(s_player_manager->cur_song);
}

void sys_play_random_mode(sys_player_manager_t *s_player_manager)
{
    s_player_manager->cur_song = (rand() % MAX_SONG) + 1;
    bsp_dfplayer_play_track(s_player_manager->cur_song);
}

void sys_resume_song()
{
	bsp_dfplayer_play();
}


/* Private definitions ----------------------------------------------- */

/* End of file -------------------------------------------------------- */
