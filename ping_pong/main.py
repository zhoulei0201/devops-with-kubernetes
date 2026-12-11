from http.server import HTTPServer, BaseHTTPRequestHandler
from urllib.parse import urlparse
import os
from pathlib import Path
counter = 0
COUNTER_FILE = Path(
    os.getenv("COUNTER_FILE", "/data/counter.txt")
)
def load_counter():
    if COUNTER_FILE.exists():
        return int(COUNTER_FILE.read_text())

    return 0
counter = load_counter()
def save_counter(value):
    temp_file = COUNTER_FILE.with_suffix(".tmp")
    temp_file.write_text(str(value))
    temp_file.replace(COUNTER_FILE)
class Handler(BaseHTTPRequestHandler):
    def do_GET(self):
        global counter
        if urlparse(self.path).path != "/pingpong":
            self.send_error(404)
            return
        body = f"pong {counter}"
        counter += 1
        save_counter(counter)

        self.send_response(200)
        self.send_header("Content-Type", "text/plain")
        self.end_headers()
        self.wfile.write(body.encode("utf-8"))

server = HTTPServer(("0.0.0.0", 3000), Handler)
server.serve_forever()