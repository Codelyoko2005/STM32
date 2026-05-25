################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../CMSIS/CM3/DeviceSupport/ST/STM32F10x/system_stm32f10x.c 

OBJS += \
./CMSIS/CM3/DeviceSupport/ST/STM32F10x/system_stm32f10x.o 

C_DEPS += \
./CMSIS/CM3/DeviceSupport/ST/STM32F10x/system_stm32f10x.d 


# Each subdirectory must supply rules for building sources it contributes
CMSIS/CM3/DeviceSupport/ST/STM32F10x/%.o CMSIS/CM3/DeviceSupport/ST/STM32F10x/%.su CMSIS/CM3/DeviceSupport/ST/STM32F10x/%.cyclo: ../CMSIS/CM3/DeviceSupport/ST/STM32F10x/%.c CMSIS/CM3/DeviceSupport/ST/STM32F10x/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F1 -DSTM32F103C6Tx -c -I../Inc -I"C:/Users/lvh/Local/ST/LocalProj/TIM3_InputCapture/CMSIS/CM3/CoreSupport" -I"C:/Users/lvh/Local/ST/LocalProj/TIM3_InputCapture/CMSIS/CM3/DeviceSupport/ST/STM32F10x" -I"C:/Users/lvh/Local/ST/LocalProj/TIM3_InputCapture/STM32F10x_StdPeriph_Driver/inc" -I"C:/Users/lvh/Local/ST/LocalProj/TIM3_InputCapture/Inc" -O0 -ffunction-sections -fdata-sections -Wall -DUSE_STDPERIPH_DRIVER -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-CMSIS-2f-CM3-2f-DeviceSupport-2f-ST-2f-STM32F10x

clean-CMSIS-2f-CM3-2f-DeviceSupport-2f-ST-2f-STM32F10x:
	-$(RM) ./CMSIS/CM3/DeviceSupport/ST/STM32F10x/system_stm32f10x.cyclo ./CMSIS/CM3/DeviceSupport/ST/STM32F10x/system_stm32f10x.d ./CMSIS/CM3/DeviceSupport/ST/STM32F10x/system_stm32f10x.o ./CMSIS/CM3/DeviceSupport/ST/STM32F10x/system_stm32f10x.su

.PHONY: clean-CMSIS-2f-CM3-2f-DeviceSupport-2f-ST-2f-STM32F10x

