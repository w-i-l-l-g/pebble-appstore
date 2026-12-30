// Holds the light on, and switches it on two quick shakes. Runs all the time.
#include <pebble_worker.h>
#include "gesture.h"
#include "shared.h"

// These work in a worker, but pebble_worker.h leaves them out.
void light_enable(bool enable);
bool light_is_on(void);
void vibes_short_pulse(void);
void vibes_double_pulse(void);
void backlight_service_subscribe(void (*handler)(bool on));

static bool s_held;
static bool s_lit;  // on for a moment already, so not just woken by the shake itself
static AppTimer *s_lit_timer, *s_gesture_timer;
static Phase s_phase;

static void switch_light(void) {
  s_held = !s_held;
  light_enable(s_held);
  if (s_held) vibes_short_pulse();
  else vibes_double_pulse();
}

static void lit_a_while(void *context) {
  s_lit_timer = NULL;
  s_lit = true;
}

static void backlight_changed(bool on) {
  if (s_lit_timer) app_timer_cancel(s_lit_timer);
  s_lit_timer = on ? app_timer_register(SHAKE_GAP_MIN, lit_a_while, NULL) : NULL;
  s_lit = false;
}

static void gesture_timer(void *context);

static void count_down(int wait) {
  if (!wait) return;
  if (s_gesture_timer) app_timer_cancel(s_gesture_timer);
  s_gesture_timer = app_timer_register(wait, gesture_timer, NULL);
}

static void gesture_timer(void *context) {
  int wait;
  s_gesture_timer = NULL;
  gesture_time_up(&s_phase, &wait);
  count_down(wait);
}

static void shaken(AccelAxisType axis, int32_t direction) {
  int wait;
  if (gesture_shake(&s_phase, s_lit, &wait)) switch_light();
  count_down(wait);
}

static void message(uint16_t type, AppWorkerMessage *data) {
  if (type == MESSAGE_SWITCH) switch_light();
}

int main(void) {
  s_lit = light_is_on();
  backlight_service_subscribe(backlight_changed);
  accel_tap_service_subscribe(shaken);
  app_worker_message_subscribe(message);
  // The watch also starts workers by itself, for example after a reboot. Then the light stays off.
  if (persist_read_bool(PERSIST_START_ON)) {
    persist_delete(PERSIST_START_ON);
    switch_light();
  }
  worker_event_loop();
  if (s_held) light_enable(false);
  return 0;
}
