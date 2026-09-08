import struct
import subprocess
import sys
import tempfile
import unittest
import zlib
from pathlib import Path

program = Path(sys.argv.pop(1)).resolve()


class TestCLI(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.path = Path(folder.name)

    def render(self, *args):
        return subprocess.run(
            [program, *args], cwd=self.path,
            capture_output=True, text=True, timeout=15
        )

    def test_png(self):
        result = self.render()
        self.assertEqual(
            (result.returncode, result.stdout, result.stderr),
            (0, "saved cube.png\n", "")
        )
        data = (self.path / "cube.png").read_bytes()
        self.assertEqual(data[:8], b"\x89PNG\r\n\x1a\n")
        self.assertEqual(struct.unpack(">IIBB", data[16:26]), (800, 600, 8, 2))

        pos = 8
        compressed = bytearray()
        while pos < len(data):
            size = int.from_bytes(data[pos:pos+4], "big")
            chunk = data[pos+4:pos+8+size]
            crc = int.from_bytes(data[pos+8+size:pos+12+size], "big")
            self.assertEqual(zlib.crc32(chunk), crc)
            if chunk[:4] == b"IDAT":
                compressed.extend(chunk[4:])
            pos += size+12

        self.assertEqual(chunk, b"IEND")
        self.assertEqual(len(zlib.decompress(compressed)), (800*3+1)*600)
        result = self.render("another cube.png")
        self.assertEqual(result.returncode, 0)
        self.assertEqual((self.path / "another cube.png").read_bytes(), data)

    def test_usage(self):
        result = self.render("a", "b")
        self.assertEqual((result.returncode, result.stdout), (2, ""))
        self.assertEqual(result.stderr, f"usage: {program} [output.png]\n")
        self.assertEqual(list(self.path.iterdir()), [])

    def test_open_failure(self):
        result = self.render("missing/cube.png")
        self.assertEqual(
            (result.returncode, result.stdout, result.stderr),
            (1, "", "cannot open missing/cube.png\n")
        )
        (self.path / "missing").mkdir()
        self.assertEqual(self.render("missing/cube.png").returncode, 0)

    @unittest.skipUnless(Path("/dev/full").is_char_device(), "needs /dev/full")
    def test_write_failure(self):
        result = self.render("/dev/full")
        self.assertEqual(
            (result.returncode, result.stdout, result.stderr),
            (1, "", "cannot write /dev/full\n")
        )


if __name__ == "__main__":
    unittest.main()
