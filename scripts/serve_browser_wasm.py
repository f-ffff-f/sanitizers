#!/usr/bin/env python3

from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer


class WasmHandler(SimpleHTTPRequestHandler):
    def end_headers(self):
        self.send_header("Cross-Origin-Opener-Policy", "same-origin")
        self.send_header("Cross-Origin-Embedder-Policy", "require-corp")
        super().end_headers()


def main():
    server = ThreadingHTTPServer(("127.0.0.1", 8000), WasmHandler)
    print("Serving http://127.0.0.1:8000/browser.html")
    server.serve_forever()


if __name__ == "__main__":
    main()

