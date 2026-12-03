// !!! DO NOT ADD #pragma once !!! //

// Step 1.
// Declare custom effects using the RGB_MATRIX_EFFECT macro
// (note the lack of semicolon after the macro!)
RGB_MATRIX_EFFECT(winnitron_og_colours)
RGB_MATRIX_EFFECT(winnitron_og_colours_pulse)
RGB_MATRIX_EFFECT(winnitron_og_colours_reactive)
RGB_MATRIX_EFFECT(winnitron_og_colours_reactive_wave)
//RGB_MATRIX_EFFECT(my_cool_effect2) // Just for debugging
//RGB_MATRIX_EFFECT(SLOW_MULTISPLASH) // slower rainbow of stock multisplash (disabled as no attract lights for Winnitron)
// TODO: Make Winnitron versions of these animations
// - typing_heatmap
// - solid_reactive ? (only LED for pressed button reacts)
// - solid_multisplash (like the rainbow reactive I have now, but solid colour)

// Step 2.
// Define effects inside the `RGB_MATRIX_CUSTOM_EFFECT_IMPLS` ifdef block
#ifdef RGB_MATRIX_CUSTOM_EFFECT_IMPLS

//////////////////////////////

// Static OG Winnitron colours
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

// e.g: A simple effect, self-contained within a single method
static bool winnitron_og_colours_pulse(effect_params_t* params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);

    static uint16_t wrap_correction = 0;
    static uint8_t  last_high_byte  = 0;
    const uint8_t   time_scale      = 1 + rgb_matrix_config.speed / 8;
    const uint8_t   high_byte       = (uint8_t)(g_rgb_timer >> 16);
    if (last_high_byte != high_byte) {
        last_high_byte = high_byte;
        wrap_correction += ((uint16_t)time_scale) << 8;
    }
    const uint16_t time = scale16by8(g_rgb_timer, time_scale) + wrap_correction;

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
            hsv.v = 128 + 0.5 * sin8(time * 4);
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
static bool winnitron_og_colours_reactive(effect_params_t* params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);

    static uint16_t wrap_correction = 0;
    static uint8_t  last_high_byte  = 0;
    const uint8_t   time_scale      = 1 + rgb_matrix_config.speed / 8;
    const uint8_t   high_byte       = (uint8_t)(g_rgb_timer >> 16);
    if (last_high_byte != high_byte) {
        last_high_byte = high_byte;
        wrap_correction += ((uint16_t)time_scale) << 8;
    }
    const uint16_t time = scale16by8(g_rgb_timer, time_scale) + wrap_correction;

    uint8_t count = g_last_hit_tracker.count;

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
            hsv.v = 128 + 0.5 * sin8(time * 4);
        } else {
            // Floor grid
            int16_t dx   = g_led_config.point[i].x - k_rgb_matrix_center.x;
            int16_t dy   = g_led_config.point[i].y - k_rgb_matrix_center.y;
            uint8_t dist = sqrt16(dx * dx + dy * dy);
            hsv.h = 12 - dist / 10.0;
        }

        uint8_t v_shift = 0;
        for (uint8_t j = 0; j < count; j++) {
            int16_t  dx   = g_led_config.point[i].x - g_last_hit_tracker.x[j];
            int16_t  dy   = g_led_config.point[i].y - g_last_hit_tracker.y[j];
            uint8_t  dist = sqrt16(dx * dx + dy * dy);
            uint16_t tick = scale16by8(g_last_hit_tracker.tick[j], rgb_matrix_config.speed);
            uint16_t effect = tick + dist * 5;
            if (effect > 255) effect = 255;
            v_shift = qadd8(v_shift, 255 - effect);
        }

        hsv.h = scale8(hsv.h, 255 - v_shift) + scale8(rgb_matrix_config.hsv.h, v_shift);
        hsv.v = qadd8(hsv.v, v_shift);

        hsv.v     = scale8(hsv.v, rgb_matrix_config.hsv.v);
        rgb_t rgb = rgb_matrix_hsv_to_rgb(hsv);
        rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
    }
    return rgb_matrix_check_finished_leds(led_max);
}

//////////////////////////////
static bool winnitron_og_colours_reactive_wave(effect_params_t* params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);

    static uint16_t wrap_correction = 0;
    static uint8_t  last_high_byte  = 0;
    const uint8_t   time_scale      = 1 + rgb_matrix_config.speed / 8;
    const uint8_t   high_byte       = (uint8_t)(g_rgb_timer >> 16);
    if (last_high_byte != high_byte) {
        last_high_byte = high_byte;
        wrap_correction += ((uint16_t)time_scale) << 8;
    }
    const uint16_t time = scale16by8(g_rgb_timer, time_scale) + wrap_correction;

    uint8_t count = g_last_hit_tracker.count;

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
            hsv.v = 128 + 0.5 * sin8(time * 4);
        } else {
            // Floor grid
            int16_t dx   = g_led_config.point[i].x - k_rgb_matrix_center.x;
            int16_t dy   = g_led_config.point[i].y - k_rgb_matrix_center.y;
            uint8_t dist = sqrt16(dx * dx + dy * dy);
            hsv.h = 12 - dist / 10.0;
        }

        uint8_t hue_shift = 0;
        uint8_t v_shift = 0;
        for (uint8_t j = 0; j < count; j++) {
            int16_t  dx   = g_led_config.point[i].x - g_last_hit_tracker.x[j];
            int16_t  dy   = g_led_config.point[i].y - g_last_hit_tracker.y[j];
            uint8_t  dist = sqrt16(dx * dx + dy * dy);
            uint16_t tick = scale16by8(g_last_hit_tracker.tick[j], rgb_matrix_config.speed);
            uint16_t effect = tick - dist;
            if (effect > 255) effect = 255;
            hue_shift += effect;
            v_shift = qadd8(v_shift, 255 - effect);
        }

        hsv.h += scale8(hue_shift, v_shift);
        hsv.v = qadd8(hsv.v, v_shift);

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

//static bool my_cool_effect2(effect_params_t* params) {
//    return effect_runner_reactive_splash(0, params, &MY_SPLASH_MATH);
//}

//////////////////////////////

hsv_t SLOW_SPLASH_math(hsv_t hsv, int16_t dx, int16_t dy, uint8_t dist, uint16_t tick) {
    uint16_t effect = tick - dist;
    if (effect > 255) effect = 255;
    hsv.h += effect / 8;
    hsv.v = qadd8(hsv.v, 255 - effect);
    return hsv;
}

//bool SLOW_MULTISPLASH(effect_params_t* params) {
//    return effect_runner_reactive_splash(0, params, &SLOW_SPLASH_math);
//}

//////////////////////////////

#endif // RGB_MATRIX_CUSTOM_EFFECT_IMPLS
