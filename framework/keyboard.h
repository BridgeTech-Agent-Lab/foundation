/* SPDX-License-Identifier: MPL-2.0 */
#ifndef FM1_FRAMEWORK_KEYBOARD_H
#define FM1_FRAMEWORK_KEYBOARD_H

#include <stdint.h>

#include "midi.h"

/*
 * Product keyboard contracts use the FM-1/Foundation note-label convention:
 * MIDI note n is named with octave n / 12.  In this convention MIDI 5 is F0,
 * MIDI 24 is C2, MIDI 36 is C3, and MIDI 79 is G6.
 */
typedef enum {
    FM_KEYBOARD_VOICE_PLAYER = 0,
    FM_KEYBOARD_VOICE_BASS = 1,
    FM_KEYBOARD_VOICE_STRINGS = 2
} FmKeyboardVoice;

typedef struct {
    int16_t key_zero_note;
    FmMidiNoteRange player_range;
    FmMidiNoteRange bass_range;
    FmMidiNoteRange string_range;
    int8_t performance_octave_min;
    int8_t performance_octave_max;
    int8_t performance_octave_default;
    int8_t developer_octave_min;
    int8_t developer_octave_max;
} FmKeyboardContract;

static inline int fm_keyboard_range_contains(FmMidiNoteRange outer,
                                              FmMidiNoteRange inner)
{
    return outer.minimum <= inner.minimum && outer.maximum >= inner.maximum;
}

static inline int fm_keyboard_contract_valid(
    const FmKeyboardContract *contract)
{
    if (!contract
        || contract->player_range.minimum > contract->player_range.maximum
        || contract->bass_range.minimum > contract->bass_range.maximum
        || contract->string_range.minimum > contract->string_range.maximum
        || contract->performance_octave_min
            > contract->performance_octave_max
        || contract->developer_octave_min > contract->developer_octave_max
        || contract->performance_octave_default
            < contract->performance_octave_min
        || contract->performance_octave_default
            > contract->performance_octave_max)
        return 0;
    return fm_keyboard_range_contains(contract->player_range,
                                      contract->bass_range)
        && fm_keyboard_range_contains(contract->player_range,
                                      contract->string_range);
}

static inline int fm_keyboard_note_for_key(
    const FmKeyboardContract *contract, int8_t octave, uint8_t key)
{
    int32_t note;

    if (!contract)
        return -1;
    note = (int32_t)contract->key_zero_note + (int32_t)key
        + 12 * (int32_t)octave;
    return note >= FM_MIDI_NOTE_MIN && note <= FM_MIDI_NOTE_MAX
        ? (int)note : -1;
}

static inline int fm_keyboard_note_allowed(
    const FmKeyboardContract *contract, int note, int developer_mode)
{
    if (!contract || note < FM_MIDI_NOTE_MIN || note > FM_MIDI_NOTE_MAX)
        return 0;
    if (developer_mode)
        return 1;
    return note >= contract->player_range.minimum
        && note <= contract->player_range.maximum;
}

static inline int fm_keyboard_voice_allowed(
    const FmKeyboardContract *contract, FmKeyboardVoice voice, int note,
    int developer_mode)
{
    FmMidiNoteRange range;

    if (!contract || !fm_keyboard_note_allowed(contract, note,
                                               developer_mode))
        return 0;
    if (developer_mode || voice == FM_KEYBOARD_VOICE_PLAYER)
        return 1;
    range = voice == FM_KEYBOARD_VOICE_BASS
        ? contract->bass_range : contract->string_range;
    return note >= range.minimum && note <= range.maximum;
}

static inline int fm_keyboard_octave_min(
    const FmKeyboardContract *contract, int developer_mode)
{
    return contract
        ? (developer_mode ? contract->developer_octave_min
                          : contract->performance_octave_min) : 0;
}

static inline int fm_keyboard_octave_max(
    const FmKeyboardContract *contract, int developer_mode)
{
    return contract
        ? (developer_mode ? contract->developer_octave_max
                          : contract->performance_octave_max) : 0;
}

static inline int fm_keyboard_octave_default(
    const FmKeyboardContract *contract)
{
    return contract ? contract->performance_octave_default : 0;
}

static inline void fm_keyboard_note_name(int note, char *out)
{
    static const char *const pitch_name[12] = {
        "C", "C#", "D", "D#", "E", "F",
        "F#", "G", "G#", "A", "A#", "B"
    };
    const char *name;
    int octave;

    if (!out)
        return;
    if (note < FM_MIDI_NOTE_MIN || note > FM_MIDI_NOTE_MAX) {
        out[0] = '-';
        out[1] = '-';
        out[2] = 0;
        return;
    }
    name = pitch_name[note % 12];
    octave = note / 12;
    while (*name)
        *out++ = *name++;
    if (octave >= 10)
        *out++ = (char)('0' + octave / 10);
    *out++ = (char)('0' + octave % 10);
    *out = 0;
}

#endif
