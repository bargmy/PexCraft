#!/usr/bin/env python3
"""Send the current run's staged packages as Telegram document albums."""
import json
from pathlib import Path
import mimetypes
import os
import sys
import time
import urllib.error
import uuid
import urllib.request


def fail(msg: str) -> None:
    print(msg, file=sys.stderr)
    raise SystemExit(1)


def iter_paths():
    raw = os.environ.get("FILE_PATHS") or os.environ.get("FILE_PATH") or ""
    for line in raw.replace(";", "\n").splitlines():
        path = line.strip().strip('"')
        if path:
            yield path


def content_type(path: str) -> str:
    name = os.path.basename(path).lower()
    guessed = mimetypes.guess_type(name)[0]
    if guessed:
        return guessed
    if name.endswith(".apk"):
        return "application/vnd.android.package-archive"
    if name.endswith(".ipk"):
        return "application/vnd.debian.binary-package"
    if name.endswith((".appx", ".appxbundle", ".msix", ".msixbundle")):
        return "application/vnd.ms-appx"
    if name.endswith(".zip"):
        return "application/zip"
    if name.endswith(".cer"):
        return "application/pkix-cert"
    return "application/octet-stream"


def multipart(fields, files):
    boundary = "----pexcraft-" + uuid.uuid4().hex
    body = []
    for name, value in fields.items():
        body.append(
            (
                f"--{boundary}\r\n"
                f"Content-Disposition: form-data; name=\"{name}\"\r\n\r\n"
                f"{value}\r\n"
            ).encode("utf-8")
        )
    for field_name, path in files:
        filename = os.path.basename(path)
        body.append(
            (
                f"--{boundary}\r\n"
                f"Content-Disposition: form-data; name=\"{field_name}\"; filename=\"{filename}\"\r\n"
                f"Content-Type: {content_type(path)}\r\n\r\n"
            ).encode("utf-8")
        )
        with open(path, "rb") as f:
            body.append(f.read())
        body.append(b"\r\n")
    body.append(f"--{boundary}--\r\n".encode("utf-8"))
    return boundary, b"".join(body)


def build_files():
    root = os.environ.get("BUILD_DIR")
    if not root:
        for path in iter_paths():
            yield os.environ.get("BUILDER") or "PexCraft build", Path(path)
        return
    # download-artifact preserves one folder per builder, including matrix jobs.
    for folder in sorted(Path(root).glob("telegram-*")):
        for path in sorted(folder.rglob("*")):
            if path.is_file():
                yield folder.name[len("telegram-"):], path


def send_batch(token, chat_id, documents):
    fields = {"chat_id": chat_id}
    if len(documents) == 1:
        method = "sendDocument"
        path, caption = documents[0]
        fields["caption"] = caption
        files = [("document", path)]
    else:
        method = "sendMediaGroup"
        files = []
        media = []
        for i, (path, caption) in enumerate(documents):
            key = f"build{i}"
            files.append((key, path))
            media.append({"type": "document", "media": f"attach://{key}", "caption": caption})
        fields["media"] = json.dumps(media)
    boundary, data = multipart(fields, files)
    req = urllib.request.Request(
        f"https://api.telegram.org/bot{token}/{method}",
        data=data,
        headers={"Content-Type": f"multipart/form-data; boundary={boundary}"},
    )
    for attempt in range(3):
        try:
            response = urllib.request.urlopen(req, timeout=300)
        except urllib.error.HTTPError as exc:
            # An explicit size rejection means no album was delivered.
            # Split this batch only, never replay a previous successful one.
            if exc.code != 413 or len(documents) == 1:
                raise
            exc.close()
            middle = len(documents) // 2
            send_batch(token, chat_id, documents[:middle])
            send_batch(token, chat_id, documents[middle:])
            return
        except urllib.error.URLError as exc:
            # A response timeout can mean the document was already sent.
            # Only retry a timeout while writing the multipart request.
            if (attempt == 2 or not isinstance(exc.reason, TimeoutError)
                    or "write operation timed out" not in str(exc.reason).lower()):
                raise
            delay = 5 * (attempt + 1)
            print(f"Upload write timed out. Retrying in {delay}s.", flush=True)
            time.sleep(delay)
            continue
        with response:
            result = json.load(response)
            if not result.get("ok"):
                fail(result.get("description", "Telegram rejected the upload."))
            print(f"Sent {len(documents)} build file(s).")
        return


def main() -> int:
    token = os.environ.get("TOKEN", "").strip()
    chat_id = os.environ.get("CHAT_ID", "").strip()
    if not token:
        fail("Missing Telegram bot token. Add repository secret TOKEN.")
    if not chat_id:
        fail("Missing Telegram chat id. Set CHAT_ID in the workflow env.")

    commit = os.environ.get("COMMIT_NAME", "").strip()
    sha = os.environ.get("GITHUB_SHA", "")[:12]
    documents = []
    for builder, path in build_files():
        if not path.is_file():
            fail(f"Missing build file {path}")
        print(f"Staged {path.name} for {builder}", flush=True)
        caption = f"PexCraft build\nBuilder: {builder}\nCommit: {commit} - {sha}"
        documents.append((path, caption[:1024]))
    if not documents:
        fail("No build files available for Telegram.")

    # Telegram accepts 2–10 documents per album. Avoid a trailing singleton.
    while documents:
        size = 9 if len(documents) == 11 else 10
        send_batch(token, chat_id, documents[:size])
        del documents[:size]
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
