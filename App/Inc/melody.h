#ifndef SAFE_MELODY_H
#define SAFE_MELODY_H

#include <stdbool.h>
#include <stdint.h>

typedef enum
{
    MELODY_SUCCESS,
    MELODY_ERROR,
} melody_kind_t;

typedef bool (*melody_tone_fn)(uint32_t frequency_hz);

/* Portable main-loop player; the callback sets a tone, or zero for silence. */
bool melody_init(melody_tone_fn set_tone);
bool melody_play(melody_kind_t kind, uint32_t now_ms);
bool melody_process(uint32_t now_ms);
bool melody_stop(void);
bool melody_is_playing(void);

#endif
