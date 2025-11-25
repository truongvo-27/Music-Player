################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/board_support_package/bsp_button.c \
../Core/Src/board_support_package/bsp_dfplayer.c 

OBJS += \
./Core/Src/board_support_package/bsp_button.o \
./Core/Src/board_support_package/bsp_dfplayer.o 

C_DEPS += \
./Core/Src/board_support_package/bsp_button.d \
./Core/Src/board_support_package/bsp_dfplayer.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/board_support_package/%.o Core/Src/board_support_package/%.su Core/Src/board_support_package/%.cyclo: ../Core/Src/board_support_package/%.c Core/Src/board_support_package/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F411xE -c -I../Core/Inc -I../Drivers/CMSIS_DSP/Include -I../Drivers/CMSIS_DSP/PrivateInclude -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../Core/Inc/application -I../Core/Inc/board_support_package -I../Core/Inc/device_drivers -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-board_support_package

clean-Core-2f-Src-2f-board_support_package:
	-$(RM) ./Core/Src/board_support_package/bsp_button.cyclo ./Core/Src/board_support_package/bsp_button.d ./Core/Src/board_support_package/bsp_button.o ./Core/Src/board_support_package/bsp_button.su ./Core/Src/board_support_package/bsp_dfplayer.cyclo ./Core/Src/board_support_package/bsp_dfplayer.d ./Core/Src/board_support_package/bsp_dfplayer.o ./Core/Src/board_support_package/bsp_dfplayer.su

.PHONY: clean-Core-2f-Src-2f-board_support_package

