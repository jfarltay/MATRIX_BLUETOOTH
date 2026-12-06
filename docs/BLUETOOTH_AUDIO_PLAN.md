# MATRIX BLUETOOTH ENGINE — Audio foundation

## Selected target
- PS3 homebrew package (PKG), APPID MTXBT001
- CFW first; HFW requires HEN to launch homebrew. A normal HFW installation without HEN cannot run this application.
- Requested device classes: Bluetooth headsets and USB audio headsets/dongles.
- Priority: best practical audio quality, without claiming universal compatibility.

## Important platform constraint
A PS3 homebrew application cannot assume it can replace the console-wide game audio route or enable generic Bluetooth A2DP. The public homebrew starter does not contain a Bluetooth stack, pairing implementation, audio driver, or a system-wide audio-routing service.

The implementation must first identify interfaces actually available in the target GameOS/CFW/HEN environment. A user-space app may be limited to audio devices and APIs exposed to homebrew. Bluetooth pairing, A2DP sink/source roles, microphone input, and redirecting all game audio are separate capabilities and must be tested separately.

## Development stages
1. Keep the current starter build reproducible and add an in-app diagnostics screen.
2. Inventory available PS3 Bluetooth and USB audio modules/APIs on real hardware.
3. Implement discovery/pairing only through confirmed supported interfaces.
4. Implement an audio backend only for device classes that expose a usable playback path.
5. Test on CFW and HEN separately; publish a compatibility list based on real test results.
6. Produce a PKG through the existing GitHub Actions workflow.

## Initial acceptance tests
- PKG installs and launches on a supported CFW test console.
- PKG installs and launches under HEN on HFW (HFW alone is not a homebrew runtime).
- UI reports whether Bluetooth/USB audio interfaces are present.
- No device is labelled connected unless the system confirms it.
- No claim of game-wide audio routing until verified with an actual game.

## Current status
This document records the selected scope and constraints. It does not claim that Bluetooth discovery, pairing, microphone support, A2DP, or game-audio redirection is implemented.
