from http.server import HTTPServer, BaseHTTPRequestHandler
from pathlib import Path

LOG_FILE = Path("/app/files/output.log")

class Handler(BaseHTTPRequestHandler):
    def do_GET(self):
        try:
            body = LOG_FILE.read_text(encoding="utf-8")
            status = 200
        except FileNotFoundError:
            body = "Waiting for the first log entry...\n"
            status = 503

        data = body.encode("utf-8")

        self.send_response(status)
        self.send_header("Content-Type", "text/plain; charset=utf-8")
        self.send_header("Content-Length", str(len(data)))
        self.end_headers()
        self.wfile.write(data)


server = HTTPServer(("0.0.0.0", 3000), Handler)
server.serve_forever()
