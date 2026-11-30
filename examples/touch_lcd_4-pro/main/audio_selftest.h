#pragma once

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*audio_selftest_status_cb_t)(const char *status);

void audio_selftest_set_status_cb(audio_selftest_status_cb_t cb);

/* Create the worker and bring up the codec. Call after the UI exists. */
void audio_selftest_start(void);

/* Record a few seconds from the mic, then play that clip on the speaker. */
bool audio_selftest_request(void);

#ifdef __cplusplus
}
#endif
