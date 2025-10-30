#include "mqtt_task.h"
#include "cmsis_os.h"
#include "usart.h"
#include <stdio.h>
#include <string.h>

osThreadId_t mqttTaskHandle;
extern UART_HandleTypeDef huart2;

void mqtt_publish(const char *topic, const char *payload)
{
  char cmd[256];
  sprintf(cmd, "AT+MQTTPUB=\"%s\",\"%s\",0,0", topic, payload);
  HAL_UART_Transmit(&huart2, (uint8_t *)cmd, strlen(cmd), 200);
  HAL_UART_Transmit(&huart2, (uint8_t *)"\r\n", 2, 100);
}

void mqtt_task(void *argument)
{
  HAL_UART_Transmit(&huart2, (uint8_t *)"AT+MQTTCONN=\"broker.hivemq.com\",1883,\"stm32_node\"\r\n", 56, 500);
  osDelay(2000);
  
  for(;;)
  {
    mqtt_publish("stm32/data", "{\"temp\":25.4,\"hum\":61.2}");
    osDelay(5000);
  }
}

void mqtt_task_init(void)
{
  const osThreadAttr_t mqttTaskAttr = {
    .name = "mqttTask",
    .priority = (osPriority_t) osPriorityNormal,
    .stack_size = 512 * 4
  };
  mqttTaskHandle = osThreadNew(mqtt_task, NULL, &mqttTaskAttr);
}
