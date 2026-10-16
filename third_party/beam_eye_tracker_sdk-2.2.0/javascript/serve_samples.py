#!/usr/bin/env python3
"""
Serve the Beam SDK JavaScript samples with headers required by Emscripten pthreads.
"""
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
import argparse
import os
import threading
import time
from urllib.parse import parse_qs, urlparse


class CrossOriginIsolatedHandler(SimpleHTTPRequestHandler):
    def do_GET(self):
        parsed_url = urlparse(self.path)
        if parsed_url.path == "/delay-load":
            query = parse_qs(parsed_url.query)
            seconds = float(query.get("seconds", ["0"])[0])
            time.sleep(max(0.0, seconds))
            payload = b""
            self.send_response(204)
            self.send_header("Content-Length", str(len(payload)))
            self.end_headers()
            return
        super().do_GET()

    def end_headers(self):
        self.send_header("Cache-Control", "no-store, no-cache, must-revalidate, max-age=0")
        self.send_header("Pragma", "no-cache")
        self.send_header("Expires", "0")
        self.send_header("Cross-Origin-Opener-Policy", "same-origin")
        if urlparse(self.path).path.startswith("/samples/cockpit_view"):
            self.send_header("Cross-Origin-Embedder-Policy", "credentialless")
        else:
            self.send_header("Cross-Origin-Embedder-Policy", "require-corp")
        self.send_header("Cross-Origin-Resource-Policy", "same-origin")
        super().end_headers()


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--host", default="127.0.0.1")
    parser.add_argument("--port", type=int, default=8765)
    parser.add_argument("--duration-seconds", type=float, default=None)
    args = parser.parse_args()

    javascript_root = Path(__file__).resolve().parent
    os.chdir(javascript_root)

    server = ThreadingHTTPServer((args.host, args.port), CrossOriginIsolatedHandler)
    print(f"Serving Beam SDK JavaScript samples at http://{args.host}:{args.port}/samples/")
    if args.duration_seconds is not None:
        timer = threading.Timer(args.duration_seconds, server.shutdown)
        timer.daemon = True
        timer.start()
    server.serve_forever()


if __name__ == "__main__":
    main()
