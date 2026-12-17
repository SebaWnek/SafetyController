################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../User_code/Src/AT24C32.c \
../User_code/Src/MB85RC256V.c \
../User_code/Src/log.c \
../User_code/Src/power.c \
../User_code/Src/time.c \
../User_code/Src/uart_h7.c \
../User_code/Src/uart_pc.c 

OBJS += \
./User_code/Src/AT24C32.o \
./User_code/Src/MB85RC256V.o \
./User_code/Src/log.o \
./User_code/Src/power.o \
./User_code/Src/time.o \
./User_code/Src/uart_h7.o \
./User_code/Src/uart_pc.o 

C_DEPS += \
./User_code/Src/AT24C32.d \
./User_code/Src/MB85RC256V.d \
./User_code/Src/log.d \
./User_code/Src/power.d \
./User_code/Src/time.d \
./User_code/Src/uart_h7.d \
./User_code/Src/uart_pc.d 


# Each subdirectory must supply rules for building sources it contributes
User_code/Src/%.o User_code/Src/%.su User_code/Src/%.cyclo: ../User_code/Src/%.c User_code/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m0plus -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32C011xx -c -I../Core/Inc -I../Drivers/STM32C0xx_HAL_Driver/Inc -I../Drivers/STM32C0xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32C0xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/sebaw/OneDrive/Robotic arm/Software/C0/SafetyController/User_code/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -ftls-model=local-exec -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-User_code-2f-Src

clean-User_code-2f-Src:
	-$(RM) ./User_code/Src/AT24C32.cyclo ./User_code/Src/AT24C32.d ./User_code/Src/AT24C32.o ./User_code/Src/AT24C32.su ./User_code/Src/MB85RC256V.cyclo ./User_code/Src/MB85RC256V.d ./User_code/Src/MB85RC256V.o ./User_code/Src/MB85RC256V.su ./User_code/Src/log.cyclo ./User_code/Src/log.d ./User_code/Src/log.o ./User_code/Src/log.su ./User_code/Src/power.cyclo ./User_code/Src/power.d ./User_code/Src/power.o ./User_code/Src/power.su ./User_code/Src/time.cyclo ./User_code/Src/time.d ./User_code/Src/time.o ./User_code/Src/time.su ./User_code/Src/uart_h7.cyclo ./User_code/Src/uart_h7.d ./User_code/Src/uart_h7.o ./User_code/Src/uart_h7.su ./User_code/Src/uart_pc.cyclo ./User_code/Src/uart_pc.d ./User_code/Src/uart_pc.o ./User_code/Src/uart_pc.su

.PHONY: clean-User_code-2f-Src

