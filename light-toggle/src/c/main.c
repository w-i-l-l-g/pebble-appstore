// Light On/Off: opening this app switches the watch's light on until it is opened again, or
// until two quick shakes. It has no screen: a background worker (worker_src) holds the light
// and listens for shakes, in every app and watchface. Made to go on a Quick Launch button.
#include <pebble.h>
#include "../../worker_src/c/shared.h"

int main(void) {
  if (app_worker_is_running()) {
    AppWorkerMessage none = { 0 };
    app_worker_send_message(MESSAGE_SWITCH, &none);
  } else {
    persist_write_bool(PERSIST_START_ON, true);
    app_worker_launch();
  }
  exit_reason_set(APP_EXIT_ACTION_PERFORMED_SUCCESSFULLY);  // straight back to the watchface
  return 0;
}
