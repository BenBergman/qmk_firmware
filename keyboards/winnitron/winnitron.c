#include "quantum.h"
#include "winnitron.h"

bool rgb_matrix_indicators_kb(void) {
    if (!rgb_matrix_indicators_user()) {
        return false;
    }

    hsv_t hsv = rgb_matrix_config.hsv;
    rgb_t rgb = hsv_to_rgb(hsv);

    // Set indicator(s) for P1/2 vs P3/4 mode
    if (IS_LAYER_ON_STATE(default_layer_state, _P12)) {
        rgb_matrix_set_color(0, rgb.r, rgb.g, rgb.b);
        rgb_matrix_set_color(1, 0, 0, 0);
    } else if (IS_LAYER_ON_STATE(default_layer_state, _P34)) {
        rgb_matrix_set_color(0, 0, 0, 0);
        rgb_matrix_set_color(1, rgb.r, rgb.g, rgb.b);
    }

    return true;
}
