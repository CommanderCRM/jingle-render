"""Integration tests for the two rendered movies."""

import json
import subprocess
import unittest
from fractions import Fraction


class MovieTest(unittest.TestCase):
    def check_movie(self, name, size, fps):
        path = f"build/{name}.mp4"
        streams = json.loads(
            subprocess.check_output(
                [
                    "ffprobe",
                    "-v",
                    "error",
                    "-count_frames",
                    "-show_streams",
                    "-of",
                    "json",
                    path,
                ]
            )
        )["streams"]
        self.assertEqual(len(streams), 2)
        video, audio = streams
        self.assertEqual((video["codec_name"], audio["codec_name"]), ("h264", "aac"))
        self.assertEqual((video["width"], video["height"]), size)
        self.assertEqual(Fraction(video["avg_frame_rate"]), fps)
        self.assertEqual(int(video["nb_read_frames"]), 7 * fps)
        self.assertEqual(int(audio["sample_rate"]), 48000)
        for stream in streams:
            self.assertAlmostEqual(float(stream["duration"]), 7.0, places=3)

        def decode(*args):
            return subprocess.check_output(
                ["ffmpeg", "-v", "error", "-xerror", "-i", path, *args, "-"]
            )

        pcm = decode("-vn", "-ac", "1", "-f", "s16le")
        self.assertTrue(any(pcm), "silent soundtrack")
        frames = decode(
            "-an", "-vf", "scale=32:24", "-pix_fmt", "gray", "-f", "rawvideo"
        )
        self.assertEqual(len(frames), 768 * fps * 7)
        self.assertNotEqual(frames[:768], frames[768 * fps * 3 : 768 * (fps * 3 + 1)])

    def test_goat(self):
        self.check_movie("goat", (1280, 960), 15)

    def test_rat(self):
        self.check_movie("rat", (1080, 1080), 30)


if __name__ == "__main__":
    unittest.main(verbosity=2)
