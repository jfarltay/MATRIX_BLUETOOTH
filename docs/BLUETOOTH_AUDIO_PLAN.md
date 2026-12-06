# MATRIX BLUETOOTH ENGINE — Audio architecture and compatibility

## Product target
- One user-facing PKG: MATRIX BLUETOOTH ENGINE (APPID MTXBT001).
- Device classes: Bluetooth headsets and USB headsets / supported USB audio dongles.
- Priority: preserve the highest-quality audio path the PS3 and selected device actually expose.
- Firmware target: CFW and HFW + HEN. HFW without HEN is not a homebrew runtime.

## Audio-path reality
PS3 homebrew cannot create missing Bluetooth profiles or recover audio bandwidth discarded by a low-bitrate voice path. The known BT/USB game-audio patch redirects game output through the headset/chat audio path; community testing reports reduced Bluetooth quality, while USB headsets generally fare better. This is not an equalizer setting and cannot be fixed by simply increasing volume or adding an EQ.

The implementation must distinguish these paths:
1. Native PS3 wireless stereo headset path, where the device and system expose it.
2. USB audio playback path, where the PS3 enumerates and exposes a supported USB audio device.
3. Legacy BT/USB game-audio redirection path, with an explicit quality warning and no claim of hi-fi.
4. Unsupported device/path, reported clearly rather than shown as connected.

A high-quality Bluetooth path is only possible when a real stereo-capable transport and compatible PS3 driver/system route are available. An external transmitter connected to a suitable console audio output is a separate hardware route, not something this PKG can turn on for every Bluetooth headset.

## Compatibility policy
- Do not claim "all headsets" or "all games". Compatibility depends on headset protocol, USB chipset, PS3 model, firmware, and enabled HEN/CFW patches.
- Do not claim one binary supports every PS3 firmware. Firmware-specific patches and offsets may differ. The PKG should detect known versions and disable unsupported patch operations.
- Keep CFW and HEN paths separate. HFW requires HEN to run homebrew; HFW alone cannot launch this application.
- Never overwrite system files or patch unknown firmware versions. Provide backup/restore and an explicit confirmation step for any future system-level patch.

## Planned application screens
- Animated MATRIX splash and XMB icon.
- Dashboard: firmware, CFW/HEN state, audio backend status.
- Devices: Bluetooth and USB device list from verified APIs only.
- Audio: output selection, safe volume controls, test tone only if a supported playback API exists.
- Microphone: input status/level meter only if a supported capture API exists.
- Game audio: enable/disable supported redirection with clear path and quality label.
- Compatibility: tested device/firmware/game matrix.
- Recovery: restore previous settings and report unsupported states.

## Development stages
1. Make the starter project build reproducibly and add truthful diagnostics.
2. Audit PS3 system modules and public homebrew interfaces for each target firmware.
3. Implement device enumeration and connection through confirmed interfaces.
4. Implement playback and capture separately; do not infer microphone support from playback.
5. Implement per-firmware CFW/HEN routing only after validating offsets and recovery.
6. Test a matrix of consoles, firmware, games, Bluetooth headsets, USB headsets, and dongles.
7. Publish a PKG only after the Actions build succeeds and a real-console test passes.

## Acceptance tests
- PKG installs and launches on each explicitly listed firmware target.
- Unsupported firmware is detected and left unchanged.
- A device is shown as connected only when the OS/backend confirms it.
- Audio path is labelled native stereo, USB, legacy redirected, or unavailable.
- Microphone status is tested independently.
- Game audio is verified in each listed game; no universal compatibility claim.
- Restore returns all changed settings/files to their recorded prior state.

## Current implementation status
The repository currently contains a starter entry point, Makefile, CI workflow, icon assets, and an interface header. The backend functions are declarations only. Bluetooth discovery, pairing, A2DP, USB audio streaming, microphone capture, game-audio routing, animated UI, and PKG validation are not implemented yet.
