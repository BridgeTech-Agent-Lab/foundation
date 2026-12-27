/* SPDX-License-Identifier: MPL-2.0 */
#include "app.h"

#include "build_id.h"
#include "identity.h"
#include "framework/credits.h"
#include "version.h"
#include "framework/display.h"
#include "framework/gesture.h"
#include "framework/instrument.c"
#include "framework/input.h"
#include "framework/keyboard.h"
#include "framework/led.h"
#include "framework/midi.h"
#include "framework/note.h"
#include "framework/render.h"
#include "framework/touch.h"

static int product_note = -1;
static int8_t starter_octave;
static FmNoteTracker starter_notes;
static FmInputPump starter_input;
static FmDisplayState starter_display;
static FmGestureRouter starter_gestures;
static FmLedFrame starter_leds;
static uint8_t starter_boot_sampled;
static uint8_t starter_dev;
static uint8_t starter_dev_page;
static uint8_t starter_credits;

static const FmCreditsDescriptor starter_credits_descriptor = {
    APP_NAME, PRODUCT_VERSION_LABEL, PRODUCT_PACKAGE_ID,
    "CHARLES VESTAL", "FM1-BASE", "MPL-2.0",
    "INDEPENDENT PROJECT", B_HOME
};

static void starter_render_begin(void *context)
{
    (void)context;
    cv_begin(FM_DISPLAY_WIDTH, FM_DISPLAY_HEIGHT, C_BLACK);
}

static void starter_render_text(void *context, int32_t x, int32_t y,
                                const char *text, FmRenderStyle style)
{
    (void)context;
    switch (style) {
    case FM_RENDER_TITLE:
        cv_text(x, y, &FONT_B, text, C_HI);
        break;
    case FM_RENDER_HEADING:
    case FM_RENDER_VALUE:
        cv_text(x, y, &FONT_B, text, C_HI);
        break;
    case FM_RENDER_SMALL_VALUE:
        cv_text(x, y, &FONT_XS, text, C_HI);
        break;
    case FM_RENDER_DIM:
        cv_text(x, y, &FONT_XS, text, C_DIM);
        break;
    case FM_RENDER_UNIT:
        cv_text(x, y, &FONT_XS, text, C_WHITE);
        break;
    case FM_RENDER_LABEL:
    case FM_RENDER_HELP:
    default:
        cv_text(x, y, &FONT_XS, text, C_GRAY);
        break;
    }
}

static void starter_render_rect(void *context, int32_t x, int32_t y,
                                int32_t width, int32_t height,
                                FmRenderStyle style)
{
    int color = style == FM_RENDER_DIM ? C_BLACK : C_DIM;

    (void)context;
    cv_rect(x, y, width, height, color);
}

static void starter_render_end(void *context)
{
    (void)context;
    cv_blit(0, 0);
}

static const FmStandardRenderOps starter_render_ops = {
    starter_render_begin,
    starter_render_text,
    starter_render_rect,
    starter_render_end,
    0
};

/* Replace these product-neutral defaults with one explicit product contract
 * before adding a voice, split, or octave-dependent key mapping. The note
 * naming convention is defined by framework/keyboard.h. If the requested
 * range or hardware mapping is ambiguous, stop and ask the prompter. */
static const FmKeyboardContract starter_keyboard = {
    53,
    {FM_MIDI_NOTE_MIN, FM_MIDI_NOTE_MAX},
    {FM_MIDI_NOTE_MIN, FM_MIDI_NOTE_MAX},
    {FM_MIDI_NOTE_MIN, FM_MIDI_NOTE_MAX},
    -4, 4, 0,
    -4, 4
};

static int starter_key_to_note(void *context, uint8_t key)
{
    (void)context;
    return fm_keyboard_note_for_key(&starter_keyboard, starter_octave, key);
}

static void starter_input_note(void *context,
                               const FmInputNoteEvent *event)
{
    (void)context;
    if (!event || (event->on && !event->transition.became_held)
        || (!event->on && !event->transition.became_released))
        return;
    if (event->on) {
        product_note = event->note;
        return;
    }
    if (product_note == (int)event->note) {
        product_note = -1;
        for (int note = FM_MIDI_NOTE_MAX; note >= FM_MIDI_NOTE_MIN; --note) {
            if (fm_note_tracker_note_active(&starter_notes,
                                            (uint8_t)note)) {
                product_note = note;
                break;
            }
        }
    }
}

