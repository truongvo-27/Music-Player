/**
 * @file       sys_player_manager.h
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

/* Define to prevent recursive inclusion ------------------------------ */
#ifndef __SYS_PLAYER_MANAGER_H
#define __SYS_PLAYER_MANAGER_H

/* Includes ----------------------------------------------------------- */
#include "bsp_dfplayer.h"
#include <stdlib.h>

/* Public defines ----------------------------------------------------- */
#define MAX_SONG 11

/* Public enumerate/structure ----------------------------------------- */
/**
 * @brief
 */
typedef enum
{
	SYS_NORMAL_MODE,
	SYS_LOOP_SONG_MODE,
	SYS_LOOP_ALL_MODE,
	SYS_RANDOM_MODE
}
sys_player_mode_t;

typedef enum
{
	SYS_PLAY_SONG,
	SYS_PAUSE_SONG,
	SYS_NEXT_SONG,
	SYS_PREVIOUS_SONG,
	SYS_VOLUME_UP,
	SYS_VOLUME_DOWN
}
sys_control_song_t;

typedef struct
{
	sys_player_mode_t s_mode;
	uint16_t cur_song;
}
sys_player_manager_t;

/* Public macros ------------------------------------------------------ */
/**
 * @brief  <macro description>
 *
 * @param[in]     <param_name>  <param_despcription>
 * @param[out]    <param_name>  <param_despcription>
 * @param[inout]  <param_name>  <param_despcription>
 *
 * @attention  <API attention note>
 *
 * @return
 *  - 0: Success
 *  - 1: Error
 */

/* Public variables --------------------------------------------------- */

/* Public function prototypes ----------------------------------------- */
/**
 * @brief  <function description>
 *
 * @param[in]     <param_name>  <param_despcription>
 * @param[out]    <param_name>  <param_despcription>
 * @param[inout]  <param_name>  <param_despcription>
 *
 * @attention  <API attention note>
 *
 * @return
 *  - 0: Success
 *  - 1: Error
 */
void sys_player_manager_init(sys_player_manager_t *s_player_manager);


void sys_play_song(sys_player_manager_t *s_player_manager);
void sys_resume_song();
void sys_pause_song();
void sys_next_song(sys_player_manager_t *s_player_manager);
void sys_previous_song(sys_player_manager_t *s_player_manager);
void sys_volume_up();
void sys_volume_down();


void sys_play_normal_mode(sys_player_manager_t *s_player_manager);
void sys_play_loop_song_mode(sys_player_manager_t *s_player_manager);
void sys_play_loop_all_mode(sys_player_manager_t *s_player_manager);
void sys_play_random_mode(sys_player_manager_t *s_player_manager);

#endif

/* End of file -------------------------------------------------------- */
