# Light On/Off

Keeps a Pebble Time 2's backlight on, in every app and watchface, until you switch it off.

- Open the app to switch the light on. Open it again to switch it off. It has no screen, so it suits a Quick Launch button.
- While the screen is lit, two quick shakes also switch it.
- One buzz means on, two means off.

A background worker holds the light and listens for shakes. Keeping the light on uses more battery.

`npm test` checks the shake timing.
