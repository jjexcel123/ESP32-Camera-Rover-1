# Operation and recovery

## Controls

- Touch the joystick; speed scales with distance from its center. The live-speed slider scales the joystick command beneath the persistent maximum-speed cap.
- Use direction buttons or WASD/arrow keys. Press Space or the STOP button for an immediate stop request.
- Enter the administrator password in the Administrator section before driving or changing settings. The page keeps the credential in memory only until logout/page close.
- Motor commands are authenticated. If a request receives an authentication error, the page asks you to log in again.
- If fresh commands stop arriving, the independent motor-safety task sets both PWM outputs to zero after the configured command timeout. This remains active even while the portal is servicing a request.
- Disconnecting the browser or Wi-Fi therefore stops the rover after the timeout; reboot always begins with zero motor output.

## Settings

The settings page changes AP SSID/password, admin password, optional home Wi-Fi credentials, max speed, timeout, ramp, motor direction inversions/trims, and camera size/JPEG quality. Numeric values are range-checked before saving. Camera changes apply after restart.

AP-only mode is available by clearing saved home Wi-Fi settings. The reset action clears all NVS settings and restarts; first-boot credentials are regenerated and printed to Serial. If the board's active-low reset button is identified, configure `PIN_FACTORY_RESET` to allow a 3-second hold at boot to factory-reset settings. It is disabled by default.

If credentials are forgotten before a physical reset button is mapped, erase the ESP32 NVS/flash over USB using Espressif's documented flashing tools, then upload the firmware again. This removes saved rover settings and causes new AP/admin credentials to be printed on first boot.

## Known limitations before hardware validation

- Motor and camera functions are intentionally unavailable until the exact pin maps are filled in and verified.
- No motor battery/regulator combination is certified by this firmware. Select and measure a safe supply before motor power is connected.
- MJPEG is an unauthenticated stream on TCP port 81. WPA2 protects the standalone AP, but clients on the configured home network may be able to view the feed.
- HTTP Basic Authentication is not encrypted. Keep the rover on a trusted local network.
