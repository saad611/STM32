#include "main.h"
#include "cmsis_os.h"
#include "wifi_task.h"
#include "mqtt_task.h"
#include "sensor_task.h"

void SystemClock_Config(void);

int main(void)
{
  HAL_Init();
  SystemClock_Config();
  
  MX_GPIO_Init();
  MX_USART2_UART_Init();
  MX_ADC1_Init();
  
  osKernelInitialize();
  wifi_task_init();
  mqtt_task_init();
  sensor_task_init();
  osKernelStart();

  while (1) {}
}
