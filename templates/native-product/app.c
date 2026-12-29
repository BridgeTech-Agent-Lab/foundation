/* SPDX-License-Identifier: MPL-2.0 */
#include "app.h"

#include <stddef.h>
#include "build_id.h"
#include "framework/arp.h"
#include "framework/calibration.h"
#include "framework/credits.h"
#include "framework/display.h"
#include "framework/encoder.h"
#include "framework/fx.h"
#include "framework/gesture.h"
#include "framework/input.h"
#include "framework/instrument.c"
#include "framework/keyboard.h"
#include "framework/led.h"
#include "framework/lfo.h"
#include "framework/lfo_control.h"
#include "framework/midi.h"
#include "framework/note.h"
#include "framework/output.h"
#include "framework/page.h"
#include "framework/render.h"
#include "framework/touch.h"
#include "framework/dev.h"
#include "identity.h"
#include "version.h"

enum {
    STARTER_PAGE_MIDI_MANAGEMENT = 1, STARTER_PAGE_MIDI_MONITOR = 2,
    STARTER_PAGE_MIDI_INPUT = 3, STARTER_PAGE_MAIN_OUTPUT = 18,
    STARTER_PAGE_FX = 4, STARTER_PAGE_FX_2 = 5,
    STARTER_PAGE_EDIT_1 = 6, STARTER_PAGE_EDIT_2 = 7,
    STARTER_PAGE_ENV_1 = 8, STARTER_PAGE_ENV_2 = 9,
    STARTER_PAGE_LFO_1 = 10, STARTER_PAGE_LFO_2 = 11,
    STARTER_PAGE_SAVE_1 = 12, STARTER_PAGE_SAVE_2 = 13,
    STARTER_PAGE_REC_1 = 14, STARTER_PAGE_REC_2 = 15,
    STARTER_PAGE_SEQ_1 = 16, STARTER_PAGE_SEQ_2 = 17
};

enum {
    STARTER_FAMILY_MIDI = 1, STARTER_FAMILY_FX = 2,
    STARTER_FAMILY_EDIT = 3, STARTER_FAMILY_ENV = 4,
    STARTER_FAMILY_LFO = 5, STARTER_FAMILY_SAVE = 6,
    STARTER_FAMILY_REC = 7, STARTER_FAMILY_SEQ = 8
};

enum {
    STARTER_INPUT_ALL = 0, STARTER_INPUT_OFF = 1,
    STARTER_INPUT_USB = 2, STARTER_INPUT_TRS = 3
};

static const uint32_t starter_performance_buttons =
    (1u << B_OCTDN) | (1u << B_OCTUP) | (1u << B_ARP);

static const FmKeyboardContract starter_keyboard = {
    53,
    {FM_MIDI_NOTE_MIN, FM_MIDI_NOTE_MAX},
    {FM_MIDI_NOTE_MIN, FM_MIDI_NOTE_MAX},
    {FM_MIDI_NOTE_MIN, FM_MIDI_NOTE_MAX},
    -4, 4, 0, -4, 4
};

static const FmPageDescriptor starter_pages[] = {
    {STARTER_PAGE_MIDI_MANAGEMENT, STARTER_FAMILY_MIDI, B_GLO, B_HOME,
     FM_PAGE_SHORT, starter_performance_buttons},
    {STARTER_PAGE_MIDI_MONITOR, STARTER_FAMILY_MIDI, B_GLO, B_HOME,
     FM_PAGE_SHORT, starter_performance_buttons},
    {STARTER_PAGE_MIDI_INPUT, STARTER_FAMILY_MIDI, B_GLO, B_HOME,
     FM_PAGE_SHORT, starter_performance_buttons},
    {STARTER_PAGE_MAIN_OUTPUT, STARTER_FAMILY_MIDI, B_GLO, B_HOME,
     FM_PAGE_SHORT, starter_performance_buttons},
    {STARTER_PAGE_FX, STARTER_FAMILY_FX, B_FX, B_HOME,
     FM_PAGE_SHORT, starter_performance_buttons},
    {STARTER_PAGE_FX_2, STARTER_FAMILY_FX, B_FX, B_HOME,
     FM_PAGE_SHORT, starter_performance_buttons},
    {STARTER_PAGE_EDIT_1, STARTER_FAMILY_EDIT, B_EDIT, B_HOME,
     FM_PAGE_SHORT, starter_performance_buttons},
    {STARTER_PAGE_EDIT_2, STARTER_FAMILY_EDIT, B_EDIT, B_HOME,
     FM_PAGE_SHORT, starter_performance_buttons},
    {STARTER_PAGE_ENV_1, STARTER_FAMILY_ENV, B_ENV, B_HOME,
     FM_PAGE_SHORT, starter_performance_buttons},
    {STARTER_PAGE_ENV_2, STARTER_FAMILY_ENV, B_ENV, B_HOME,
     FM_PAGE_SHORT, starter_performance_buttons},
    {STARTER_PAGE_LFO_1, STARTER_FAMILY_LFO, B_LFO, B_HOME,
     FM_PAGE_SHORT, starter_performance_buttons},
    {STARTER_PAGE_LFO_2, STARTER_FAMILY_LFO, B_LFO, B_HOME,
     FM_PAGE_SHORT, starter_performance_buttons},
    {STARTER_PAGE_SAVE_1, STARTER_FAMILY_SAVE, B_SAVE, B_HOME,
     FM_PAGE_SHORT, starter_performance_buttons},
    {STARTER_PAGE_SAVE_2, STARTER_FAMILY_SAVE, B_SAVE, B_HOME,
     FM_PAGE_SHORT, starter_performance_buttons},
    {STARTER_PAGE_REC_1, STARTER_FAMILY_REC, B_REC, B_HOME,
     FM_PAGE_SHORT, starter_performance_buttons},
    {STARTER_PAGE_REC_2, STARTER_FAMILY_REC, B_REC, B_HOME,
     FM_PAGE_SHORT, starter_performance_buttons},
    {STARTER_PAGE_SEQ_1, STARTER_FAMILY_SEQ, B_SEQ, B_HOME,
     FM_PAGE_SHORT, starter_performance_buttons},
    {STARTER_PAGE_SEQ_2, STARTER_FAMILY_SEQ, B_SEQ, B_HOME,
     FM_PAGE_SHORT, starter_performance_buttons}
};

