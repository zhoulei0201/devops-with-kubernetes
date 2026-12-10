import uuid
import time
from datetime import datetime,timezone
import threading
from http.server import HTTPServer, BaseHTTPRequestHandler
random_string = str(uuid.uuid4())
def get_timestamp():
    return datetime.now(timezone.utc).isoformat(
        timespec="milliseconds"
    ).replace("+00:00", "Z")
def log_output():
    while True:
        timestamp = get_timestamp()
        print(f"{timestamp}: {random_string}", flush=True)
        time.sleep(5)

class Handler(BaseHTTPRequestHandler):
    def do_GET(self):
        body = f"{get_timestamp()}: {random_string}"

        self.send_response(200)
        self.send_header("Content-Type", "text/plain")
        self.end_headers()
        self.wfile.write(body.encode("utf-8"))

thread = threading.Thread(
    target=log_output,
    daemon=True
)

thread.start()
server = HTTPServer(("0.0.0.0", 3000), Handler)
server.serve_forever()
