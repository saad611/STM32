#include "wifi_task.h"
#include "cmsis_os.h"
#include "usart.h"
#include <string.h>
#include <stdio.h>

osThreadId_t wifiTaskHandle;

void wifi_send_cmd(const char *cmd, uint32_t delay_ms)
{
  HAL_UART_Transmit(&huart2, (uint8_t *)cmd, strlen(cmd), 100);
  HAL_UART_Transmit(&huart2, (uint8_t *)"\r\n", 2, 100);
  osDelay(delay_ms);
}

void wifi_task(void *argument)
{
  wifi_send_cmd("AT", 500);
  wifi_send_cmd("AT+CWMODE=1", 500);
  wifi_send_cmd("AT+CWJAP=\"YourSSID\",\"YourPASS\"", 5000);
  
  for(;;)
  {
    wifi_send_cmd("AT+PING=\"192.168.1.1\"", 2000);
    osDelay(10000);
  }
}

void wifi_task_init(void)
{
  const osThreadAttr_t wifiTaskAttr = {
    .name = "wifiTask",
    .priority = (osPriority_t) osPriorityNormal,
    .stack_size = 512 * 4
  };
  wifiTaskHandle = osThreadNew(wifi_task, NULL, &wifiTaskAttr);
}
