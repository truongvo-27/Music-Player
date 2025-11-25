/**
 * @file       bsp_dfplayer.c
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

/* Includes ----------------------------------------------------------- */
#include "bsp_dfplayer.h"

/* Private defines ---------------------------------------------------- */
/* Private enumerate/structure ---------------------------------------- */
/* Private macros ----------------------------------------------------- */
/* Public variables --------------------------------------------------- */

/* Private variables -------------------------------------------------- */
static uint8_t data_format[DATA_SIZE] = {0x7E, 0xFF, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xEF};
volatile static uint8_t receive_buf[10];
static dfplayer_t dfplayer;

/* Private function prototypes ---------------------------------------- */
extern UART_HandleTypeDef huart2;

/* Function definitions ----------------------------------------------- */
void bsp_dfplayer_init()
{
	dfplayer_init(&dfplayer, data_format, DATA_SIZE, &huart2);
    dfplayer_reset(&dfplayer);
	dfplayer_select_sd(&dfplayer);
	for (uint32_t i = 0; i < 100000; i++);
	dfplayer_set_volume(&dfplayer, DEFAULT_VOLUME);
	for (uint32_t i = 0; i < 100000; i++);
}

void bsp_dfplayer_play()
{
	dfplayer_play(&dfplayer);
}

void bsp_dfplayer_play_track(uint8_t num_song)
{
	dfplayer_play_track(&dfplayer, num_song);
}

void bsp_dfplayer_pause()
{
	dfplayer_pause(&dfplayer);
}

void bsp_dfplayer_next_song()
{
	dfplayer_next_song(&dfplayer);
}

void bsp_dfplayer_previous_song()
{
	dfplayer_previous_song(&dfplayer);
}

void bsp_dfplayer_increase_volume()
{
	dfplayer_increase_volume(&dfplayer);
}

void bsp_dfplayer_decrease_volume()
{
	dfplayer_decrease_volume(&dfplayer);
}

void bsp_dfplayer_set_volume(uint16_t volume)
{
	dfplayer_set_volume(&dfplayer, volume);
}

void bsp_dfplayer_get_volume()
{
	dfplayer_get_volume(&dfplayer);
}

void bsp_dfplayer_select_tf()
{
	dfplayer_select_tf(&dfplayer);
}

uint16_t bsp_dfplayer_get_data()
{
	return dfplayer_get_data(&dfplayer);
}

void bsp_dfplayer_enable_dac()
{
	dfplayer_enable_dac(&dfplayer);
}

void bsp_dfplayer_disable_dac()
{
	dfplayer_disable_dac(&dfplayer);
}

/* Private definitions ----------------------------------------------- */
/* End of file -------------------------------------------------------- */
