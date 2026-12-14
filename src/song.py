import math, random, wave, array, sys

random.seed(8)
R = 48000
N = 7 * R
B = N // 16
out = [0.0] * N


def tone(start, n, dur, amp, mode, decay):
    f = 440 * 2 ** ((n - 69) / 12)
    L = int(B * dur)
    for i in range(L):
        t = i / R
        p = (f * t) % 1
        if mode == "bass":
            v = 4 * abs(p - 0.5) - 1
        elif mode == "hat":
            v = random.uniform(-1, 1)
        elif mode == "kick":
            v = math.sin(math.tau * (59 * t + 3.4 * (1 - math.exp(-45 * t))))
        else:
            v = (1 if p < mode else 0) - mode
        out[(int(start * B) + i) % N] += (
            amp * v * min(1, i / 150, (L - i) / 580) * math.exp(-t * decay)
        )


# MIDI notes, zero marks a hold or rest.
for i, n in enumerate([76, 76, 76, 0, 76, 76, 76, 0, 76, 79, 72, 74, 76]):
    if n:
        d = {2: 1.55, 6: 1.55, 12: 3.3}.get(i, 0.79)
        tone(i, n, d, 0.47, 0.5, 1.35)
        tone(i, n + 12, d, 0.19, 0.25, 7)
        tone(i + 0.375, n, d, 0.079, 0.5, 3)
for i in range(16):
    tone(
        i,
        [48, 43, 48, 43, 48, 43, 48, 43, 48, 52, 53, 43, 48, 43, 48, 43][i],
        0.87,
        0.27,
        "bass",
        1.8,
    )
    tone(i, 0, 0.35, 0.19 if i % 2 == 0 else 0.09, "kick", 20)
    tone(i + 0.5, 0, 0.19, 0.09, "hat", 45)
    if i % 2:
        tone(i, 0, 0.28, 0.14, "hat", 29)
    chord = (
        [60, 64, 67, 72]
        if i != 10 and i != 11
        else ([60, 65, 69, 72] if i == 10 else [59, 62, 67, 71])
    )
    for j, n in enumerate(chord):
        tone(i + j / 4, n, 0.21, 0.115, 0.25, 5)
for j, n in enumerate([79, 84, 88, 91]):
    tone(14 + j * 0.375, n, 0.72, 0.15, 0.25, 6)
for i in range(1, N):
    out[i] = 0.46 * out[i] + 0.54 * out[i - 1]
with wave.open(sys.argv[1], "wb") as w:
    w.setparams((1, 2, R, N, "NONE", ""))
    w.writeframes(array.array("h", (int(26700 * x) for x in out)).tobytes())
