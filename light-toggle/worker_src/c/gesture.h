#pragma once
#include <stdbool.h>

// Decides when shakes mean "switch the light". Knows nothing about Pebble, so it can be tested
// on a computer. It is timed by countdowns, not the clock: the watch's clock can be off by a
// second for a moment, and jumps when the phone sets it.

#define SHAKE_GAP_MIN 250   // ms. Closer together than this is one shake, there and back
#define SHAKE_GAP_MAX 1200  // further apart than this is two separate movements
#define REST_AFTER 1500     // ignore shakes this long after switching

typedef enum { IDLE, SAME_SHAKE, WAIT_SECOND, REST } Phase;

// After either call, if `*wait` is not 0, restart the countdown: gesture_time_up is due then.

// `lit`: the light was already on before this shake. Returns true to switch the light.
static inline bool gesture_shake(Phase *phase, bool lit, int *wait) {
  *wait = 0;
  if (*phase == IDLE && lit) {
    *phase = SAME_SHAKE;
    *wait = SHAKE_GAP_MIN;
  } else if (*phase == WAIT_SECOND) {
    *phase = REST;
    *wait = REST_AFTER;
    return true;
  }
  return false;
}

static inline void gesture_time_up(Phase *phase, int *wait) {
  *wait = *phase == SAME_SHAKE ? SHAKE_GAP_MAX - SHAKE_GAP_MIN : 0;
  *phase = *phase == SAME_SHAKE ? WAIT_SECOND : IDLE;
}
