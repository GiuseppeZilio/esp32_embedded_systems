#include "display_7seg.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include <stdint.h>
#include <stdbool.h>

#define BUTTON_GPIO GPIO_NUM_10

void app_main(void) {

    gpio_config_t io_conf;
    io_conf.intr_type = GPIO_INTR_DISABLE;
    io_conf.pin_bit_mask = (1ULL << BUTTON_GPIO);
    io_conf.mode = GPIO_MODE_INPUT;
    io_conf.pull_down_en = GPIO_PULLDOWN_DISABLE;
    io_conf.pull_up_en = GPIO_PULLUP_DISABLE;
    gpio_config(&io_conf);

    uint8_t contador = 0;
    uint8_t tick_counter = 0;
    uint8_t debounce_counter = 0;

    bool stable_button_state = false;
    bool counting_enabled = true;
    bool current_button_state = false;

    display_7seg_init();

    while (1)
    {
       // Read button state
        current_button_state = gpio_get_level(BUTTON_GPIO);

        // Debounce
        if (current_button_state != stable_button_state)
        {
            debounce_counter++;

            if (debounce_counter >= 3)
            {
                // Detect rising edge
                if (current_button_state && !stable_button_state)
                {
                    counting_enabled = !counting_enabled;
                }

                stable_button_state = current_button_state;
                debounce_counter = 0;
            }
        }
        else
        {
            debounce_counter = 0;
        }

        // Control counting
        if (counting_enabled)
        {
            tick_counter++;

            if (tick_counter >= 50)
            {
                tick_counter = 0;
                contador++;

                if (contador > 15)
                {
                    contador = 0;
                }
            }
        }

        // Update display
        display_7seg_write(contador);

        // Polling interval
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}
