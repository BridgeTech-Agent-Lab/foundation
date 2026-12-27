/* SPDX-License-Identifier: MPL-2.0 */
#include "keyboard.h"

#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (0)

static const FmKeyboardContract elk_contract = {
    53,
    {5, 79},
    {5, 36},
    {24, 79},
    -4, 0, -2,
    -4, 4
};

int main(void)
{
    char name[8];

    CHECK(fm_keyboard_contract_valid(&elk_contract));
    CHECK(fm_keyboard_note_for_key(&elk_contract, -4, 0u) == 5);
    CHECK(fm_keyboard_note_for_key(&elk_contract, 0, 26u) == 79);
    CHECK(fm_keyboard_note_for_key(&elk_contract, -4, 26u) == 31);
    CHECK(fm_keyboard_note_allowed(&elk_contract, 5, 0));
    CHECK(fm_keyboard_note_allowed(&elk_contract, 79, 0));
    CHECK(!fm_keyboard_note_allowed(&elk_contract, 4, 0));
    CHECK(!fm_keyboard_note_allowed(&elk_contract, 80, 0));
    CHECK(fm_keyboard_voice_allowed(&elk_contract,
                                    FM_KEYBOARD_VOICE_BASS, 5, 0));
    CHECK(fm_keyboard_voice_allowed(&elk_contract,
                                    FM_KEYBOARD_VOICE_BASS, 36, 0));
    CHECK(!fm_keyboard_voice_allowed(&elk_contract,
                                     FM_KEYBOARD_VOICE_BASS, 37, 0));
    CHECK(fm_keyboard_voice_allowed(&elk_contract,
                                    FM_KEYBOARD_VOICE_STRINGS, 24, 0));
    CHECK(fm_keyboard_voice_allowed(&elk_contract,
                                    FM_KEYBOARD_VOICE_STRINGS, 79, 0));
    CHECK(!fm_keyboard_voice_allowed(&elk_contract,
                                     FM_KEYBOARD_VOICE_STRINGS, 23, 0));
    CHECK(fm_keyboard_voice_allowed(&elk_contract,
                                    FM_KEYBOARD_VOICE_STRINGS, 0, 1));
    CHECK(fm_keyboard_octave_min(&elk_contract, 0) == -4);
    CHECK(fm_keyboard_octave_max(&elk_contract, 0) == 0);
    CHECK(fm_keyboard_octave_default(&elk_contract) == -2);
    CHECK(fm_keyboard_octave_min(&elk_contract, 1) == -4);
    CHECK(fm_keyboard_octave_max(&elk_contract, 1) == 4);
    fm_keyboard_note_name(5, name);
    CHECK(name[0] == 'F' && name[1] == '0' && name[2] == 0);
    fm_keyboard_note_name(79, name);
    CHECK(name[0] == 'G' && name[1] == '6' && name[2] == 0);
    fm_keyboard_note_name(127, name);
    CHECK(name[0] == 'G' && name[1] == '1' && name[2] == '0');
    return 0;
}
