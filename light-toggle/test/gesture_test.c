// cc -Wall -Wextra -Werror test/gesture_test.c -o /tmp/g && /tmp/g
#include <stdio.h>
#include "../worker_src/c/gesture.h"

static int bad;
// Shakes at the given times, with the light on since `lit` (-1: off). Expects `want` switches.
static void check(const char *what, int lit, const int *at, int n, int want) {
  Phase phase = IDLE;
  int got = 0, due = 0;
  for (int i = 0, wait; i < n; i++) {
    while (due && due <= at[i]) {
      gesture_time_up(&phase, &wait);
      due = wait ? due + wait : 0;
    }
    got += gesture_shake(&phase, lit >= 0 && at[i] - lit >= SHAKE_GAP_MIN, &wait);
    if (wait) due = at[i] + wait;
  }
  if (got != want) { printf("FAIL %s: %d, not %d\n", what, got, want); bad++; }
}
#define CHECK(what, lit, want, ...) do { const int at[] = { __VA_ARGS__ }; \
  check(what, lit, at, sizeof(at) / sizeof(at[0]), want); } while (0)

int main(void) {
  CHECK("two shakes, light on", 0, 1, 1000, 1500);
  CHECK("light off", -1, 0, 1000, 1500);
  CHECK("one shake", 0, 0, 1000);
  CHECK("one shake seen twice", 0, 0, 1000, 1100);
  CHECK("two shakes, each seen twice", 0, 1, 1000, 1100, 1500, 1600);
  CHECK("too slow", 0, 0, 1000, 2500, 4000);
  CHECK("slow, then two quick", 0, 1, 1000, 3000, 3500);
  CHECK("the first shake woke the light", 990, 0, 1000, 1500);
  CHECK("woken by a shake, then two more", 990, 1, 1000, 1500, 2000);
  CHECK("a long burst switches once", 0, 1, 1000, 1400, 1800, 2200, 2600);
  CHECK("on, then off later", 0, 2, 1000, 1500, 5000, 5500);
  printf("%d failed\n", bad);
  return bad != 0;
}
