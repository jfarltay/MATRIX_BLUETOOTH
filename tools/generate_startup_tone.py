#!/usr/bin/env python3
"""Generate the original MATRIX startup signature as PCM WAV.
This WAV is a master source. PS3 XMB previews require a valid ATRAC3 SND0.AT3,
which must be encoded with a compatible ATRAC encoder before packaging.
"""
import math, wave, struct
RATE = 44100
DURATION = 1.35
NOTES = ((392.00, 0.00, 0.30), (523.25, 0.24, 0.34), (659.25, 0.52, 0.62))
frames = bytearray()
for i in range(int(RATE * DURATION)):
    t = i / RATE
    value = 0.0
    for frequency, start, length in NOTES:
        x = t - start
        if 0 <= x < length:
            attack = min(1.0, x / 0.025)
            release = min(1.0, (length - x) / 0.12)
            envelope = max(0.0, min(attack, release))
            value += 0.24 * envelope * (
                math.sin(2 * math.pi * frequency * x)
                + 0.22 * math.sin(2 * math.pi * frequency * 2 * x)
            )
    fade = max(0.0, min(1.0, t / 0.05, (DURATION - t) / 0.18))
    value += 0.045 * fade * math.sin(2 * math.pi * 130 * t)
    value = max(-0.95, min(0.95, value))
    frames.extend(struct.pack("<h", int(value * 32767)))
with wave.open("assets/MATRIX_STARTUP_MASTER.wav", "wb") as output:
    output.setnchannels(1)
    output.setsampwidth(2)
    output.setframerate(RATE)
    output.writeframes(frames)
print("Generated assets/MATRIX_STARTUP_MASTER.wav")
