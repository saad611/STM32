#include "sensor_task.h"
#include "cmsis_os.h"
#include "adc.h"
#include <stdio.h>

osThreadId_t sensorTaskHandle;
float sensor_value = 0;

void sensor_task(void *argument)
{
  for(;;)
  {
    HAL_ADC_Start(&hadc1);
    HAL_ADC_PollForConversion(&hadc1, 100);
    uint32_t val = HAL_ADC_GetValue(&hadc1);
    sensor_value = (val * 3.3f) / 4095.0f;
    HAL_ADC_Stop(&hadc1);
    
    printf("Sensor Voltage: %.2f V\r\n", sensor_value);
    osDelay(2000);
  }
}

void sensor_task_init(void)
{
  const osThreadAttr_t sensorTaskAttr = {
    .name = "sensorTask",
    .priority = (osPriority_t) osPriorityBelowNormal,
    .stack_size = 256 * 4
  };
  sensorTaskHandle = osThreadNew(sensor_task, NULL, &sensorTaskAttr);
}
