#ifndef AUDIO_PLAYER_H
#define AUDIO_PLAYER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define AUDIO_PLAYER_TICK_MS 50U

typedef struct
{
    uint16_t frequency_hz;
    uint16_t duration_ticks;
} audio_note_t;

typedef bool (*audio_tone_fn)(uint32_t frequency_hz);

bool audio_player_init(audio_tone_fn set_tone);
bool audio_player_play(const audio_note_t *sequence, size_t count, uint32_t now_tick);
bool audio_player_process(uint32_t now_tick);
bool audio_player_stop(void);
bool audio_player_is_playing(void);

#endif
