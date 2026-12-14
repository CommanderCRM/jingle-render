SHELL := /bin/bash
.SHELLFLAGS := -eo pipefail -c
.DELETE_ON_ERROR:
.PHONY: all goat rat test
all: goat rat
goat: build/goat.mp4
rat: build/rat.mp4

build:
	mkdir -p $@

build/%: src/%.cpp src/render.hpp | build
	$(CXX) -O3 -std=c++17 -Wall -Wextra $< -o $@

build/music.wav: src/song.py | build
	python3 $< $@

build/goat.mp4: input = -s 320x240 -framerate 15
build/goat.mp4: scaling = 1280:960:flags=neighbor
build/goat.mp4: quality = 12
build/rat.mp4: input = -s 2160x2160 -framerate 30
build/rat.mp4: scaling = 1080:1080:flags=lanczos
build/rat.mp4: quality = 15
build/goat.mp4: build/goat
build/rat.mp4: build/rat
build/goat.mp4 build/rat.mp4: build/music.wav Makefile
	set -o pipefail; $(@:.mp4=) | ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 $(input) -i - -i build/music.wav \
	  -vf 'scale=$(scaling):out_color_matrix=bt709,format=yuv420p' \
	  -colorspace bt709 -color_trc bt709 -color_primaries bt709 \
	  -c:v libx264 -preset fast -crf $(quality) -c:a aac -b:a 160k -movflags +faststart $@

test: all
	python3 tests/check.py