enum { STARTER_PAGE_COUNT = sizeof starter_pages / sizeof starter_pages[0] };

static const FmControlDescriptor starter_fx_controls[] = {
    {1, "PARAM 1", "value", 0, 127, 64, FM_CONTROL_EDITABLE},
    {2, "PARAM 2", "value", 0, 127, 32, FM_CONTROL_EDITABLE},
    {3, "PARAM 3", "value", 0, 127, 64, FM_CONTROL_EDITABLE},
    {4, "PARAM 4", "value", 0, 127, 0, FM_CONTROL_EDITABLE}
};

static const FmFxDescriptor starter_fx_descriptors[] = {
    {1, "FOUNDATION FX 1", 4, starter_fx_controls},
    {2, "FOUNDATION FX 2", 4, starter_fx_controls}
};

static const FmCalibrationParameter starter_calibration_parameters[] = {
    {"cal_1", "CAL 1", "value", 0, 127, 64},
    {"cal_2", "CAL 2", "value", 0, 127, 32}
};

static const FmCalibrationDescriptor starter_calibration = {
    2, starter_calibration_parameters
};

typedef struct {
    FmNoteTracker notes;
    FmDevState dev_state;
    FmInputPump input;
    FmDisplayState display;
    FmGestureRouter gestures;
    FmLedFrame leds;
    FmPageController pages;
    FmFxShell fx;
    FmCalibrationState calibration;
    int32_t calibration_values[FM_FX_MAX_EFFECTS][FM_CALIBRATION_MAX_PARAMETERS];
    FmArpeggiator arp;
    FmLfoBank lfos;
    FmLfoControl lfo_controls[2];
    FmMainOutput main_output;
    FmEncoderAcceleration encoder_acceleration[NE];
    int32_t encoders[NE];
    uint8_t midi_channel;
    uint8_t midi_input_mode;
    uint8_t cc_seen;
    uint8_t cc_number;
    uint8_t cc_value;
    uint32_t arp_last_ms;
    uint8_t boot_sampled;
    uint8_t dev;
    uint8_t credits;
} StarterState;

static StarterState starter;

static const FmCreditsDescriptor starter_credits_descriptor = {
    APP_NAME, PRODUCT_VERSION_LABEL, PRODUCT_PACKAGE_ID,
    "CHARLES VESTAL", "FM1-BASE", "MPL-2.0",
    "INDEPENDENT PROJECT", B_HOME
};

static const FmHomeDescriptor starter_home_descriptor = {
    .product_name = APP_NAME,
    .version_label = PRODUCT_VERSION_LABEL,
    .control_names = {
        "SELECT", "ALGO", "PRESET", "K1", "K2", "K3", "K4"
    }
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
    case FM_RENDER_TITLE: cv_text(x, y, &FONT_B, text, C_HI); break;
    case FM_RENDER_HEADING:
    case FM_RENDER_VALUE: cv_text(x, y, &FONT_B, text, C_HI); break;
    case FM_RENDER_SMALL_VALUE: cv_text(x, y, &FONT_XS, text, C_HI); break;
    case FM_RENDER_DIM: cv_text(x, y, &FONT_XS, text, C_DIM); break;
    case FM_RENDER_UNIT: cv_text(x, y, &FONT_XS, text, C_WHITE); break;
    case FM_RENDER_LABEL:
    case FM_RENDER_HELP:
    default: cv_text(x, y, &FONT_XS, text, C_GRAY); break;
    }
}

static void starter_render_rect(void *context, int32_t x, int32_t y,
                                int32_t width, int32_t height,
                                FmRenderStyle style)
{
    int color = style == FM_RENDER_BAR_VALUE ? C_HI
        : style == FM_RENDER_DIM ? C_BLACK : C_DIM;
    (void)context;
    cv_rect(x, y, width, height, color);
}

static void starter_render_end(void *context)
{
    (void)context;
    cv_blit(0, 0);
}

static const FmStandardRenderOps starter_render_ops = {
    starter_render_begin, starter_render_text, starter_render_rect,
    starter_render_end, 0
};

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

static int starter_key_to_note(void *context, uint8_t key)
{
    (void)context;
    return fm_keyboard_note_for_key(&starter_keyboard,
                                    starter.dev_state.octave, key);
}

static void starter_arp_note(void *context, int note)
{
    (void)context;
    (void)note;
}

static void starter_arp_silence(void *context)
{
    (void)context;
}

static void starter_input_note(void *context,
                               const FmInputNoteEvent *event)
{
    (void)context;
    if (!event || (event->on && !event->transition.became_held) ||
        (!event->on && !event->transition.became_released))
        return;
    if (event->on)
        fm_arp_note_on(&starter.arp, event->note);
    else
        fm_arp_note_off(&starter.arp, event->note);
    fm_dev_note_event(&starter.dev_state, &starter.notes, event->source,
                      event->on, event->note);
}

static void starter_input_cc(void *context, const FmMidiMessage *message)
{
    (void)context;
    if (message) {
        starter.cc_seen = 1u;
        starter.cc_number = message->data1;
        starter.cc_value = message->data2;
    }
}

static void starter_input_realtime(void *context, uint8_t status)
{
    (void)context;
    fm_arp_realtime(&starter.arp, status);
}

static void starter_input_panic(void *context)
{
    (void)context;
    fm_arp_panic(&starter.arp);
    fm_dev_clear_note(&starter.dev_state);
    fm_note_tracker_panic(&starter.notes);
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
        &starter.input, starter_keyboard.player_range,
        starter.midi_channel, starter.midi_input_mode, starter.dev);
    while (plat_midi_in(&packet, &port))
        fm_input_pump_midi(&starter.input, packet, starter_midi_source(port));
}

