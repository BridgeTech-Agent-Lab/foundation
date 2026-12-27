/* SPDX-License-Identifier: MPL-2.0 */
#include "dev.h"

#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (0)

int main(void)
{
    FmDevState state;
    FmNoteTracker tracker;

    fm_note_tracker_init(&tracker);
    fm_dev_init(&state, FM_DEV_PAGE_COUNT,
                FM_DEV_CAP_MIDI | FM_DEV_CAP_KEYBED | FM_DEV_CAP_OCTAVE,
                -4, 4, 0);
    CHECK(state.page == FM_DEV_PAGE_IDENTITY);
    CHECK(state.page_count == FM_DEV_PAGE_COUNT);
    CHECK(state.note == -1 && state.note_source == FM_NOTE_SOURCE_COUNT);
    CHECK(state.octave == 0);
    fm_dev_set_octave(&state, -99);
    CHECK(state.octave == -4);
    fm_dev_set_octave(&state, 99);
    CHECK(state.octave == 4);
    CHECK(fm_dev_next_page(&state) == FM_DEV_PAGE_INPUT);
    CHECK(fm_dev_next_page(&state) == FM_DEV_PAGE_IDENTITY);

    fm_note_tracker_on(&tracker, FM_NOTE_SOURCE_KEYBED, 53u);
    fm_dev_note_event(&state, &tracker, FM_NOTE_SOURCE_KEYBED, 1, 53u);
    CHECK(state.note == 53 && state.note_source == FM_NOTE_SOURCE_KEYBED);
    fm_note_tracker_on(&tracker, FM_NOTE_SOURCE_MIDI, 23u);
    fm_dev_note_event(&state, &tracker, FM_NOTE_SOURCE_MIDI, 1, 23u);
    CHECK(state.note == 23 && state.note_source == FM_NOTE_SOURCE_MIDI);
    fm_note_tracker_off(&tracker, FM_NOTE_SOURCE_KEYBED, 53u);
    fm_dev_note_event(&state, &tracker, FM_NOTE_SOURCE_KEYBED, 0, 53u);
    CHECK(state.note == 23 && state.gate);
    fm_note_tracker_off(&tracker, FM_NOTE_SOURCE_MIDI, 23u);
    fm_dev_note_event(&state, &tracker, FM_NOTE_SOURCE_MIDI, 0, 23u);
    CHECK(state.note == -1 && !state.gate);

    fm_note_tracker_init(&tracker);
    fm_dev_init(&state, FM_DEV_PAGE_COUNT, FM_DEV_CAP_MIDI, -4, 4, 2);
    CHECK(state.capabilities == FM_DEV_CAP_MIDI);
    CHECK(state.octave == 0);
    fm_dev_set_octave(&state, 1);
    CHECK(state.octave == 0);
    fm_note_tracker_on(&tracker, FM_NOTE_SOURCE_KEYBED, 53u);
    fm_dev_note_event(&state, &tracker, FM_NOTE_SOURCE_KEYBED, 1, 53u);
    CHECK(state.note == -1 && !state.gate);
    fm_note_tracker_on(&tracker, FM_NOTE_SOURCE_MIDI, 23u);
    fm_dev_note_event(&state, &tracker, FM_NOTE_SOURCE_MIDI, 1, 23u);
    CHECK(state.note == 23 && state.note_source == FM_NOTE_SOURCE_MIDI);
    return 0;
}
