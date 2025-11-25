/**
 * @file       dfplayer.c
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

/* Includes ----------------------------------------------------------- */
#include "dfplayer.h"

/* Private defines ---------------------------------------------------- */
/* Private enumerate/structure ---------------------------------------- */
/* Private macros ----------------------------------------------------- */
/* Public variables --------------------------------------------------- */
/* Private variables -------------------------------------------------- */
/* Private function prototypes ---------------------------------------- */

/**
 * @brief	Send UART polling
 *
 * @param[in]	dfplayer	Pointer to a DFPlayer
 *
 * @attention	None
 *
 * @return		None
 */
static void dfplayer_send_uart(dfplayer_t *dfplayer);

/**
 * @brief	Calculate checksum
 *
 * @param[in]	buf		The frame data format
 *
 * @attention	None
 *
 * @return		checksum
 */
static uint16_t dfplayer_calculate_checksum(uint8_t *buf);

/**
 * @brief	Convert to big-endian format and store it in buf
 *
 * @param[in]	buf		The frame data format
 *
 * @attention	None
 *
 * @return		None
 */
static void dfplayer_bigendian(uint8_t *buf, uint16_t data);

/**
 * @brief	Fill checksum in the frame data format
 *
 * @param[in]	dfplayer	Pointer to a DFPlayer
 *
 * @attention	None
 *
 * @return		None
 */
static void dfplayer_fill_checksum(dfplayer_t *dfplayer);

/**
 * @brief	Send command by UART
 *
 * @param[in]	dfplayer	Pointer to a DFPlayer
 * @param[in]	cmd			DFPlayer command code
 * @param[in]	para_high	High byte of the 16-bit parameter
 * @param[in]	para_low	Low byte of the 16-bit parameter
 * @param[in]	feedback	0x00 = no feedback, 0x01 = request feedback
 *
 * @attention	None
 *
 * @return		None
 */
static void dfplayer_send_cmd(dfplayer_t *dfplayer, uint8_t cmd, uint8_t para_high, uint8_t para_low, uint8_t feedback);

/**
 * @brief	Receive format data by UART
 *
 * @param[in]	dfplayer		Pointer to a DFPlayer
 * @param[in]	receive_buf		Store format data
 *
 * @attention	None
 *
 * @return		None
 */
static void dfplayer_receive_uart(dfplayer_t *dfplayer);


/* Function definitions ----------------------------------------------- */

void dfplayer_init(dfplayer_t *dfplayer, uint8_t *data_format, uint8_t data_size, UART_HandleTypeDef* dfplayer_uart)
{
	// Check valid paremeters
	if ((dfplayer == NULL) || (data_format == NULL) || (data_size != DATA_SIZE)  || (dfplayer_uart == NULL))
	{
		return;
	}

	// Standard data format before sending
	// data_format[DATA_SIZE] = {0x7E, 0xFF, 0x06, (0x00), 0x00, (0x00), (0x00), (0x00), (0x00), 0xEF}
	// Byte has () is byte need to fill, default is 0x00
	uint8_t count = 0;
	for (count = 0; count < DATA_SIZE; count++)
	{
		dfplayer->data_format[count] = *(data_format + count);
	}

	dfplayer->dfplayer_uart = dfplayer_uart;



}

void dfplayer_play(dfplayer_t *dfplayer)
{
	dfplayer_send_cmd(dfplayer, DFPLAYER_PLAY, 0, 0, 0);
}

void dfplayer_pause(dfplayer_t *dfplayer)
{
	dfplayer_send_cmd(dfplayer, DFPLAYER_PAUSE, 0, 0, 0);
}

void dfplayer_next_song(dfplayer_t *dfplayer)
{
	dfplayer_send_cmd(dfplayer, DFPLAYER_NEXT_SONG, 0, 0, 0);
}

void dfplayer_previous_song(dfplayer_t *dfplayer)
{
	dfplayer_send_cmd(dfplayer, DFPLAYER_PREVIOUS_SONG, 0, 0, 0);
}

void dfplayer_play_track(dfplayer_t *dfplayer, uint8_t num_song)
{
	dfplayer_send_cmd(dfplayer, DFPLAYER_PLAY_TRACK, 1, num_song, 0);
}

void dfplayer_increase_volume(dfplayer_t *dfplayer)
{
	dfplayer_send_cmd(dfplayer, DFPLAYER_INCREASE_VOLUME, 0, 0, 0);
}

