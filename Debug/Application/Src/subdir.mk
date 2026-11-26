################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
../Application/Src/AlarmController.cpp \
../Application/Src/InputTask.cpp \
../Application/Src/LedIndicator.cpp \
../Application/Src/LogicTask.cpp \
../Application/Src/OledDisplay.cpp \
../Application/Src/OutputTask.cpp \
../Application/Src/UserButton.cpp 

OBJS += \
./Application/Src/AlarmController.o \
./Application/Src/InputTask.o \
./Application/Src/LedIndicator.o \
./Application/Src/LogicTask.o \
./Application/Src/OledDisplay.o \
./Application/Src/OutputTask.o \
./Application/Src/UserButton.o 

CPP_DEPS += \
./Application/Src/AlarmController.d \
./Application/Src/InputTask.d \
./Application/Src/LedIndicator.d \
./Application/Src/LogicTask.d \
./Application/Src/OledDisplay.d \
./Application/Src/OutputTask.d \
./Application/Src/UserButton.d 


# Each subdirectory must supply rules for building sources it contributes
Application/Src/%.o Application/Src/%.su Application/Src/%.cyclo: ../Application/Src/%.cpp Application/Src/subdir.mk
	arm-none-eabi-g++ "$<" -mcpu=cortex-m4 -std=gnu++14 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F401xE -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Middlewares/Third_Party/FreeRTOS/Source/include -I../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 -I../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM4F -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I"D:/STM32_Projects/AleRTOS/Application/Inc" -O0 -ffunction-sections -fdata-sections -fno-exceptions -fno-rtti -fno-use-cxa-atexit -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Application-2f-Src

clean-Application-2f-Src:
	-$(RM) ./Application/Src/AlarmController.cyclo ./Application/Src/AlarmController.d ./Application/Src/AlarmController.o ./Application/Src/AlarmController.su ./Application/Src/InputTask.cyclo ./Application/Src/InputTask.d ./Application/Src/InputTask.o ./Application/Src/InputTask.su ./Application/Src/LedIndicator.cyclo ./Application/Src/LedIndicator.d ./Application/Src/LedIndicator.o ./Application/Src/LedIndicator.su ./Application/Src/LogicTask.cyclo ./Application/Src/LogicTask.d ./Application/Src/LogicTask.o ./Application/Src/LogicTask.su ./Application/Src/OledDisplay.cyclo ./Application/Src/OledDisplay.d ./Application/Src/OledDisplay.o ./Application/Src/OledDisplay.su ./Application/Src/OutputTask.cyclo ./Application/Src/OutputTask.d ./Application/Src/OutputTask.o ./Application/Src/OutputTask.su ./Application/Src/UserButton.cyclo ./Application/Src/UserButton.d ./Application/Src/UserButton.o ./Application/Src/UserButton.su

.PHONY: clean-Application-2f-Src