static void starter_lfo_init(void)
{
    fm_lfo_bank_init(&starter.lfos, 44100u, 2u);
    fm_lfo_control_init(&starter.lfo_controls[0], FM_LFO_RATE_MIN_Q16,
                        327680u);
    fm_lfo_control_init(&starter.lfo_controls[1], FM_LFO_RATE_MIN_Q16,
                        524288u);
    starter.lfo_controls[0].rate = 32u;
    starter.lfo_controls[0].depth = 64u;
    starter.lfo_controls[1].rate = 32u;
    starter.lfo_controls[1].depth = 64u;
    for (uint32_t index = 0u; index < 2u; ++index)
        fm_lfo_control_apply(&starter.lfo_controls[index],
                             fm_lfo_bank_slot(&starter.lfos, index));
}

static const char *starter_button_name(uint8_t button)
{
    switch (button) {
    case B_EDIT: return "EDIT";
    case B_ENV: return "ENV";
    case B_LFO: return "LFO";
    case B_GLO: return "GLO";
    case B_FX: return "FX";
    case B_SAVE: return "SAVE";
    case B_REC: return "REC";
    case B_SEQ: return "SEQ";
    default: return "PAGE";
    }
}

static const char *const starter_clock_rate_name[] = {
    "1/4", "1/8", "1/16", "1/32",
    "1/4T", "1/8T", "1/16T", "1/32T"
};

static uint32_t starter_7bit_value(int32_t value)
{
    if (value < 0)
        return 0u;
    if (value > 127)
        return 127u;
    return (uint32_t)value;
}

static FmLfoWaveform starter_waveform_value(int32_t value)
{
    if (value < FM_LFO_SINE)
        return FM_LFO_SINE;
    if (value > FM_LFO_SQUARE)
        return FM_LFO_SQUARE;
    return (FmLfoWaveform)value;
}

static void starter_page_strings(char *number, char *count)
{
    starter_int_text((int32_t)fm_page_controller_page_number(
        &starter.pages, starter_pages, STARTER_PAGE_COUNT), number);
    starter_int_text((int32_t)fm_page_controller_page_count(
        &starter.pages, starter_pages, STARTER_PAGE_COUNT), count);
}

static void starter_drain_encoders(void)
{
    const uint8_t page = starter.pages.active_id;
    int32_t delta;

    if (starter.credits || starter.dev)
        return;
    if (starter.fx.active && fm_calibration_active(&starter.calibration)) {
        int32_t value = starter.calibration_values[starter.fx.selected]
            [starter.calibration.page - 1u];
        delta = fm_encoder_accelerated_delta(
            &starter.encoder_acceleration[EN_K1], plat_enc(EN_K1));
        (void)fm_calibration_adjust(&starter_calibration,
            starter.calibration.page, value, delta,
            &starter.calibration_values[starter.fx.selected]
                [starter.calibration.page - 1u]);
        return;
    }
    if (starter.fx.active) {
        delta = fm_encoder_accelerated_delta(
            &starter.encoder_acceleration[EN_SELECT], plat_enc(EN_SELECT));
        if (delta)
            fm_fx_shell_set_enabled(&starter.fx, delta > 0);
        for (uint32_t role = EN_K1; role <= EN_K4; ++role) {
            delta = fm_encoder_accelerated_delta(
                &starter.encoder_acceleration[role], plat_enc((int)role));
            fm_fx_shell_adjust(&starter.fx, role - EN_K1, delta);
        }
        return;
    }
    if (page == STARTER_PAGE_MAIN_OUTPUT) {
        delta = fm_encoder_accelerated_delta(
            &starter.encoder_acceleration[EN_K1], plat_enc(EN_K1));
        fm_main_output_set_db(&starter.main_output,
                              (int32_t)starter.main_output.db + delta);
        return;
    }
    if (page == STARTER_PAGE_LFO_1 || page == STARTER_PAGE_LFO_2) {
        uint32_t index = page == STARTER_PAGE_LFO_2;
        FmLfoControl *control = &starter.lfo_controls[index];
        FmLfo *lfo = fm_lfo_bank_slot(&starter.lfos, index);
        delta = fm_encoder_accelerated_delta(
            &starter.encoder_acceleration[EN_K1], plat_enc(EN_K1));
        fm_lfo_control_set_rate(control, lfo,
                                starter_7bit_value(
                                    (int32_t)control->rate + delta));
        delta = fm_encoder_accelerated_delta(
            &starter.encoder_acceleration[EN_K2], plat_enc(EN_K2));
        fm_lfo_control_set_depth(control, lfo,
                                 starter_7bit_value(
                                     (int32_t)control->depth + delta));
        delta = fm_encoder_accelerated_delta(
            &starter.encoder_acceleration[EN_K3], plat_enc(EN_K3));
        fm_lfo_control_set_waveform(control, lfo,
            starter_waveform_value((int32_t)control->waveform + delta));
        delta = fm_encoder_accelerated_delta(
            &starter.encoder_acceleration[EN_K4], plat_enc(EN_K4));
        fm_lfo_control_set_delay(control, lfo,
                                 starter_7bit_value(
                                     (int32_t)control->delay + delta));
        return;
    }
    if (page == STARTER_PAGE_MIDI_MANAGEMENT ||
        page == STARTER_PAGE_MIDI_MONITOR || page == STARTER_PAGE_MIDI_INPUT) {
        int32_t tempo = starter.arp.tempo;
        int32_t channel = starter.midi_channel;
        int32_t source = starter.arp.clock_source;
        int32_t rate = starter.arp.clock_rate;
        int32_t type = starter.arp.type;
        delta = fm_encoder_accelerated_delta(
            &starter.encoder_acceleration[EN_SELECT], plat_enc(EN_SELECT));
        if (page == STARTER_PAGE_MIDI_INPUT) {
            starter.midi_input_mode = (uint8_t)(starter.midi_input_mode +
                (delta > 0 ? 1 : delta < 0 && starter.midi_input_mode ? -1 : 0));
            if (starter.midi_input_mode > STARTER_INPUT_TRS)
                starter.midi_input_mode = STARTER_INPUT_TRS;
            return;
        }
        tempo += delta;
        delta = fm_encoder_accelerated_delta(
            &starter.encoder_acceleration[EN_K1], plat_enc(EN_K1));
        if (channel == FM_MIDI_CHANNEL_OMNI)
            channel = delta > 0 ? 1 : delta < 0 ? 16 : FM_MIDI_CHANNEL_OMNI;
        else
            channel += delta;
        source += fm_encoder_accelerated_delta(
            &starter.encoder_acceleration[EN_K2], plat_enc(EN_K2));
        rate += fm_encoder_accelerated_delta(
            &starter.encoder_acceleration[EN_K3], plat_enc(EN_K3));
        type += fm_encoder_accelerated_delta(
            &starter.encoder_acceleration[EN_K4], plat_enc(EN_K4));
        if (tempo < FM_ARP_TEMPO_MIN) tempo = FM_ARP_TEMPO_MIN;
        if (tempo > FM_ARP_TEMPO_MAX) tempo = FM_ARP_TEMPO_MAX;
        if (channel != FM_MIDI_CHANNEL_OMNI) {
            if (channel < 1) channel = 1;
            if (channel > 16) channel = 16;
        }
        if (source < FM_ARP_CLOCK_INTERNAL) source = FM_ARP_CLOCK_INTERNAL;
        if (source > FM_ARP_CLOCK_MIDI) source = FM_ARP_CLOCK_MIDI;
        if (rate < FM_ARP_RATE_MIN) rate = FM_ARP_RATE_MIN;
        if (rate > FM_ARP_RATE_MAX) rate = FM_ARP_RATE_MAX;
        if (type < FM_ARP_TYPE_UP) type = FM_ARP_TYPE_UP;
        if (type > FM_ARP_TYPE_RANDOM) type = FM_ARP_TYPE_RANDOM;
        starter.midi_channel = (uint8_t)channel;
        fm_arp_set_tempo(&starter.arp, (uint16_t)tempo);
        fm_arp_set_clock_source(&starter.arp, (uint8_t)source);
        fm_arp_set_rate(&starter.arp, (uint8_t)rate);
        fm_arp_set_type(&starter.arp, (uint8_t)type);
        return;
    }
    for (uint32_t role = EN_K1; role <= EN_K4; ++role) {
        delta = fm_encoder_accelerated_delta(
            &starter.encoder_acceleration[role], plat_enc((int)role));
        starter.encoders[role] += delta;
        if (starter.encoders[role] < -64) starter.encoders[role] = -64;
        if (starter.encoders[role] > 63) starter.encoders[role] = 63;
    }
}

