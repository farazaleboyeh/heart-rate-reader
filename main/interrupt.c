#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "driver/gpio.h"

#define MAX30102_INTERRUPT_GPIO GPIO_NUM_8

static TaskHandle_t max30102_task_handle = NULL;

static void IRAM_ATTR max30102_isr(void *arg)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE; // No switch needed yet
    vTaskNotifyGiveFromISR(max30102_task_handle, &xHigherPriorityTaskWoken); // Sends a task notification to max30102_task_handle, unblocking the ulTaskNotifyTake() call
    if (xHigherPriorityTaskWoken) // If the awoken task has a higher priority than the presently running one, an immedate context switch is forced
    {
        portYIELD_FROM_ISR(); // Forces an immediate context switch straight into the sensor_read_task the instant the ISR returns
    }
}

void max30102_int_init(TaskHandle_t task_to_notify)
{
    max30102_task_handle = task_to_notify;
    
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << MAX30102_INTERRUPT_GPIO),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_NEGEDGE};
    ESP_ERROR_CHECK(gpio_config(&io_conf));

    ESP_ERROR_CHECK(gpio_install_isr_service(0)); // Intial step in GPIO-INT setup
    ESP_ERROR_CHECK(gpio_isr_handler_add(MAX30102_INTERRUPT_GPIO, max30102_isr, NULL)); // Attaches separate callback function to the specific GPIO pin
}





/*
* @param pxHigherPriorityTaskWoken  vTaskNotifyGiveFromISR() will set
* *pxHigherPriorityTaskWoken to pdTRUE if sending the notification caused the
* task to which the notification was sent to leave the Blocked state, and the
* unblocked task has a priority higher than the currently running task.  If
* vTaskNotifyGiveFromISR() sets this value to pdTRUE then a context switch
* should be requested before the interrupt is exited.  How a context switch is
* requested from an ISR is dependent on the port - see the documentation page
* for the port in use.
*/