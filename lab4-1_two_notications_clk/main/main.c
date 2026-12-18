/****************************************************************************
 * Copyright (C) 2020 by Fabrice Muller                                     *
 *                                                                          *
 * This file is useful for ESP32 Design course.                             *
 *                                                                          *
 ****************************************************************************/

/**
 * @file lab3-1_main.c
 * @author Fabrice Muller
 * @date 6 Oct. 2026
 * @brief File containing the lab3-1 of Part 3.
 *
 * @see https://github.com/fmuller-pns/esp32-vscode-project-template
 */

#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "my_helper_fct.h"
#define TABLE_SIZE 4300
#define MAX_SEM 2
#define INITIAL_VALUE 0

TaskHandle_t xIncTabTask;
TaskHandle_t xDecTabTask;

int Table[TABLE_SIZE];

void vTaskTimer(void *pvParameters) {
    TickType_t xLastWakeTime = xTaskGetTickCount();
    const TickType_t xFrequency = pdMS_TO_TICKS(250);


	for (;;) {

		COMPUTE_IN_TIME_MS(20);

		DISPLAYC(COLOR_PURPLE, "Task Timer: give Clk to IncTable");

		xTaskNotifyGive(xIncTabTask);
		DISPLAYC(COLOR_PURPLE, "Task Timer: give Clk to IncTable2");
		xTaskNotifyGive(xIncTabTask);

		DISPLAYC(COLOR_PURPLE, "Task Timer: give Clk to DecTable");

		xTaskNotifyGive(xDecTabTask);

		vTaskDelayUntil(&xLastWakeTime, xFrequency);

	}
}



void vTaskIncTable(void *pvParameters) {
        int constNumber = (int)pvParameters;
        int ActivationNumber = 0;


		for (;;) {
			uint32_t notifCount = ulTaskNotifyTake(pdFALSE, portMAX_DELAY);
			if (ActivationNumber == 0) {
			DISPLAYC(COLOR_OLIVE, "Task IncTable is starting computation");
			for (int index = 0; index < TABLE_SIZE; index++) {
				COMPUTE_IN_TIME_US(12);
				Table[index] = Table[index] + constNumber;
			}
		ActivationNumber = 4;
		DISPLAYC(COLOR_OLIVE, "Task IncTable is ending computation");
		} else {
			ActivationNumber = ActivationNumber - 1;
			DISPLAYC(COLOR_OLIVE, "Task IncTable is decrementing NbActivations: %d", ActivationNumber);
		}
	}
}

void vTaskDecTable(void *pvParameters) {
    for (;;) {

    uint32_t notifCount = ulTaskNotifyTake(pdFALSE, portMAX_DELAY);

	DISPLAYC(COLOR_MAGENTA, "Task DecTable is starting computation");
	for (int index = 0; index < TABLE_SIZE; index++) {
		COMPUTE_IN_TIME_US(12);
		Table[index] = Table[index] - 1;
	}
	DISPLAYC(COLOR_MAGENTA, "Task DecTable is ending computation");
	}
}




void app_main(void) {
        for(int i = 0; i < TABLE_SIZE; i++) {
        Table[i] = i;
        }

		int constNumberForInc = 5; 
		
		vTaskSuspendAll();
		xTaskCreatePinnedToCore(vTaskTimer, "Timer", 4096, NULL, 5, NULL, 0);
		xTaskCreatePinnedToCore(vTaskIncTable,"IncTable", 4096, (void *)constNumberForInc, 3, &xIncTabTask, 0);
		xTaskCreatePinnedToCore(vTaskDecTable,"DecTable", 4096, NULL, 4, &xDecTabTask, 1);
		xTaskResumeAll();

}
