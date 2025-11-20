################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../dal/dal_gps.c 

OBJS += \
./dal/dal_gps.o 

C_DEPS += \
./dal/dal_gps.d 


# Each subdirectory must supply rules for building sources it contributes
dal/%.o dal/%.su dal/%.cyclo: ../dal/%.c dal/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I"E:/GEOTECH/gps_v1/dal" -I"E:/GEOTECH/gps_v1/app" -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-dal

clean-dal:
	-$(RM) ./dal/dal_gps.cyclo ./dal/dal_gps.d ./dal/dal_gps.o ./dal/dal_gps.su

.PHONY: clean-dal

