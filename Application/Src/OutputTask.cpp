#include "OutputTask.h"
#include "LedIndicator.hpp"
#include "main.h"
#include "AlarmState.hpp"
#include "cmsis_os2.h"
#include "OledDisplay.hpp"
#include <cstdint>

extern "C" {
    extern I2C_HandleTypeDef hi2c1;
}

extern "C" void OutputTask_Run(osMessageQueueId_t stateQueue)
{
	LedIndicator led(LED_GPIO_Port, LED_Pin);

	static OledDisplay oled(&hi2c1);

	AlarmState currentState = AlarmState::Inactive;

	led.turnOff();

	uint32_t receivedState = 0;
	osDelay(100);
	bool oledReady = oled.init();

	if(oledReady)
	{
		oledReady = oled.showState(currentState);
	}

	while(true)
	{

		 bool stateChanged = false;

		while(osMessageQueueGet(stateQueue, &receivedState, nullptr,0) == osOK)
		{
			if(receivedState <= static_cast<uint32_t>(AlarmState::Alert))
			{
				AlarmState newState = static_cast<AlarmState>(receivedState);

				if(newState != currentState)
				{
					currentState = newState;
					stateChanged = true;
				}
			}
		}

		if(stateChanged && oledReady) oledReady = oled.showState(currentState);


		switch(currentState)
		{
			case AlarmState::Inactive:
				led.turnOff();
				osDelay(100);
				break;

			case AlarmState::Active:
				led.toggle();
				osDelay(500);
				break;

			case AlarmState::Alert:
				led.toggle();
				osDelay(100);
				break;
		}
	}


}
