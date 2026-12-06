#include <assert.h>
#include <stddef.h>
#include <stdio.h>

#include "melody.h"

static uint32_t frequency;
static unsigned callback_count;
static bool reject_tones;

static bool set_frequency(uint32_t hz)
{
    ++callback_count;
    if (reject_tones && hz != 0U)
    {
        return false;
    }
    frequency = hz;
    return true;
}

int main(void)
{
    assert(!melody_play(MELODY_SUCCESS, 0U));
    assert(!melody_init(NULL));
    assert(melody_init(set_frequency));
    assert(!melody_is_playing() && frequency == 0U);

    assert(melody_play(MELODY_SUCCESS, 100U));
    assert(melody_is_playing() && frequency == 1047U);
    const unsigned initial_calls = callback_count;
    assert(melody_process(259U));
    assert(frequency == 1047U && callback_count == initial_calls);
    assert(melody_process(260U) && frequency == 0U);
    assert(melody_process(300U) && frequency == 1319U);
    assert(melody_process(460U) && frequency == 0U);
    assert(melody_process(500U) && frequency == 1568U);
    assert(melody_process(660U) && frequency == 0U);
    assert(melody_process(700U) && frequency == 2093U);
    assert(melody_process(1000U) && frequency == 0U);
    assert(melody_process(1199U) && melody_is_playing());
    assert(melody_process(1200U) && !melody_is_playing());

    assert(melody_play(MELODY_ERROR, 0U) && frequency == 1109U);
    assert(melody_process(120U) && frequency == 1047U);
    assert(melody_process(240U) && frequency == 1109U);
    assert(melody_process(360U) && frequency == 1047U);
    assert(melody_process(480U) && frequency == 0U);
    assert(melody_process(580U) && frequency == 784U);
    assert(melody_process(880U) && frequency == 0U);
    assert(melody_process(1100U) && !melody_is_playing());

    /* A late poll emits only the current note, rather than expired notes. */
    assert(melody_play(MELODY_SUCCESS, 100U));
    const unsigned before_skip = callback_count;
    assert(melody_process(750U) && frequency == 2093U);
    assert(callback_count == before_skip + 1U);
    assert(melody_process(50000U) && !melody_is_playing() && frequency == 0U);

    /* Time wraps without shortening a note or preventing completion. */
    assert(melody_play(MELODY_SUCCESS, UINT32_MAX - 50U));
    assert(melody_process(108U) && frequency == 1047U);
    assert(melody_process(109U) && frequency == 0U);
    assert(melody_process(149U) && frequency == 1319U);
    assert(melody_process(1049U) && !melody_is_playing());

    assert(melody_play(MELODY_ERROR, 0U));
    assert(melody_stop() && frequency == 0U && !melody_is_playing());
    const unsigned stopped_calls = callback_count;
    assert(melody_process(5000U) && callback_count == stopped_calls);
    assert(melody_play(MELODY_SUCCESS, 5001U) && frequency == 1047U);
    assert(melody_stop());
    assert(!melody_play((melody_kind_t)99, 0U));
    assert(!melody_is_playing());

    reject_tones = true;
    assert(!melody_play(MELODY_SUCCESS, 0U));
    assert(!melody_is_playing() && frequency == 0U);
    reject_tones = false;
    assert(melody_play(MELODY_ERROR, 0U));
    reject_tones = true;
    assert(!melody_process(120U));
    assert(!melody_is_playing() && frequency == 0U);

    puts("Melody tests passed: both sequences, pauses, cancellation, late polls, wrap, callback errors.");
    return 0;
}