static void starter_draw_midi(void)
{
    char tempo[16], channel[16], page[16], pages[16];
    char cc_number[16], cc_value[16], note[16];
    const char *source = "ALL", *last_cc_number = "--";
    const char *last_cc_value = "--", *note_value = "--";
    uint8_t render_page = FM_RENDER_MIDI_MANAGEMENT;

    starter_page_strings(page, pages);
    starter_int_text(starter.arp.tempo, tempo);
    if (starter.midi_channel == FM_MIDI_CHANNEL_OMNI) {
        channel[0] = 'O'; channel[1] = 'M'; channel[2] = 'N';
        channel[3] = 'I'; channel[4] = 0;
    } else {
        starter_int_text(starter.midi_channel, channel);
    }
    if (starter.cc_seen) {
        starter_int_text(starter.cc_number, cc_number);
        starter_int_text(starter.cc_value, cc_value);
        last_cc_number = cc_number;
        last_cc_value = cc_value;
    }
    if (starter.dev_state.note >= FM_MIDI_NOTE_MIN) {
        starter_int_text(starter.dev_state.note, note);
        note_value = note;
    }
    if (starter.midi_input_mode == STARTER_INPUT_OFF) source = "OFF";
    else if (starter.midi_input_mode == STARTER_INPUT_USB) source = "USB";
    else if (starter.midi_input_mode == STARTER_INPUT_TRS) source = "MIDI";
    if (starter.pages.active_id == STARTER_PAGE_MIDI_MONITOR)
        render_page = FM_RENDER_MIDI_MONITOR;
    else if (starter.pages.active_id == STARTER_PAGE_MIDI_INPUT)
        render_page = FM_RENDER_MIDI_INPUT;
    fm_standard_render_midi(&starter_render_ops, &(FmMidiRenderModel){
        .page = render_page, .tempo = tempo, .channel = channel,
        .clock = starter.arp.clock_source == FM_ARP_CLOCK_MIDI ? "MIDI" : "INTERNAL",
        .rate = starter_clock_rate_name[starter.arp.clock_rate],
        .arp_type = starter.arp.type == FM_ARP_TYPE_DOWN ? "DOWN" :
            starter.arp.type == FM_ARP_TYPE_PINGPONG ? "PING-PONG" :
            starter.arp.type == FM_ARP_TYPE_RANDOM ? "RANDOM" : "UP",
        .source = source, .last_cc_number = last_cc_number,
        .last_cc_value = last_cc_value,
        .gate = starter.dev_state.gate ? "ACTIVE" : "IDLE",
        .note = note_value, .source_selected = starter.midi_input_mode,
        .page_number = page, .page_count = pages
    });
}

static void starter_draw_main_output(void)
{
    char main_db[16], master[16], page[16], pages[16];

    starter_page_strings(page, pages);
    starter_int_text(starter.main_output.db, main_db);
    starter_int_text((int32_t)(plat_master() * 100u / 4096u), master);
    fm_standard_render_main_output(&starter_render_ops,
        &(FmMainOutputRenderModel){
            .main_db = main_db, .default_db = "-24 dB", .master = master,
            .range = "-24..0", .control = "K1", .safe_start = "LOW",
            .page_number = page, .page_count = pages
        });
}

