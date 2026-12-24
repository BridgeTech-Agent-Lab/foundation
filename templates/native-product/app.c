/* SPDX-License-Identifier: MPL-2.0 */
#include "app.h"

#include "build_id.h"
#include "identity.h"
#include "version.h"
#include "framework/display.h"
#include "framework/gesture.h"
#include "framework/instrument.c"
#include "framework/touch.h"

static int product_note = -1;
static FmDisplayState starter_display;
static FmGestureRouter starter_gestures;
static uint8_t starter_boot_sampled;
static uint8_t starter_dev;
static uint8_t starter_credits;

static void starter_draw(void)
{
    uint32_t signature = 2166136261u;
    signature = fm_display_signature_mix(signature, starter_dev);
    signature = fm_display_signature_mix(signature, starter_credits);
    if (!fm_display_should_redraw(&starter_display, signature))
        return;

    cv_begin(FM_DISPLAY_WIDTH, FM_DISPLAY_HEIGHT, C_BLACK);
    cv_rect(4, 4, 232, 232, C_GRAY);
    if (starter_credits) {
        cv_text(16, 24, &FONT_B, APP_NAME, C_HI);
        cv_text(16, 52, &FONT_XS, PRODUCT_VERSION_LABEL, C_WHITE);
        cv_text(16, 76, &FONT_XS, PRODUCT_PACKAGE_ID, C_WHITE);
        cv_text(16, 112, &FONT_XS, "AUTHORED BY HAZE ANDERSON", C_WHITE);
        cv_text(16, 128, &FONT_XS, "OPENAI CODEX ASSISTANCE", C_WHITE);
        cv_text(16, 152, &FONT_XS, "FM1-BASE / CHARLES VESTAL", C_WHITE);
        cv_text(16, 176, &FONT_XS, "MPL-2.0 / INDEPENDENT PROJECT", C_WHITE);
        cv_text(16, 200, &FONT_XS, "NO MANUFACTURER AFFILIATION", C_WHITE);
        cv_text(16, 220, &FONT_XS, "HOME EXIT", C_GRAY);
    } else if (starter_dev) {
        cv_text(16, 24, &FONT_B, "DEV", C_HI);
        cv_text(16, 60, &FONT_XS, PRODUCT_VERSION_LABEL, C_WHITE);
        cv_text(16, 84, &FONT_XS, PRODUCT_BUILD_ID, C_WHITE);
        cv_text(16, 108, &FONT_XS, PRODUCT_PACKAGE_ID, C_WHITE);
        cv_text(16, 144, &FONT_XS, "STARTER DIAGNOSTICS", C_WHITE);
        cv_text(16, 168, &FONT_XS, "MIRROR ENABLED", C_WHITE);
        cv_text(16, 220, &FONT_XS, "HOME EXIT", C_GRAY);
    } else {
        cv_text(16, 30, &FONT_B, APP_NAME, C_HI);
        cv_text(16, 72, &FONT_XS, "FOUNDATION STARTER", C_WHITE);
        cv_text(16, 112, &FONT_XS, "SAFE SILENCE", C_WHITE);
        cv_text(16, 220, &FONT_XS, "EDIT DEV  /  LONG EDIT CREDITS", C_GRAY);
    }
    cv_blit(0, 0);
}

void app_init(void)
{
    product_note = -1;
    starter_display = (FmDisplayState){0};
    starter_gestures = (FmGestureRouter){0};
    starter_boot_sampled = 0u;
    starter_dev = 0u;
    starter_credits = 0u;
}

void app_render(int32_t *lr, uint32_t n, uint32_t master_q12)
{
    (void)master_q12;
    for (uint32_t index = 0; index < n; ++index) {
        lr[2u * index] = 0;
        lr[2u * index + 1u] = 0;
    }
}

void app_panic(void)
{
    app_init();
}

void app_ui_init(void)
{
    fm_touch_enable();
    lcd_fill(0, 0, FM_DISPLAY_WIDTH, FM_DISPLAY_HEIGHT, C_BLACK);
}

void app_splash(void)
{
    cv_begin(FM_DISPLAY_WIDTH, FM_DISPLAY_HEIGHT, C_BLACK);
    cv_text(16, 92, &FONT_B, APP_NAME, C_HI);
    cv_text(16, 124, &FONT_XS, PRODUCT_VERSION_LABEL, C_WHITE);
    cv_blit(0, 0);
#ifndef PLAT_HOST
    fm1_delay_ms(3000u);
#endif
}

void app_redraw(void)
{
    fm_display_invalidate(&starter_display);
}

void app_frame(void)
{
    if (!starter_boot_sampled) {
        starter_boot_sampled = 1u;
        if (plat_buttons() & (1u << B_EDIT))
            starter_dev = 1u;
    }
    fm_touch_poll();
    (void)fm_touch_keys();
    FmGestureEvents events = fm_gesture_update(
        &starter_gestures, plat_buttons(), 90u);
    if (starter_credits) {
        if (events.short_press & (1u << B_HOME))
            starter_credits = 0u;
    } else if (starter_dev) {
        if (events.short_press & (1u << B_HOME))
            starter_dev = 0u;
    } else if (events.long_press & (1u << B_EDIT)) {
        starter_credits = 1u;
    }
    starter_draw();
}

void app_input_only(void) {}
void app_say(const char *a, const char *b) { (void)a; (void)b; }

int app_expect(const char *what, int *got)
{
    if (!what || !got)
        return 0;
    if (what[0] == 'a' && what[1] == 'p' && what[2] == 'p'
        && what[3] == '_' && what[4] == 'n' && what[5] == 'a'
        && what[6] == 'm' && what[7] == 'e' && what[8] == 0) {
        *got = 10;
        return 1;
    }
    if (what[0] == 'n' && what[1] == 'o' && what[2] == 't'
        && what[3] == 'e' && what[4] == 0) {
        *got = product_note;
        return 1;
    }
    if (!__builtin_strcmp(what, "dev_ui")) {
        *got = starter_dev;
        return 1;
    }
    if (!__builtin_strcmp(what, "credits_page")) {
        *got = starter_credits;
        return 1;
    }
    if (!__builtin_strcmp(what, "splash_contract")) {
        *got = 1;
        return 1;
    }
    if (!__builtin_strcmp(what, "build_id_visible")) {
        *got = PRODUCT_BUILD_ID[0] != 0;
        return 1;
    }
    if (!__builtin_strcmp(what, "package_identity_visible")) {
        *got = PRODUCT_PACKAGE_ID[0] != 0;
        return 1;
    }
    return 0;
}
