/**
 * @file       system_manager.h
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

/* Define to prevent recursive inclusion ------------------------------ */
#ifndef __SYSTEM_MANAGER_H
#define __SYSTEM_MANAGER_H

/* Includes ----------------------------------------------------------- */
#include "stm32f4xx_hal.h"
#include "sys_input.h"
#include "sys_player_manager.h"
// #include "sys_display_manager.h"
// #include "sys_audio_visualizer.h"
// #include "sys_power_manager.h"

/* Public defines ----------------------------------------------------- */
/* Public enumerate/structure ----------------------------------------- */
/* Public macros ------------------------------------------------------ */
/* Public variables --------------------------------------------------- */
/* Public function prototypes ----------------------------------------- */
/**
 * @brief         System start Initilization
 * 
 * @return        None
 */
void system_manager_init (void);

/**
 * @brief         System control
 * 
 * @return        None
 */
void system_manager_output (void);
#endif // __SYSTEM_MANAGER_H
/* End of file -------------------------------------------------------- */
