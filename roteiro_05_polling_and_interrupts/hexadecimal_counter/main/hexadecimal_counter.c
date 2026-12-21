#include "display_7seg.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <stdint.h>

void app_main(void)
{
    uint8_t contador = 0;

    display_7seg_init();

    while (1)
    {
        display_7seg_write(contador);

        vTaskDelay(pdMS_TO_TICKS(500));

        contador++;

        if (contador > 15)
        {
            contador = 0;
        }
    }
}