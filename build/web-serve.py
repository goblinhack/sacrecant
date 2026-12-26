#!/usr/bin/env python3
"""Serve the web build with the headers browsers require before they allow threads.

Usage: build/web-serve.py [directory] [port]
"""
import functools
import http.server
import sys


class Handler(http.server.SimpleHTTPRequestHandler):
    def end_headers(self):
        self.send_header("Cross-Origin-Opener-Policy", "same-origin")
        self.send_header("Cross-Origin-Embedder-Policy", "require-corp")
        super().end_headers()


directory = sys.argv[1] if len(sys.argv) > 1 else "."
port = int(sys.argv[2]) if len(sys.argv) > 2 else 8000
print(f"Serving {directory} on http://localhost:{port}/sacrecant.html")
http.server.ThreadingHTTPServer(("localhost", port), functools.partial(Handler, directory=directory)).serve_forever()
