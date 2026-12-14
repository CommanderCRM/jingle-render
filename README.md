# Jingle Render

Render two holiday animations from scratch, each set to seven seconds of *Jingle Bells*.
C++ builds the models from triangles and renders every frame on the CPU. Python synthesizes
the music. FFmpeg reads the RGB frames from a pipe and combines them with the soundtrack
to produce an MP4.

![A goat on a checkerboard floor and a rat on a snowy platform turn as snow falls](docs/demo.gif)

The GIF is silent. Both MP4s feature the same 8-bit arrangement.

## Quick start

You'll need Bash, GNU Make, a C++17 compiler, Python 3.9 or later, and FFmpeg with
ffprobe, libx264, and an AAC encoder. The Python scripts use only the standard library.
The build has been tested on macOS with Apple Clang.

Run either command from the project root.

| Command | Output | Render resolution | MP4 resolution and frame rate |
| --- | --- | --- | --- |
| `make goat` | `build/goat.mp4` | 320×240 | 1280×960 at 15 fps |
| `make rat` | `build/rat.mp4` | 2160×2160 | 1080×1080 at 30 fps |

Open the MP4 in a media player and turn on repeat. Each model completes one full
rotation in seven seconds. The `build/` directory also contains the compiled executables
and the mono soundtrack, `music.wav`.

## How it works

- The [renderer](src/render.hpp) rotates vertices around the Y axis and projects them
  onto the screen. It shades each triangle with a single color and uses a depth buffer
  to hide surfaces behind other objects.
- The [goat](src/goat.cpp) takes shape from a series of cross sections. Dithering and
  five bits per color channel give the gradients a grainy texture. FFmpeg scales each
  frame up by a factor of four using nearest-neighbor interpolation.
- The [rat](src/rat.cpp) is built from ellipsoids, rings, and tubes. FFmpeg downsamples
  each frame with a Lanczos filter to smooth the edges.
- The [synthesizer](src/song.py) arranges the melody over 16 beats and adds bass,
  arpeggios, and drums. The [Makefile](Makefile) runs FFmpeg to combine video and audio.

## Try it yourself

**Change the colors.** Near the top of [goat.cpp](src/goat.cpp), change `red` from
`0xff1423` to `0x10bf68` and run `make goat`. The hat and collar will turn green.

**Reshape the goat.** Look for calls to `row(y, z, x, rx, rz, color)` in `scene()`.
The first three arguments position the center of a cross section in Y, Z, X order.
The next two set its radii along the X and Z axes. Call `b.clear()` to start a separate part.

**Edit the tune.** Change the MIDI note numbers in `song.py`. A zero skips the start
of a new note on that beat.

## Tests

Run `make test` to build both videos and run the two [integration tests](tests/check.py).
They decode both MP4s and check the codecs, dimensions, frame rates, audio sample rate,
track durations, and frame counts. They also check that the picture changes and the audio
contains a signal. Play the videos to judge the visuals and sound quality.