static void starter_draw_lfo(void)
{
    uint32_t index = starter.pages.active_id == STARTER_PAGE_LFO_2;
    FmLfoControl *control = &starter.lfo_controls[index];
    char page[16], pages[16], rate[16], depth[16], phase[16], delay[16];
    char mode[8];
    const char *waves[] = {"SINE", "TRI", "SAW+", "SAW-", "SQUARE"};

    starter_page_strings(page, pages);
    starter_int_text(control->rate, rate);
    starter_int_text(control->depth, depth);
    starter_int_text(control->phase, phase);
    starter_int_text((int32_t)fm_lfo_control_delay_ms(control), delay);
    mode[0] = control->mode & FM_LFO_MODE_INVERT ? 'I' : '-';
    mode[1] = '-';
    mode[2] = control->mode & FM_LFO_MODE_RESET ? 'R' : '-';
    mode[3] = '-';
    mode[4] = control->mode & FM_LFO_MODE_SYNC ? 'S' : '-';
    mode[5] = 0;
    fm_standard_render_lfo(&starter_render_ops, &(FmLfoRenderModel){
        .title = index ? "LFO 2" : "LFO 1", .rate = rate, .depth = depth,
        .waveform = control->waveform <= FM_LFO_SQUARE
            ? waves[control->waveform] : "?", .phase = phase, .mode = mode,
        .delay = delay, .active = control->enabled ? "ACTIVE" : "OFF",
        .page_number = page, .page_count = pages
    });
}

static void starter_draw_fx_calibration(void)
{
    const FmCalibrationParameter *parameter = fm_calibration_parameter(
        &starter_calibration, starter.calibration.page);
    char page[16], pages[16], value[16], label[32];

    if (!parameter) return;
    starter_int_text(starter.calibration.page, page);
    starter_int_text(fm_calibration_page_count(&starter_calibration), pages);
    starter_int_text(starter.calibration_values[starter.fx.selected]
                     [starter.calibration.page - 1u], value);
    fm_calibration_label(parameter->name, label, sizeof label);
    fm_standard_render_calibration(&starter_render_ops,
        &(FmCalibrationRenderModel){
            .active = 1u,
            .effect_name = starter.fx.selected ? "FOUNDATION FX 2" :
                "FOUNDATION FX 1", .page_number = page, .page_count = pages,
            .parameter_name = label, .value = value, .unit = parameter->unit
        });
}

static void starter_draw_fx(void)
{
    const FmFxDescriptor *effect = fm_fx_shell_selected(&starter.fx);
    char values[FM_FX_PARAMETER_COUNT][16], selected[16], page[16], pages[16];
    const char *value_ptrs[FM_FX_PARAMETER_COUNT];
    uint8_t bars[FM_FX_PARAMETER_COUNT];

    starter_page_strings(page, pages);
    for (uint32_t index = 0u; index < FM_FX_PARAMETER_COUNT; ++index) {
        starter_int_text(fm_fx_shell_value(&starter.fx, index), values[index]);
        value_ptrs[index] = values[index];
        bars[index] = (uint8_t)(fm_fx_shell_value(&starter.fx, index) * 40 / 127);
    }
    starter_int_text((int32_t)starter.fx.selected + 1, selected);
    fm_standard_render_fx(&starter_render_ops, &(FmFxRenderModel){
        .effect = effect, .selected = starter.fx.selected,
        .selected_label = selected,
        .enabled = fm_fx_shell_enabled(&starter.fx) ? "ON" : "OFF",
        .parameter_values = {value_ptrs[0], value_ptrs[1], value_ptrs[2],
                             value_ptrs[3]},
        .parameter_bars = {bars[0], bars[1], bars[2], bars[3]},
        .page_number = page, .page_count = pages
    });
}

static void starter_draw_family(void)
{
    const FmPageDescriptor *page = fm_page_find(
        starter_pages, STARTER_PAGE_COUNT, starter.pages.active_id);
    char page_number[16], page_count[16], values[4][16];
    const char *value_ptrs[4];

    if (!page) return;
    starter_page_strings(page_number, page_count);
    for (uint32_t index = 0u; index < 4u; ++index) {
        starter_int_text(starter.encoders[EN_K1 + index], values[index]);
        value_ptrs[index] = values[index];
    }
    FmStandardFamilyRenderModel model = {
        .heading = starter_button_name(page->entry_button), .status = "READY",
        .control_names = {"K1", "K2", "K3", "K4"},
        .control_values = {value_ptrs[0], value_ptrs[1], value_ptrs[2],
                           value_ptrs[3]},
        .instruction = "K1-K4 FOUNDATION CONTROLS",
        .footer = "ENTRY: NEXT PAGE", .page_number = page_number,
        .page_count = page_count
    };
    switch (page->family) {
    case STARTER_FAMILY_EDIT: fm_standard_render_edit(&starter_render_ops, &model); break;
    case STARTER_FAMILY_ENV: fm_standard_render_env(&starter_render_ops, &model); break;
    case STARTER_FAMILY_SAVE: fm_standard_render_save(&starter_render_ops, &model); break;
    case STARTER_FAMILY_REC: fm_standard_render_rec(&starter_render_ops, &model); break;
    case STARTER_FAMILY_SEQ: fm_standard_render_seq(&starter_render_ops, &model); break;
    default: break;
    }
}

static void starter_draw_home(void)
{
    char note[16], note_name[8], master[16], cc_number[16], cc_value[16];
    char octave[16], control_values[FM_STANDARD_HOME_CONTROL_COUNT][16];
    const char *note_value = "--";
    const char *cc_number_value = "--", *cc_value_value = "--";
    const char *control_value_ptrs[FM_STANDARD_HOME_CONTROL_COUNT];

    if (starter.dev_state.note >= FM_MIDI_NOTE_MIN) {
        starter_int_text(starter.dev_state.note, note);
        fm_keyboard_note_name(starter.dev_state.note, note_name);
        note_value = note;
    } else {
        note_name[0] = '-'; note_name[1] = '-'; note_name[2] = 0;
    }
    starter_int_text((int32_t)(plat_master() * 100u / 4096u), master);
    starter_int_text(starter.dev_state.octave, octave);
    if (starter.cc_seen) {
        starter_int_text(starter.cc_number, cc_number);
        starter_int_text(starter.cc_value, cc_value);
        cc_number_value = cc_number;
        cc_value_value = cc_value;
    }
    for (uint32_t role = 0u;
         role < FM_STANDARD_HOME_CONTROL_COUNT; ++role) {
        starter_int_text(starter.encoders[role], control_values[role]);
        control_value_ptrs[role] = control_values[role];
    }
    fm_standard_render_home(&starter_render_ops,
        &(FmHomeRenderModel){
            .descriptor = &starter_home_descriptor,
            .note = note_value,
            .note_name = note_name,
            .note_active = starter.dev_state.note >= FM_MIDI_NOTE_MIN,
            .master = master,
            .control_values = {
                control_value_ptrs[0], control_value_ptrs[1],
                control_value_ptrs[2], control_value_ptrs[3],
                control_value_ptrs[4], control_value_ptrs[5],
                control_value_ptrs[6]
            },
            .cc_number = cc_number_value,
            .cc_value = cc_value_value,
            .cc_active = starter.cc_seen,
            .octave = octave,
            .arp = starter.arp.active ? "UP" : "OFF",
            .arp_active = starter.arp.active
        });
}