void dfplayer_decrease_volume(dfplayer_t *dfplayer)
{
	dfplayer_send_cmd(dfplayer, DFPLAYER_DECREASE_VOLUME, 0, 0, 0);
}

void dfplayer_get_volume(dfplayer_t *dfplayer)
{
	dfplayer_send_cmd(dfplayer, DFPLAYER_GET_VOLUME, 0, 0, 0);
}

void dfplayer_set_volume(dfplayer_t *dfplayer, uint16_t volume)
{
	// Volume specified must be 0-30
	if (volume > 30)
	{
		return;
	}

	uint8_t volume1 = volume >> 8;
	uint8_t volume2 = volume;
	dfplayer_send_cmd(dfplayer, DFPLAYER_SET_VOLUME, volume1, volume2, 0);
}

void dfplayer_check_tf(dfplayer_t *dfplayer)
{
	dfplayer_send_cmd(dfplayer, 0x3F, 0x00, 0x02, 0);
}

void dfplayer_reset_module(dfplayer_t *dfplayer)
{
	dfplayer_send_cmd(dfplayer, DFPLAYER_RESET, 0, 0, 0);
}

void dfplayer_enable_dac(dfplayer_t *dfplayer)
{
	dfplayer_send_cmd(dfplayer, DFPLAYER_DAC, 0, 0, 0);
}

void dfplayer_disable_dac(dfplayer_t *dfplayer)
{
	dfplayer_send_cmd(dfplayer, DFPLAYER_DAC, 0, 1, 0);
}

uint16_t dfplayer_get_data(dfplayer_t *dfplayer)
{
	dfplayer_receive_uart(dfplayer);
//	HAL_Delay(10);

	if (dfplayer->receive_buf[3] == 0x3D)
	{
		uint8_t data_high = dfplayer->receive_buf[5];
		uint8_t data_low = dfplayer->receive_buf[6];

		return (uint16_t)((data_high << 8) | data_low);
	}

	return 0;
}

void dfplayer_select_sd(dfplayer_t *dfplayer)
{
	dfplayer_send_cmd(dfplayer, 0x09, 0, 1, 0);
}

/* Private definitions ----------------------------------------------- */

static void dfplayer_send_uart(dfplayer_t *dfplayer)
{
	HAL_UART_Transmit(dfplayer->dfplayer_uart, dfplayer->data_format, sizeof(dfplayer->data_format), 100);
}

static uint16_t dfplayer_calculate_checksum(uint8_t *buf)
{
	uint8_t count;
	uint16_t checksum = 0;
	for (count = 1; count < 7; count++)
	{
		checksum += *(buf + count);
	}

	return (uint16_t)(0 - checksum);
}

static void dfplayer_bigendian(uint8_t *buf, uint16_t data)
{
	*buf = (uint8_t)(data>>8); //0x1234 -> 0x0012, (uint8_t)0x0012 = 0x12
	*(buf + 1) = (uint8_t)data;
}

static void dfplayer_fill_checksum(dfplayer_t *dfplayer)
{
	uint16_t checksum = dfplayer_calculate_checksum(dfplayer->data_format);
	dfplayer_bigendian(dfplayer->data_format + 7, checksum);
}

static void dfplayer_send_cmd(dfplayer_t *dfplayer, uint8_t cmd, uint8_t para_high, uint8_t para_low, uint8_t feedback)
{
	*(dfplayer->data_format + 3) = cmd;

	// If parameters are not required, enter 0
	*(dfplayer->data_format + 5) = para_high;
	*(dfplayer->data_format + 6) = para_low;

	// Feedback
	*(dfplayer->data_format + 4) = feedback;

	// Fill checksum after full 6 byte need to calculate checksum
	dfplayer_fill_checksum(dfplayer);

	// Transmit buffer by UART
	dfplayer_send_uart(dfplayer);
}

static void dfplayer_receive_uart(dfplayer_t *dfplayer)
{
	HAL_UART_Receive(dfplayer->dfplayer_uart, dfplayer->receive_buf, 10, 100);
//	HAL_UART_Receive_IT(dfplayer->dfplayer_uart, dfplayer->receive_buf, 10);
}

void dfplayer_reset(dfplayer_t *dfplayer)
{
	dfplayer_send_cmd(dfplayer, 0x0C, 0, 0, 0);

	for (uint32_t i = 0; i < 100000; i++);
}
/* End of file -------------------------------------------------------- */
