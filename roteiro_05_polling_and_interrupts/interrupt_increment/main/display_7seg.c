#include "display_7seg.h"
#include "driver/gpio.h"

static const gpio_num_t segmentos[8] = {
    GPIO_NUM_0,
    GPIO_NUM_1,
    GPIO_NUM_2,
    GPIO_NUM_3,
    GPIO_NUM_4,
    GPIO_NUM_5,
    GPIO_NUM_6,
    GPIO_NUM_7
};

static unsigned char codifica_display(uint8_t numero)
{
    switch (numero)
    {
        case 0x0: return 0b11000000;
        case 0x1: return 0b11111001;
        case 0x2: return 0b10100100;
        case 0x3: return 0b10110000;
        case 0x4: return 0b10011001;
        case 0x5: return 0b10010010;
        case 0x6: return 0b10000010;
        case 0x7: return 0b11111000;
        case 0x8: return 0b10000000;
        case 0x9: return 0b10010000;
        case 0xA: return 0b10001000;
        case 0xB: return 0b10000011;
        case 0xC: return 0b11000110;
        case 0xD: return 0b10100001;
        case 0xE: return 0b10000110;
        case 0xF: return 0b10001110;
        default:  return 0b11111111;
    }
}

void display_7seg_init(void)
{
    gpio_config_t io_config = {
        .pin_bit_mask =
            (1ULL << GPIO_NUM_0) |
            (1ULL << GPIO_NUM_1) |
            (1ULL << GPIO_NUM_2) |
            (1ULL << GPIO_NUM_3) |
            (1ULL << GPIO_NUM_4) |
            (1ULL << GPIO_NUM_5) |
            (1ULL << GPIO_NUM_6) |
            (1ULL << GPIO_NUM_7),

        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };

    gpio_config(&io_config);

    for (int i = 0; i < 8; i++)
    {
        gpio_set_level(segmentos[i], 1);
    }
}

void display_7seg_write(uint8_t valor)
{
    unsigned char codificado = codifica_display(valor);

    for (int i = 0; i < 8; i++)
    {
        gpio_set_level(
            segmentos[i],
            (codificado >> i) & 1
        );
    }
}