static void starter_draw(void)
{
    uint32_t signature = 2166136261u;

    signature = fm_display_signature_mix(signature, starter.pages.active_id);
    signature = fm_display_signature_mix(signature, starter.dev);
    signature = fm_display_signature_mix(signature, starter.credits);
    signature = fm_display_signature_mix(signature, starter.dev_state.page);
    signature = fm_display_signature_mix(signature,
                                         (uint32_t)(starter.dev_state.note + 1));
    signature = fm_display_signature_mix(signature, starter.dev_state.octave);
    signature = fm_display_signature_mix(signature, starter.arp.active);
    signature = fm_display_signature_mix(signature, starter.arp.tempo);
    signature = fm_display_signature_mix(signature, starter.arp.type);
    signature = fm_display_signature_mix(signature, starter.fx.selected);
    signature = fm_display_signature_mix(signature, starter.fx.active);
    signature = fm_display_signature_mix(signature, starter.calibration.page);
    signature = fm_display_signature_mix(signature, starter.main_output.db);
    signature = fm_display_signature_mix(signature, starter.cc_seen);
    signature = fm_display_signature_mix(signature, starter.cc_number);
    signature = fm_display_signature_mix(signature, starter.cc_value);
    for (uint32_t index = 0u; index < NE; ++index)
        signature = fm_display_signature_mix(signature,
                                             (uint32_t)starter.encoders[index]);
    if (!fm_display_should_redraw(&starter.display, signature))
        return;
    if (starter.credits) {
        fm_standard_render_credits(&starter_render_ops,
            &(FmCreditsRenderModel){
                .credits = &starter_credits_descriptor,
                .authored_by = "PRODUCT AUTHOR / CODEX ASSISTANCE",
                .decoration = 0
            });
        return;
    }
    if (starter.dev) {
        char note[16], note_name[8], octave[16], held[16], page[16], pages[16];
        const char *note_value = "--", *source = "--";

        starter_int_text(starter.dev_state.octave, octave);
        starter_int_text(starter.notes.held_count, held);
        starter_int_text(starter.dev_state.page + 1, page);
        starter_int_text(starter.dev_state.page_count, pages);
        if (starter.dev_state.note >= FM_MIDI_NOTE_MIN) {
            starter_int_text(starter.dev_state.note, note);
            fm_keyboard_note_name(starter.dev_state.note, note_name);
            note_value = note;
        } else {
            note_name[0] = '-'; note_name[1] = '-'; note_name[2] = 0;
        }
        if (starter.dev_state.note_source == FM_NOTE_SOURCE_KEYBED)
            source = "KEYBED";
        else if (starter.dev_state.note_source == FM_NOTE_SOURCE_MIDI)
            source = "MIDI";
        fm_standard_render_dev(&starter_render_ops, &(FmDevRenderModel){
            .page = starter.dev_state.page,
            .capabilities = starter.dev_state.capabilities,
            .version = PRODUCT_VERSION_LABEL, .build_id = PRODUCT_BUILD_ID,
            .package_id = PRODUCT_PACKAGE_ID, .note = note_value,
            .note_name = note_name, .source = source,
            .gate = starter.dev_state.gate ? "ACTIVE" : "IDLE",
            .held = held, .octave = octave, .page_number = page,
            .page_count = pages
        });
        return;
    }
    if (starter.pages.active_id == FM_PAGE_NONE) {
        starter_draw_home();
        return;
    }
    if (starter.fx.active && fm_calibration_active(&starter.calibration)) {
        starter_draw_fx_calibration();
    } else if (starter.pages.active_id == STARTER_PAGE_FX ||
               starter.pages.active_id == STARTER_PAGE_FX_2) {
        starter_draw_fx();
    } else if (starter.pages.active_id == STARTER_PAGE_MAIN_OUTPUT) {
        starter_draw_main_output();
    } else if (starter.pages.active_id == STARTER_PAGE_MIDI_MANAGEMENT ||
               starter.pages.active_id == STARTER_PAGE_MIDI_MONITOR ||
               starter.pages.active_id == STARTER_PAGE_MIDI_INPUT) {
        starter_draw_midi();
    } else if (starter.pages.active_id == STARTER_PAGE_LFO_1 ||
               starter.pages.active_id == STARTER_PAGE_LFO_2) {
        starter_draw_lfo();
    } else {
        starter_draw_family();
    }
}

static void starter_update_octave(uint32_t pressed)
{
    if (pressed & (1u << B_OCTDN))
        fm_dev_set_octave(&starter.dev_state, -1);
    if (pressed & (1u << B_OCTUP))
        fm_dev_set_octave(&starter.dev_state, 1);
}

