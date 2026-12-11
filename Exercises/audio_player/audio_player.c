#include "audio_player.h"

static audio_tone_fn tone_callback;
static const audio_note_t *notes;
static size_t note_count;
static size_t note_index;
static uint32_t note_start_tick;
static bool playing;

static bool set_tone(uint32_t frequency_hz)
{
    if (tone_callback(frequency_hz))
    {
        return true;
    }
    playing = false;
    (void)tone_callback(0U);
    return false;
}

bool audio_player_init(audio_tone_fn set_tone_callback)
{
    tone_callback = set_tone_callback;
    playing = false;
    return tone_callback != NULL && set_tone(0U);
}

bool audio_player_play(const audio_note_t *sequence, size_t count, uint32_t now_tick)
{
    if (tone_callback == NULL || sequence == NULL || count == 0U)
    {
        return false;
    }
    for (size_t index = 0U; index < count; ++index)
    {
        if (sequence[index].duration_ticks == 0U)
        {
            return false;
        }
    }
    notes = sequence;
    note_count = count;
    note_index = 0U;
    note_start_tick = now_tick;
    playing = true;
    return set_tone(notes[0].frequency_hz);
}

bool audio_player_process(uint32_t now_tick)
{
    if (!playing)
    {
        return true;
    }
    const size_t previous_index = note_index;
    while ((uint32_t)(now_tick - note_start_tick) >= notes[note_index].duration_ticks)
    {
        note_start_tick += notes[note_index].duration_ticks;
        ++note_index;
        if (note_index == note_count)
        {
            return audio_player_stop();
        }
    }
    return note_index == previous_index || set_tone(notes[note_index].frequency_hz);
}

bool audio_player_stop(void)
{
    playing = false;
    return tone_callback != NULL && set_tone(0U);
}

bool audio_player_is_playing(void)
{
    return playing;
}
