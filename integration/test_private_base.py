"""Synthetic data only. These tests do not validate the commercial game."""
from hashlib import sha1
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

import private_base


class Integrity(unittest.TestCase):
    def setUp(self):
        tmp = TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.reference = Path(tmp.name) / "reference"
        self.reference.write_bytes(b"abcd")
        self.build = Path(tmp.name) / "build"
        self.build.write_bytes(b"abcd")

    def check(self, path):
        with patch.object(private_base, "SIZE", 4), \
             patch.object(private_base, "SHA1", sha1(b"abcd").hexdigest()), \
             patch("sys.argv", ["verify", str(self.reference), "--build", str(path)]):
            return private_base.main()

    def test_match(self):
        self.assertEqual(self.check(self.build), 0)

    def test_reject(self):
        self.assertEqual(self.check(self.reference), 1)
        self.build.write_bytes(b"abc")
        self.assertEqual(self.check(self.build), 1)
        self.build.write_bytes(b"abce")
        self.assertEqual(self.check(self.build), 1)
