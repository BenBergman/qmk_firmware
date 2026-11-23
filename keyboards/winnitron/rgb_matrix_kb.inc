// !!! DO NOT ADD #pragma once !!! //

// Step 1.
// Declare custom effects using the RGB_MATRIX_EFFECT macro
// (note the lack of semicolon after the macro!)
RGB_MATRIX_EFFECT(winnitron_og_colours)
RGB_MATRIX_EFFECT(my_cool_effect2)
RGB_MATRIX_EFFECT(SLOW_MULTISPLASH)

// Step 2.
// Define effects inside the `RGB_MATRIX_CUSTOM_EFFECT_IMPLS` ifdef block
#ifdef RGB_MATRIX_CUSTOM_EFFECT_IMPLS

//////////////////////////////

// e.g: A simple effect, self-contained within a single method
static bool winnitron_og_colours(effect_params_t* params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);


    for (uint8_t i = led_min; i < led_max; i++) {
        RGB_MATRIX_TEST_LED_FLAGS();
        hsv_t hsv = rgb_matrix_config.hsv;
        int16_t x = g_led_config.point[i].x;
        int16_t y = g_led_config.point[i].y;
        if (y > 5 && y < 40) {
            // Buttons
            if (abs(x - 21) < 7 || abs(x - 144) < 7) {
                // Joystick
                hsv.h = 0;
                hsv.v = 120;
            } else if (abs(x - 61) < 7 || abs(x - 184) < 7) {
                // B1
                hsv.h = 10;
            } else if (abs(x - 80) < 7 || abs(x - 203) < 7) {
                // B2
                hsv.h = 32;
            } else if (abs(x - 112) < 7) {
                // Back
                hsv.s = 0;
            }
        } else if (y < 60) {
            // WINNITRON text
            hsv.h = 25;
            hsv.s = 170;
            hsv.v = 255;
        } else {
            // Floor grid
            int16_t dx   = g_led_config.point[i].x - k_rgb_matrix_center.x;
            int16_t dy   = g_led_config.point[i].y - k_rgb_matrix_center.y;
            uint8_t dist = sqrt16(dx * dx + dy * dy);
            hsv.h = 12 - dist / 10.0;
        }
        hsv.v     = scale8(hsv.v, rgb_matrix_config.hsv.v);
        rgb_t rgb = rgb_matrix_hsv_to_rgb(hsv);
        rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
    }
    return rgb_matrix_check_finished_leds(led_max);
}

//////////////////////////////

hsv_t MY_SPLASH_MATH(hsv_t hsv, int16_t dx, int16_t dy, uint8_t dist, uint16_t tick) {
    uint16_t effect = tick - dist;
    if (effect > 255) effect = 255;
    if (dist == 0) {
        hsv.v += 16;
    }
    return hsv;
}

static bool my_cool_effect2(effect_params_t* params) {
    return effect_runner_reactive_splash(0, params, &MY_SPLASH_MATH);
}

//////////////////////////////

hsv_t SLOW_SPLASH_math(hsv_t hsv, int16_t dx, int16_t dy, uint8_t dist, uint16_t tick) {
    uint16_t effect = tick - dist;
    if (effect > 255) effect = 255;
    hsv.h += effect / 8;
    hsv.v = qadd8(hsv.v, 255 - effect);
    return hsv;
}

bool SLOW_MULTISPLASH(effect_params_t* params) {
    return effect_runner_reactive_splash(0, params, &SLOW_SPLASH_math);
}

//////////////////////////////

#endif // RGB_MATRIX_CUSTOM_EFFECT_IMPLS