static void starter_input_cc(void *context, const FmMidiMessage *message)
{
    (void)context;
    (void)message;
}

static void starter_input_realtime(void *context, uint8_t status)
{
    (void)context;
    (void)status;
}

static void starter_input_panic(void *context)
{
    (void)context;
    product_note = -1;
    fm_note_tracker_panic(&starter_notes);
}

static uint8_t starter_midi_source(int port)
{
    if (port == PORT_USB)
        return FM_MIDI_SOURCE_USB;
    if (port == PORT_TRS)
        return FM_MIDI_SOURCE_TRS;
    return FM_MIDI_SOURCE_UNKNOWN;
}

static void starter_drain_midi(void)
{
    uint32_t packet;
    int port;

    fm_input_pump_set_midi_policy(
        &starter_input, starter_keyboard.player_range,
        FM_MIDI_CHANNEL_OMNI, FM_MIDI_INPUT_ALL, starter_dev);
    while (plat_midi_in(&packet, &port))
        fm_input_pump_midi(&starter_input, packet, starter_midi_source(port));
}

static void starter_update_octave(uint32_t pressed)
{
    int minimum = fm_keyboard_octave_min(&starter_keyboard, starter_dev);
    int maximum = fm_keyboard_octave_max(&starter_keyboard, starter_dev);

    if ((pressed & (1u << B_OCTDN)) && starter_octave > minimum)
        --starter_octave;
    if ((pressed & (1u << B_OCTUP)) && starter_octave < maximum)
        ++starter_octave;
}

static void starter_int_text(int32_t value, char *out)
{
    char digits[12];
    int count = 0;
    uint32_t magnitude = (uint32_t)(value < 0 ? -value : value);

    do {
        digits[count++] = (char)('0' + magnitude % 10u);
        magnitude /= 10u;
    } while (magnitude && count < (int)sizeof digits);
    if (value < 0)
        *out++ = '-';
    while (count)
        *out++ = digits[--count];
    *out = 0;
}

