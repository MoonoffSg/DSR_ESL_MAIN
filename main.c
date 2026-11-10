/**
 * Copyright (c) 2014 - 2021, Nordic Semiconductor ASA
 *
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without modification,
 * are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice, this
 *    list of conditions and the following disclaimer.
 *
 * 2. Redistributions in binary form, except as embedded into a Nordic
 *    Semiconductor ASA integrated circuit in a product or a software update for
 *    such product, must reproduce the above copyright notice, this list of
 *    conditions and the following disclaimer in the documentation and/or other
 *    materials provided with the distribution.
 *
 * 3. Neither the name of Nordic Semiconductor ASA nor the names of its
 *    contributors may be used to endorse or promote products derived from this
 *    software without specific prior written permission.
 *
 * 4. This software, with or without modification, must only be used with a
 *    Nordic Semiconductor ASA integrated circuit.
 *
 * 5. Any software provided in binary form under this license must not be reverse
 *    engineered, decompiled, modified and/or disassembled.
 *
 * THIS SOFTWARE IS PROVIDED BY NORDIC SEMICONDUCTOR ASA "AS IS" AND ANY EXPRESS
 * OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES
 * OF MERCHANTABILITY, NONINFRINGEMENT, AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL NORDIC SEMICONDUCTOR ASA OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE
 * GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT
 * OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *
 */
/** @file
 *
 * @defgroup blinky_example_main main.c
 * @{
 * @ingroup blinky_example
 * @brief Blinky Example Application main file.
 *
 * This file contains the source code for a sample application to blink LEDs.
 *
 */

#include <stdbool.h>
#include <stdint.h>
#include "nrf_delay.h"
#include"nrf_gpio.h"
/**
 * @brief Function for application main entry.
 */
#define BLINK_ON_MS    300   
#define BLINK_OFF_MS   300   
#define GROUP_PAUSE_MS 1000  

#define LED_COUNT 4
static const uint32_t leds[LED_COUNT] = {
    NRF_GPIO_PIN_MAP(0, 6),   // LED1 (green)
    NRF_GPIO_PIN_MAP(0, 8),   // LED2 red
    NRF_GPIO_PIN_MAP(1, 9),   // LED2 green
    NRF_GPIO_PIN_MAP(0, 12),  // LED2 blue
};
#define BUTTON_PIN NRF_GPIO_PIN_MAP(1, 6)

// ID 6614: LED1 x6, red x6, green x1, blue x4
static const uint8_t seq[] = {0,0,0,0,0,0, 1,1,1,1,1,1, 2, 3,3,3,3};
#define SEQ_LEN (sizeof(seq) / sizeof(seq[0]))

#define TICK_MS   10
#define ON_MS     500
#define PERIOD_MS 1000
#define HOLD_LED_ON_RELEASE 1

static void led_set(uint8_t i, bool on)
{
    if(on)
        nrf_gpio_pin_write(leds[i], 0);
    else
        nrf_gpio_pin_write(leds[i], 1);
}

static bool button_pressed(void)
{
    return nrf_gpio_pin_read(BUTTON_PIN) == 0;
}

int main(void)
{
  
    for (uint8_t i = 0; i < LED_COUNT; i++)
    {
        nrf_gpio_cfg_output(leds[i]);
        led_set(i, false);
    }
    nrf_gpio_cfg_input(BUTTON_PIN, NRF_GPIO_PIN_PULLUP);
    uint32_t idx = 0;  
    uint32_t t = 0;
    while (true)
    {
  
        bool pressed = button_pressed();

        if (pressed)
        {
            t += TICK_MS;
            if (t > PERIOD_MS)
            {
                t = 0;
                idx = (idx + 1) % SEQ_LEN;
            }
        }

        bool phase_on = (t > 0) && (t <= ON_MS);
        bool lit = phase_on && (pressed || HOLD_LED_ON_RELEASE);

        for (uint8_t i = 0; i < LED_COUNT; i++)
        {
            led_set(i, lit && (i == seq[idx]));
        }

        nrf_delay_ms(TICK_MS);
    }
}
/**
 *@}
 **/
