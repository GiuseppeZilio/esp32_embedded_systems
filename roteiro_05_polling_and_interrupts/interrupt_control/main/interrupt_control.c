#include "display_7seg.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include <stdint.h>
#include <stdbool.h>

#define BUTTON_GPIO GPIO_NUM_10

static volatile bool toggle_requested = false;

// Interrupt Service Routine (ISR)
static void IRAM_ATTR button_isr_handler(void *args) {
    toggle_requested = true;
}

void app_main(void) {

    gpio_config_t io_conf;
    io_conf.intr_type = GPIO_INTR_POSEDGE;
    io_conf.pin_bit_mask = (1ULL << BUTTON_GPIO);
    io_conf.mode = GPIO_MODE_INPUT;
    io_conf.pull_down_en = GPIO_PULLDOWN_DISABLE;
    io_conf.pull_up_en = GPIO_PULLUP_DISABLE;
    gpio_config(&io_conf);

    gpio_install_isr_service(ESP_INTR_FLAG_IRAM);
    gpio_isr_handler_add(BUTTON_GPIO, button_isr_handler, NULL);

    uint8_t contador = 0;
    uint8_t tick_counter = 0;
    uint8_t debounce_counter = 0;

    bool button_pressed = false;
    bool validating_press = false;
    bool counting_enabled = false;

    display_7seg_init();
    display_7seg_write(contador); // Initialize display with '0'.

    while (1)
    {

        if(counting_enabled)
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
                // Update display
                display_7seg_write(contador);
            }
        }

        // Check interrupt request
        if (toggle_requested)
        {
            toggle_requested = false;

            if (!button_pressed)
            {
                validating_press = true;
            }
        }

        // Validate button press
        if (validating_press)
        {
            if (gpio_get_level(BUTTON_GPIO))
            {
                debounce_counter++;

                if (debounce_counter >= 3)
                {
                    button_pressed = true;
                    validating_press = false;
                    debounce_counter = 0;

                    // Toggle counting state
                    counting_enabled = !counting_enabled;
                }
            }
            else
            {
                debounce_counter = 0;
                validating_press = false;
            }
        }

        // Validate button release
        else if (button_pressed)
        {
            if (!gpio_get_level(BUTTON_GPIO))
            {
                debounce_counter++;

                if (debounce_counter >= 3)
                {
                    button_pressed = false;
                    debounce_counter = 0;
                }
            }
            else
            {
                debounce_counter = 0;
            }
        }
        
        vTaskDelay(pdMS_TO_TICKS(10)); // Delay for 10 ms
    }
}
