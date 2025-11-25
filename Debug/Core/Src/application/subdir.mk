################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/application/sys_input.c \
../Core/Src/application/sys_player_manager.c \
../Core/Src/application/system_manager.c 

OBJS += \
./Core/Src/application/sys_input.o \
./Core/Src/application/sys_player_manager.o \
./Core/Src/application/system_manager.o 

C_DEPS += \
./Core/Src/application/sys_input.d \
./Core/Src/application/sys_player_manager.d \
./Core/Src/application/system_manager.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/application/%.o Core/Src/application/%.su Core/Src/application/%.cyclo: ../Core/Src/application/%.c Core/Src/application/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F411xE -c -I../Core/Inc -I../Drivers/CMSIS_DSP/Include -I../Drivers/CMSIS_DSP/PrivateInclude -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../Core/Inc/application -I../Core/Inc/board_support_package -I../Core/Inc/device_drivers -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-application

clean-Core-2f-Src-2f-application:
	-$(RM) ./Core/Src/application/sys_input.cyclo ./Core/Src/application/sys_input.d ./Core/Src/application/sys_input.o ./Core/Src/application/sys_input.su ./Core/Src/application/sys_player_manager.cyclo ./Core/Src/application/sys_player_manager.d ./Core/Src/application/sys_player_manager.o ./Core/Src/application/sys_player_manager.su ./Core/Src/application/system_manager.cyclo ./Core/Src/application/system_manager.d ./Core/Src/application/system_manager.o ./Core/Src/application/system_manager.su

.PHONY: clean-Core-2f-Src-2f-application

