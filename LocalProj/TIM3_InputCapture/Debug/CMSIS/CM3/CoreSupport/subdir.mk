################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../CMSIS/CM3/CoreSupport/core_cm3.c 

OBJS += \
./CMSIS/CM3/CoreSupport/core_cm3.o 

C_DEPS += \
./CMSIS/CM3/CoreSupport/core_cm3.d 


# Each subdirectory must supply rules for building sources it contributes
CMSIS/CM3/CoreSupport/%.o CMSIS/CM3/CoreSupport/%.su CMSIS/CM3/CoreSupport/%.cyclo: ../CMSIS/CM3/CoreSupport/%.c CMSIS/CM3/CoreSupport/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F1 -DSTM32F103C6Tx -c -I../Inc -I"C:/Users/lvh/Local/ST/LocalProj/TIM3_InputCapture/CMSIS/CM3/CoreSupport" -I"C:/Users/lvh/Local/ST/LocalProj/TIM3_InputCapture/CMSIS/CM3/DeviceSupport/ST/STM32F10x" -I"C:/Users/lvh/Local/ST/LocalProj/TIM3_InputCapture/STM32F10x_StdPeriph_Driver/inc" -I"C:/Users/lvh/Local/ST/LocalProj/TIM3_InputCapture/Inc" -O0 -ffunction-sections -fdata-sections -Wall -DUSE_STDPERIPH_DRIVER -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-CMSIS-2f-CM3-2f-CoreSupport

clean-CMSIS-2f-CM3-2f-CoreSupport:
	-$(RM) ./CMSIS/CM3/CoreSupport/core_cm3.cyclo ./CMSIS/CM3/CoreSupport/core_cm3.d ./CMSIS/CM3/CoreSupport/core_cm3.o ./CMSIS/CM3/CoreSupport/core_cm3.su

.PHONY: clean-CMSIS-2f-CM3-2f-CoreSupport