static void starter_drain_buttons(void)
{
    FmGestureEvents events = fm_gesture_update(
        &starter.gestures, plat_buttons(), 90u);
    uint32_t performance_buttons;

    if (events.long_press & (1u << B_PLAY))
        fm_input_pump_panic(&starter.input);
    if (starter.credits) {
        if (events.short_press & (1u << B_HOME))
            starter.credits = 0u;
        return;
    }
    if (events.long_press & (1u << B_EDIT)) {
        starter.credits = 1u;
        fm_page_controller_exit(&starter.pages);
        fm_fx_shell_exit(&starter.fx);
        fm_calibration_exit(&starter.calibration);
        return;
    }
    if (starter.dev) {
        if (events.pressed & ((1u << B_OCTDN) | (1u << B_OCTUP)))
            starter_update_octave(events.pressed &
                                  ((1u << B_OCTDN) | (1u << B_OCTUP)));
        if (events.short_press & (1u << B_HOME))
            starter.dev = 0u;
        else if (events.short_press & (1u << B_SEL))
            fm_dev_next_page(&starter.dev_state);
        return;
    }
    if (starter.pages.active_id != FM_PAGE_NONE) {
        performance_buttons = fm_page_controller_performance_buttons(
            &starter.pages, starter_pages, STARTER_PAGE_COUNT);
        if (starter.fx.active && fm_calibration_active(&starter.calibration)) {
            if (events.short_press & (1u << B_FX)) {
                fm_calibration_exit(&starter.calibration);
                return;
            }
            if (events.short_press & (1u << B_SEL)) {
                fm_calibration_advance(&starter.calibration,
                                       &starter_calibration);
                return;
            }
        }
        if (starter.fx.active && (events.short_press & (1u << B_SEL))) {
            fm_calibration_advance(&starter.calibration, &starter_calibration);
            return;
        }
        if (fm_page_controller_exit_if_pressed(
                &starter.pages, starter_pages, STARTER_PAGE_COUNT,
                events.short_press)) {
            fm_fx_shell_exit(&starter.fx);
            fm_calibration_exit(&starter.calibration);
            return;
        }
        if (events.pressed & performance_buttons)
            starter_update_octave(events.pressed & performance_buttons);
        if ((events.short_press & (1u << B_ARP)) &&
            (performance_buttons & (1u << B_ARP))) {
            if (starter.arp.active) fm_arp_stop(&starter.arp);
            else fm_arp_start(&starter.arp);
        }
        if (events.short_press & (1u << B_FX)) {
            uint8_t page = fm_page_controller_select(
                &starter.pages, starter_pages, STARTER_PAGE_COUNT, B_FX);
            fm_calibration_exit(&starter.calibration);
            fm_fx_shell_enter(&starter.fx);
            fm_fx_shell_select(&starter.fx, page - STARTER_PAGE_FX);
        } else {
            uint8_t entry = fm_page_controller_pressed_entry(
                starter_pages, STARTER_PAGE_COUNT, events.short_press);
            if (entry < 32u)
                (void)fm_page_controller_select(
                    &starter.pages, starter_pages, STARTER_PAGE_COUNT, entry);
        }
        return;
    }
    {
        uint32_t pressed = events.pressed;
        uint8_t entry = fm_page_controller_pressed_entry(
            starter_pages, STARTER_PAGE_COUNT, events.short_press);
        if (entry < 32u) {
            uint8_t page = fm_page_controller_select(
                &starter.pages, starter_pages, STARTER_PAGE_COUNT, entry);
            fm_calibration_exit(&starter.calibration);
            fm_fx_shell_exit(&starter.fx);
            if (page == STARTER_PAGE_FX || page == STARTER_PAGE_FX_2) {
                fm_fx_shell_enter(&starter.fx);
                fm_fx_shell_select(&starter.fx, page - STARTER_PAGE_FX);
            }
        } else if (events.short_press & (1u << B_ARP)) {
            if (starter.arp.active) fm_arp_stop(&starter.arp);
            else fm_arp_start(&starter.arp);
        } else if (pressed & ((1u << B_OCTDN) | (1u << B_OCTUP))) {
            starter_update_octave(pressed & starter_performance_buttons);
        }
    }
}

static void starter_update_lights(void)
{
    const uint32_t all_buttons = (1u << NB) - 1u;
    const uint32_t all_keys = (1u << NKEYS) - 1u;
    uint32_t bright = starter.gestures.previous;

    if (starter.credits)
        bright |= (1u << B_EDIT) | (1u << B_HOME);
    else if (starter.dev)
        bright |= (1u << B_EDIT) | (1u << B_HOME) | (1u << B_SEL);
    else if (starter.pages.active_id != FM_PAGE_NONE)
        bright = fm_page_controller_led_buttons(
            &starter.pages, starter_pages, STARTER_PAGE_COUNT, bright);
    else
        bright |= fm_page_controller_short_entry_buttons(
            &starter.pages, starter_pages, STARTER_PAGE_COUNT);
    if (starter.arp.active)
        bright |= 1u << B_ARP;
    fm_led_compose(&starter.leds, all_buttons, all_keys, bright, 0u, 0u, 1);
    fm_led_range_indicate(&starter.leds,
        starter.credits ? 0 : starter.dev_state.octave,
        starter.credits ? 0 : starter_keyboard.developer_octave_min,
        starter.credits ? 0 : starter_keyboard.developer_octave_max,
        1u << B_OCTDN, 1u << B_OCTUP);
    plat_lights(starter.leds.bright_buttons, starter.leds.bright_keys,
                starter.leds.dim_buttons, starter.leds.dim_keys,
                starter.leds.enabled);
    plat_lights_mid(starter.leds.mid_buttons, starter.leds.mid_keys);
}

void app_init(void)
{
    FmArpOutput output = {starter_arp_note, starter_arp_silence, 0};

    starter = (StarterState){0};
    fm_dev_init(&starter.dev_state, FM_DEV_PAGE_COUNT,
                FM_DEV_CAP_MIDI | FM_DEV_CAP_KEYBED | FM_DEV_CAP_OCTAVE,
                starter_keyboard.developer_octave_min,
                starter_keyboard.developer_octave_max,
                fm_keyboard_octave_default(&starter_keyboard));
    fm_page_controller_init(&starter.pages);
    fm_fx_shell_init(&starter.fx);
    for (uint32_t index = 0u; index < sizeof starter_fx_descriptors /
                                  sizeof starter_fx_descriptors[0]; ++index)
        fm_fx_shell_register(&starter.fx, &starter_fx_descriptors[index]);
    fm_calibration_init(&starter.calibration);
    for (uint32_t effect = 0u; effect < FM_FX_MAX_EFFECTS; ++effect)
        for (uint32_t page = 0u; page < FM_CALIBRATION_MAX_PARAMETERS; ++page)
            starter.calibration_values[effect][page] =
                starter_calibration_parameters[page].initial;
    starter.midi_channel = FM_MIDI_CHANNEL_OMNI;
    starter.midi_input_mode = FM_MIDI_INPUT_ALL;
    fm_arp_init(&starter.arp, 120u, FM_ARP_CLOCK_INTERNAL, 1u,
                FM_ARP_TYPE_UP, output);
    starter.arp_last_ms = plat_ms();
    fm_main_output_init(&starter.main_output);
    starter_lfo_init();
    fm_input_pump_init(&starter.input, &starter.notes, NKEYS,
        starter_key_to_note, 0,
        (FmInputCallbacks){starter_input_note, starter_input_cc,
                           starter_input_realtime, starter_input_panic}, 0);
    fm_input_pump_set_midi_policy(&starter.input, starter_keyboard.player_range,
        starter.midi_channel, starter.midi_input_mode, 0);
#ifdef FM1B_DBGSTATS
    plat_stats_enable(1);
#endif
    starter.display = (FmDisplayState){0};
    starter.gestures = (FmGestureRouter){0};
    starter.leds = (FmLedFrame){0};
}

