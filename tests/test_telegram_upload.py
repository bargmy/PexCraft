"""Offline checks for the final Actions job. No network or bot credentials."""
import io
import json
import os
import sys
import tempfile
import unittest
from contextlib import redirect_stdout, redirect_stderr
from email.parser import BytesParser
from email.policy import default
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / ".github/scripts"))
import telegram_upload_file as upload


class UploadTest(unittest.TestCase):
    def check_run(self, count, sizes):
        with tempfile.TemporaryDirectory() as root, patch.dict(os.environ, {
            "TOKEN": "fake", "CHAT_ID": "123", "BUILD_DIR": root, "COMMIT_NAME": "test"
        }, clear=True), patch.object(upload.urllib.request, "urlopen") as post:
            post.side_effect = lambda *a, **k: io.BytesIO(b'{"ok":true}')
            for i in range(count):
                folder = Path(root) / f"telegram-Builder {i:02}"
                folder.mkdir()
                (folder / "build.zip").write_bytes(bytes([i]))
            (Path(root) / "unrelated.txt").write_text("ignore")
            with redirect_stdout(io.StringIO()), redirect_stderr(io.StringIO()):
                if count:
                    self.assertEqual(upload.main(), 0)
                else:
                    with self.assertRaises(SystemExit):
                        upload.main()
            self.assertEqual(len(post.call_args_list), len(sizes))
            seen = []
            for call, size in zip(post.call_args_list, sizes):
                req = call.args[0]
                header = "Content-Type: " + req.get_header("Content-type") + "\r\n\r\n"
                msg = BytesParser(policy=default).parsebytes(header.encode() + req.data)
                parts = {p.get_param("name", header="content-disposition"): p.get_payload(decode=True)
                         for p in msg.iter_parts()}
                self.assertEqual(parts.pop("chat_id"), b"123")
                if size == 1:
                    self.assertTrue(req.full_url.endswith("/sendDocument"))
                    media = [{"media": "attach://document", "caption": parts.pop("caption").decode()}]
                else:
                    self.assertTrue(req.full_url.endswith("/sendMediaGroup"))
                    media = json.loads(parts.pop("media"))
                self.assertEqual(len(media), size)
                for doc in media:
                    index, = parts.pop(doc["media"].removeprefix("attach://"))
                    self.assertIn(f"Builder {index:02}", doc["caption"])
                    seen.append(index)
                self.assertFalse(parts)
            self.assertEqual(seen, list(range(count)))

    def test_size_rejection(self):
        with patch.object(upload.urllib.request, "urlopen") as post, redirect_stdout(io.StringIO()):
            post.side_effect = [
                upload.urllib.error.HTTPError("test", 413, "Too large", {}, None),
                io.BytesIO(b'{"ok":true}'), io.BytesIO(b'{"ok":true}'),
            ]
            upload.send_batch("fake", "123", [(__file__, "one"), (__file__, "two")])
            self.assertEqual([c.args[0].full_url.split("/")[-1] for c in post.call_args_list],
                             ["sendMediaGroup", "sendDocument", "sendDocument"])

    def test_batch_boundaries(self):
        for count, sizes in [(0, []), (1, [1]), (9, [9]), (10, [10]), (11, [9, 2]), (14, [10, 4])]:
            with self.subTest(count=count):
                self.check_run(count, sizes)


if __name__ == "__main__":
    unittest.main()
