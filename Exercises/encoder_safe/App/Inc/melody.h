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

/* Прив'язує callback тону (0 — тиша); програвач працює в основному циклі без HAL. */
bool melody_init(melody_tone_fn set_tone);
/* Починає вибрану мелодію від заданої часової мітки. */
bool melody_play(melody_kind_t kind, uint32_t now_ms);
/* Оновлює ноти й паузи за поточним часом без очікування. */
bool melody_process(uint32_t now_ms);
/* Перериває мелодію та вимикає звук. */
bool melody_stop(void);
/* Повідомляє, чи ще триває звукова послідовність із паузами. */
bool melody_is_playing(void);

#endif