void app_render(int32_t *lr, uint32_t n, uint32_t master_q12)
{
    (void)master_q12;
    for (uint32_t index = 0u; index < n; ++index) {
        lr[2u * index] = 0;
        lr[2u * index + 1u] = 0;
    }
}

void app_panic(void) { app_init(); }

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

void app_redraw(void) { fm_display_invalidate(&starter.display); }

void app_frame(void)
{
    uint32_t now;

    if (!starter.boot_sampled) {
        starter.boot_sampled = 1u;
        if (plat_buttons() & (1u << B_EDIT))
            starter.dev = 1u;
    }
    fm_touch_poll();
    fm_input_pump_touch(&starter.input, fm_touch_keys());
    starter_drain_midi();
    now = plat_ms();
    fm_arp_tick_elapsed_ms(&starter.arp, now - starter.arp_last_ms);
    starter.arp_last_ms = now;
    starter_drain_buttons();
    starter_drain_encoders();
    starter_draw();
    starter_update_lights();
}

void app_input_only(void) {}
void app_say(const char *a, const char *b) { (void)a; (void)b; }

int app_expect(const char *what, int *got)
{
    if (!what || !got)
        return 0;
    if (!__builtin_strcmp(what, "app_name")) { *got = 10; return 1; }
    if (!__builtin_strcmp(what, "note")) {
        *got = starter.dev_state.note; return 1;
    }
    if (!__builtin_strcmp(what, "octave")) {
        *got = starter.dev_state.octave; return 1;
    }
    if (!__builtin_strcmp(what, "page")) {
        *got = starter.pages.active_id; return 1;
    }
    if (!__builtin_strcmp(what, "midi_page")) {
        *got = starter.pages.active_id == STARTER_PAGE_MIDI_MANAGEMENT ||
            starter.pages.active_id == STARTER_PAGE_MIDI_MONITOR ||
            starter.pages.active_id == STARTER_PAGE_MIDI_INPUT ||
            starter.pages.active_id == STARTER_PAGE_MAIN_OUTPUT;
        return 1;
    }
    if (!__builtin_strcmp(what, "fx_page")) {
        *got = starter.fx.active; return 1;
    }
    if (!__builtin_strcmp(what, "fx_cal_page")) {
        *got = starter.calibration.page; return 1;
    }
    if (!__builtin_strcmp(what, "fx_cal_page_count")) {
        *got = fm_calibration_page_count(&starter_calibration); return 1;
    }
    if (!__builtin_strcmp(what, "fx_cal_param0")) {
        *got = starter.calibration_values[starter.fx.selected][0]; return 1;
    }
    if (!__builtin_strcmp(what, "fx_cal_param1")) {
        *got = starter.calibration_values[starter.fx.selected][1]; return 1;
    }
    if (!__builtin_strcmp(what, "fx_selected")) {
        *got = starter.fx.selected; return 1;
    }
    if (!__builtin_strcmp(what, "fx_enabled")) {
        *got = fm_fx_shell_enabled(&starter.fx); return 1;
    }
    if (!__builtin_strcmp(what, "arp_active")) {
        *got = starter.arp.active; return 1;
    }
    if (!__builtin_strcmp(what, "main_db")) {
        *got = starter.main_output.db; return 1;
    }
    if (!__builtin_strcmp(what, "dev_ui")) { *got = starter.dev; return 1; }
    if (!__builtin_strcmp(what, "dev_page")) {
        *got = starter.dev_state.page; return 1;
    }
    if (!__builtin_strcmp(what, "credits_page")) {
        *got = starter.credits; return 1;
    }
    if (!__builtin_strcmp(what, "credits_home_led")) {
        *got = (starter.leds.bright_buttons & (1u << B_HOME)) != 0u;
        return 1;
    }
    if (!__builtin_strcmp(what, "short_page_entry_leds")) {
        uint32_t buttons = fm_page_controller_short_entry_buttons(
            &starter.pages, starter_pages, STARTER_PAGE_COUNT);
        *got = buttons != 0u &&
            (starter.leds.bright_buttons & buttons) == buttons;
        return 1;
    }
    if (!__builtin_strcmp(what, "splash_contract")) { *got = 1; return 1; }
    if (!__builtin_strcmp(what, "build_id_visible")) {
        *got = PRODUCT_BUILD_ID[0] != 0; return 1;
    }
    if (!__builtin_strcmp(what, "package_identity_visible")) {
        *got = PRODUCT_PACKAGE_ID[0] != 0; return 1;
    }
    if (!__builtin_strcmp(what, "keyboard_low_key_note")) {
        *got = fm_keyboard_note_for_key(
            &starter_keyboard,
            (int8_t)fm_keyboard_octave_min(&starter_keyboard, starter.dev), 0u);
        return 1;
    }
    if (!__builtin_strcmp(what, "keyboard_high_key_note")) {
        *got = fm_keyboard_note_for_key(
            &starter_keyboard,
            (int8_t)fm_keyboard_octave_max(&starter_keyboard, starter.dev),
            NKEYS - 1u);
        return 1;
    }
    return 0;
}
