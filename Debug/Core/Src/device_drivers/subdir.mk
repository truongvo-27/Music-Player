################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/device_drivers/dfplayer.c \
../Core/Src/device_drivers/drv_button.c 

OBJS += \
./Core/Src/device_drivers/dfplayer.o \
./Core/Src/device_drivers/drv_button.o 

C_DEPS += \
./Core/Src/device_drivers/dfplayer.d \
./Core/Src/device_drivers/drv_button.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/device_drivers/%.o Core/Src/device_drivers/%.su Core/Src/device_drivers/%.cyclo: ../Core/Src/device_drivers/%.c Core/Src/device_drivers/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F411xE -c -I../Core/Inc -I../Drivers/CMSIS_DSP/Include -I../Drivers/CMSIS_DSP/PrivateInclude -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../Core/Inc/application -I../Core/Inc/board_support_package -I../Core/Inc/device_drivers -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-device_drivers

clean-Core-2f-Src-2f-device_drivers:
	-$(RM) ./Core/Src/device_drivers/dfplayer.cyclo ./Core/Src/device_drivers/dfplayer.d ./Core/Src/device_drivers/dfplayer.o ./Core/Src/device_drivers/dfplayer.su ./Core/Src/device_drivers/drv_button.cyclo ./Core/Src/device_drivers/drv_button.d ./Core/Src/device_drivers/drv_button.o ./Core/Src/device_drivers/drv_button.su

.PHONY: clean-Core-2f-Src-2f-device_drivers