static void starter_draw(void)
{
    uint32_t signature = 2166136261u;
    signature = fm_display_signature_mix(signature, starter_dev);
    signature = fm_display_signature_mix(signature, starter_dev_page);
    signature = fm_display_signature_mix(signature, starter_credits);
    signature = fm_display_signature_mix(signature,
                                         (uint32_t)(product_note + 1));
    signature = fm_display_signature_mix(signature, starter_octave);
    if (!fm_display_should_redraw(&starter_display, signature))
        return;

    if (starter_credits) {
        FmCreditsRenderModel model = {
            &starter_credits_descriptor,
            "PRODUCT AUTHOR / CODEX ASSISTANCE",
            0
        };
        fm_standard_render_credits(&starter_render_ops, &model);
        return;
    }

    cv_begin(FM_DISPLAY_WIDTH, FM_DISPLAY_HEIGHT, C_BLACK);
    cv_rect(4, 4, 232, 232, C_GRAY);
    if (starter_dev) {
        cv_text(16, 24, &FONT_B, "DEV", C_HI);
        if (starter_dev_page == 0u) {
            cv_text(16, 60, &FONT_XS, PRODUCT_VERSION_LABEL, C_WHITE);
            cv_text(16, 84, &FONT_XS, PRODUCT_BUILD_ID, C_WHITE);
            cv_text(16, 108, &FONT_XS, PRODUCT_PACKAGE_ID, C_WHITE);
            cv_text(16, 144, &FONT_XS, "IDENTITY", C_GRAY);
            cv_text(16, 168, &FONT_XS, "PACKAGE / BUILD", C_WHITE);
        } else {
            char note_value[12];
            char note_name[8];
            cv_text(16, 60, &FONT_XS, "CURRENT NOTE", C_GRAY);
            if (product_note >= FM_MIDI_NOTE_MIN) {
                starter_int_text(product_note, note_value);
                fm_keyboard_note_name(product_note, note_name);
                cv_text(16, 84, &FONT_B, note_name, C_HI);
                cv_text(72, 84, &FONT_XS, "MIDI", C_GRAY);
                cv_text(104, 84, &FONT_B, note_value, C_HI);
            } else {
                cv_text(16, 84, &FONT_B, "--", C_DIM);
            }
            cv_text(16, 116, &FONT_XS, "OCTAVE", C_GRAY);
            starter_int_text(starter_octave, note_value);
            cv_text(72, 116, &FONT_B, note_value, C_HI);
            cv_text(16, 144, &FONT_XS, "MIDI 0..127 IN DEV", C_WHITE);
            cv_text(16, 168, &FONT_XS, "SEL: NEXT DEV PAGE", C_GRAY);
        }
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
    starter_octave = (int8_t)fm_keyboard_octave_default(&starter_keyboard);
    fm_input_pump_init(
        &starter_input, &starter_notes, NKEYS,
        starter_key_to_note, NULL,
        (FmInputCallbacks){
            starter_input_note, starter_input_cc,
            starter_input_realtime, starter_input_panic
        }, NULL);
    fm_input_pump_set_midi_policy(
        &starter_input, starter_keyboard.player_range,
        FM_MIDI_CHANNEL_OMNI, FM_MIDI_INPUT_ALL, 0);
    starter_display = (FmDisplayState){0};
    starter_gestures = (FmGestureRouter){0};
    starter_leds = (FmLedFrame){0};
    starter_boot_sampled = 0u;
    starter_dev = 0u;
    starter_dev_page = 0u;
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
    fm_input_pump_touch(&starter_input, fm_touch_keys());
    starter_drain_midi();
    FmGestureEvents events = fm_gesture_update(
        &starter_gestures, plat_buttons(), 90u);
    if (starter_credits) {
        if (events.short_press & (1u << B_HOME))
            starter_credits = 0u;
    } else if (starter_dev) {
        if (events.short_press & (1u << B_HOME))
            starter_dev = 0u;
        else if (events.short_press & (1u << B_SEL))
            starter_dev_page = (starter_dev_page + 1u) % 2u;
    } else if (events.long_press & (1u << B_EDIT)) {
        starter_credits = 1u;
    }
    if (!starter_credits)
        starter_update_octave(events.pressed);
    starter_draw();
    {
        const uint32_t all_buttons = (1u << NB) - 1u;
        const uint32_t all_keys = (1u << NKEYS) - 1u;
        uint32_t bright_buttons;

        if (starter_credits)
            bright_buttons = (1u << B_EDIT) | (1u << B_HOME);
        else if (starter_dev)
            bright_buttons = (1u << B_EDIT) | (1u << B_HOME) |
                             (1u << B_SEL);
        else
            bright_buttons = 1u << B_GLO;
        fm_led_compose(&starter_leds, all_buttons, all_keys,
                       bright_buttons, 0u, 0u, 1);
        plat_lights(starter_leds.bright_buttons, starter_leds.bright_keys,
                    starter_leds.dim_buttons, starter_leds.dim_keys,
                    starter_leds.enabled);
        plat_lights_mid(starter_leds.mid_buttons, starter_leds.mid_keys);
    }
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
    if (!__builtin_strcmp(what, "octave")) {
        *got = starter_octave;
        return 1;
    }
    if (!__builtin_strcmp(what, "keyboard_low_key_note")) {
        *got = fm_keyboard_note_for_key(
            &starter_keyboard,
            (int8_t)fm_keyboard_octave_min(&starter_keyboard, starter_dev),
            0u);
        return 1;
    }
    if (!__builtin_strcmp(what, "keyboard_high_key_note")) {
        *got = fm_keyboard_note_for_key(
            &starter_keyboard,
            (int8_t)fm_keyboard_octave_max(&starter_keyboard, starter_dev),
            NKEYS - 1u);
        return 1;
    }
    if (!__builtin_strcmp(what, "dev_ui")) {
        *got = starter_dev;
        return 1;
    }
    if (!__builtin_strcmp(what, "dev_page")) {
        *got = starter_dev_page;
        return 1;
    }
    if (!__builtin_strcmp(what, "credits_page")) {
        *got = starter_credits;
        return 1;
    }
    if (!__builtin_strcmp(what, "credits_home_led")) {
        *got = (starter_leds.bright_buttons & (1u << B_HOME)) != 0u;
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
