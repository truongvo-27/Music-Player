/**
 * @file       dfplayer.h
 * @copyright  Copyright (C) 2019 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    1.0.0
 * @date       2025-08-11
 * @author     Truong Vo
 *
 * @brief      Driver for dfplayer
 *
 * @note	   None
 * @example    None
 */

/* Define to prevent recursive inclusion ------------------------------ */
#ifndef __DFPLAYER_H
#define __DFPLAYER_H

/* Includes ----------------------------------------------------------- */
#include "stm32f4xx.h"

/* Public defines ----------------------------------------------------- */

#define DATA_SIZE					10
#define DEFAULT_VOLUME				20

#define DFPLAYER_NEXT_SONG			(0x01)
#define DFPLAYER_PREVIOUS_SONG		(0x02)
#define DFPLAYER_INCREASE_VOLUME	(0x04)
#define DFPLAYER_DECREASE_VOLUME	(0x05)
#define DFPLAYER_SET_VOLUME			(0x06)
#define DFPLAYER_RESET				(0x0C)
#define DFPLAYER_PLAY				(0x0D)
#define DFPLAYER_PAUSE				(0x0E)
#define DFPLAYER_PLAY_TRACK			(0x0F)
#define DFPLAYER_DAC				(0x1A)
#define DFPLAYER_GET_VOLUME			(0x43)

/* Public enumerate/structure ----------------------------------------- */
/**
 * @brief	Return codes for DFPlayer APIs (0 = success; negative = error)
 */
typedef enum
{
	DFPLAYER_OK		 	= 0,
	DFPLAYER_ERROR	 	= -1,
	DFPLAYER_BUSY	 	= -2,
	DFPLAYER_TIMEOUT	= -3,
	DFPLAYER_ERR_PARA	= -4
}
dfplayer_status_t;

/**
 * @brief	Context object for DFPlayer communication
 */
typedef struct
{
	UART_HandleTypeDef *dfplayer_uart;
	uint16_t checksum;
	uint8_t data_format[DATA_SIZE];
	uint8_t receive_buf[DATA_SIZE];
}
dfplayer_t;

/* Public macros ------------------------------------------------------ */
/* Public variables --------------------------------------------------- */


/* Public function prototypes ----------------------------------------- */
/**
 * @brief	Initialize a DFPlayer
 *
 * @param[in]	dfplayer		Pointer to a DFPlayer
 * @param[in]	data_format		Pointer to the DFPlayer frame template
 * @param[in]	data_size		Size of the frame template
 * @param[in]	dfplayer_uart	HAL UART handle
 *
 * @attention	Initialize frame template = {0x7E, 0xFF, 0x06, (0x00), 0x00, (0x00), (0x00), (0x00), (0x00), 0xEF}
 *
 * @return		None
 */
void dfplayer_init(dfplayer_t *dfplayer, uint8_t *data_format, uint8_t data_size, UART_HandleTypeDef* dfplayer_uart);

/* Directly send commands, no parameters returned-----------------------*/

/**
 * @brief	Start play song
 *
 * @param[in]	dfplayer	Pointer to a DFPlayer
 *
 * @attention	When the song is played, it will run to the end and repeat from the beginning
 * or play song when it paused
 *
 * @return	None
 */
void dfplayer_play(dfplayer_t *dfplayer);

/**
 * @brief  Play the selected song by number
 *
 * @param[in]	dfplayer	Pointer to a DFPlayer
 * @param[in]	num_song	Number of song in folder
 *
 * @attention	None
 *
 * @return		None
 */
void dfplayer_play_track(dfplayer_t *dfplayer, uint8_t num_song);

/**
 * @brief	Pause song
 *
 * @param[in]	dfplayer	Pointer to a DFPlayer
 *
 * @attention	None
 *
 * @return		None
 */
void dfplayer_pause(dfplayer_t *dfplayer);

/**
 * @brief	Play the next song
 *
 * @param[in]	dfplayer	Pointer to a DFPlayer
 *
 * @attention	None
 *
 * @return		None
 */
void dfplayer_next_song(dfplayer_t *dfplayer);

/**
 * @brief	Play the previous song
 *
 * @param[in]	dfplayer	Pointer to a DFPlayer
 *
 * @attention	None
 *
 * @return		None
 */
void dfplayer_previous_song(dfplayer_t *dfplayer);

/**
 * @brief	Increase the current volume song 1 unit
 *
 * @param[in]	dfplayer	Pointer to a DFPlayer
 *
 * @attention	None
 *
 * @return		None
 */
void dfplayer_increase_volume(dfplayer_t *dfplayer);

/**
 * @brief	Decrease the current volume song 1 unit
 *
 * @param[in]	dfplayer	Pointer to a DFPlayer
 *
 * @attention	None
 *
 * @return		None
 */
void dfplayer_decrease_volume(dfplayer_t *dfplayer);

/**
 * @brief	Set the volume for DFPlayer
 *
 * @param[in]	dfplayer	Pointer to a DFPlayer
 * @param[in]	volume		Volume value
 *
 * @attention	Volume from 0 to 30
 *
 * @return		None
 */
void dfplayer_set_volume(dfplayer_t *dfplayer, uint16_t volume);

/* Query the System Parameters------------------------------------------*/

/**
 * @brief	Get volume
 *
 * @param[in]	dfplayer	Pointer to a DFPlayer
 *
 * @attention	None
 *
 * @return		None
 */
void dfplayer_get_volume(dfplayer_t *dfplayer);

/**
 * @brief	Check the TF Card is on line
 *
 * @param[in]	dfplayer	Pointer to a DFPlayer
 *
 * @attention	The frame data must be [7E FF 06 3F 00 00 02 xx xx EF]
 *
 * @return		None
 */
void dfplayer_check_tf(dfplayer_t *dfplayer);

/**
 * @brief	Get frame data from DFPlayer
 *
 * @param[in]	dfplayer		Pointer to a DFPlayer
 * @param[in]	receive_buf		Store data
 *
 * @attention	None
 *
 * @return		None
 */
uint16_t dfplayer_get_data(dfplayer_t *dfplayer);

/**
 * @brief	Enable DAC
 *
 * @param[in]	dfplayer		Pointer to a DFPlayer
 *
 * @attention	None
 *
 * @return		None
 */
void dfplayer_enable_dac(dfplayer_t *dfplayer);


/**
 * @brief	Disable DAC
 *
 * @param[in]	dfplayer		Pointer to a DFPlayer
 *
 * @attention	None
 *
 * @return		None
 */
void dfplayer_disable_dac(dfplayer_t *dfplayer);

/**
 * @brief	Select SD Card to store song
 *
 * @param[in]	dfplayer		Pointer to a DFPlayer
 *
 * @attention	None
 *
 * @return		None
 */
void dfplayer_select_sd(dfplayer_t *dfplayer);


/**
 * @brief	Reset DFplayer
 *
 * @param[in]	dfplayer	Pointer to a DFPlayer
 *
 * @attention	None
 *
 * @return		None
 */
 void dfplayer_reset(dfplayer_t *dfplayer);

#endif

/* End of file -------------------------------------------------------- */
