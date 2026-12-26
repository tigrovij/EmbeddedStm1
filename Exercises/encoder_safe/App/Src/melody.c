#include "melody.h"

#include <stddef.h>

typedef struct
{
    uint16_t frequency_hz;
    uint16_t duration_ms;
} note_t;

/* Each sequence lasts 1100 ms including the final silent interval. */
static const note_t success_notes[] =
{
    {1047U, 160U},
    {0U, 40U},
    {1319U, 160U},
    {0U, 40U},
    {1568U, 160U},
    {0U, 40U},
    {2093U, 300U},
    {0U, 200U},
};

static const note_t error_notes[] =
{
    {1109U, 120U},
    {1047U, 120U},
    {1109U, 120U},
    {1047U, 120U},
    {0U, 100U},
    {784U, 300U},
    {0U, 220U},
};

static melody_tone_fn tone_callback;
static const note_t *notes;
static size_t note_count;
static size_t note_index;
static uint32_t note_start_ms;
static bool playing;

/* Передає частоту драйверу та зупиняє мелодію в разі помилки. */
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

/* Прив'язує функцію керування тоном та вимикає звук. */
bool melody_init(melody_tone_fn set_tone_callback)
{
    tone_callback = set_tone_callback;
    playing = false;
    return tone_callback != NULL && tone_callback(0U);
}

/* Запускає мелодію обраного результату з першої ноти. */
bool melody_play(melody_kind_t kind, uint32_t now_ms)
{
    if (tone_callback == NULL)
    {
        return false;
    }
    switch (kind)
    {
        case MELODY_SUCCESS:
            notes = success_notes;
            note_count = sizeof(success_notes) / sizeof(success_notes[0]);
            break;
        case MELODY_ERROR:
            notes = error_notes;
            note_count = sizeof(error_notes) / sizeof(error_notes[0]);
            break;
        default:
            return false;
    }
    note_index = 0U;
    note_start_ms = now_ms;
    playing = true;
    return set_tone(notes[0].frequency_hz);
}

/* Перемикає ноти за часом і завершує мелодію без затримок. */
bool melody_process(uint32_t now_ms)
{
    if (!playing)
    {
        return true;
    }
    const size_t previous_index = note_index;
    while ((uint32_t)(now_ms - note_start_ms) >= notes[note_index].duration_ms)
    {
        note_start_ms += notes[note_index].duration_ms;
        ++note_index;
        if (note_index == note_count)
        {
            return melody_stop();
        }
    }
    /* A late poll skips expired notes, without playing a burst of old tones. */
    return note_index == previous_index || set_tone(notes[note_index].frequency_hz);
}

/* Зупиняє програвання та вимикає звук. */
bool melody_stop(void)
{
    playing = false;
    return tone_callback != NULL && tone_callback(0U);
}

/* Повертає true, поки програвач обробляє ноти або паузи. */
bool melody_is_playing(void)
{
    return playing;
}
