/**
 * @file       bsp_dfplayer.h
 * @copyright  Copyright (C) 2019 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    1.0.0
 * @date       2025-08-21
 * @author     Truong Vo
 *
 * @brief      BSP layer for DFPlayer
 *
 * @note	   None
 * @example    None
 */

/* Define to prevent recursive inclusion ------------------------------ */
#ifndef __BSP_DFPLAYER_H
#define __BSP_DFPLAYER_H

/* Includes ----------------------------------------------------------- */
#include "dfplayer.h"
/* Public defines ----------------------------------------------------- */
/* Public enumerate/structure ----------------------------------------- */
/* Public macros ------------------------------------------------------ */
/* Public variables --------------------------------------------------- */
/* Public function prototypes ----------------------------------------- */
/**
 * @brief  Initialize DFPlayer object
 *
 * @param[in]	dfplayer	Pointer to a DFPlayer
 *
 * @attention	None
 *
 * @return		None
 */
void bsp_dfplayer_init();

/**
 * @brief	Start play song
 *
 * @attention	When the song is played, it will run to the end and repeat from the beginning,
 * or play song when it paused
 *
 * @return	None
 */
void bsp_dfplayer_play();

/**
 * @brief  Play the selected song by number
 *
 * @param[in]	num_song	Number of song in folder
 *
 * @attention	None
 *
 * @return		None
 */
void bsp_dfplayer_play_track(uint8_t num_song);

/**
 * @brief	Pause song
 *
 * @attention	None
 *
 * @return		None
 */
void bsp_dfplayer_pause();

/**
 * @brief	Play the next song
 *
 * @attention	None
 *
 * @return		None
 */
void bsp_dfplayer_next_song();

/**
 * @brief	Play the previous song
 *
 * @attention	None
 *
 * @return		None
 */
void bsp_dfplayer_previous_song();

/**
 * @brief	Increase the current volume song 1 unit
 *
 * @attention	None
 *
 * @return		None
 */
void bsp_dfplayer_increase_volume();

/**
 * @brief	Decrease the current volume song 1 unit
 *
 * @attention	None
 *
 * @return		None
 */
void bsp_dfplayer_decrease_volume();

/**
 * @brief	Set the volume for DFPlayer
 *
 * @param[in]	volume		Volume value
 *
 * @attention	Volume from 0 to 30
 *
 * @return		None
 */
void bsp_dfplayer_set_volume(uint16_t volume);

/* Query the System Parameters------------------------------------------*/

/**
 * @brief	Get volume
 *
 * @attention	None
 *
 * @return		None
 */
void bsp_dfplayer_get_volume();

/**
 * @brief	Check the TF Card is on line
 *
 * @attention	The frame data must be [7E FF 06 3F 00 00 02 xx xx EF]
 *
 * @return		None
 */
void bsp_dfplayer_select_tf();

/**
 * @brief	Get frame data from DFPlayer
 *
 * @param[in]	receive_buf		Store data
 *
 * @attention	None
 *
 * @return		None
 */
uint16_t bsp_dfplayer_get_data();

/**
 * @brief	Enable DAC
 *
 * @attention	None
 *
 * @return		None
 */
void bsp_dfplayer_enable_dac();

/**
 * @brief	Disable DAC
 *
 * @attention	None
 *
 * @return		None
 */
void bsp_dfplayer_disable_dac();

#endif

/* End of file -------------------------------------------------------- */
