from http.server import HTTPServer, BaseHTTPRequestHandler
from pathlib import Path
from urllib.request import urlopen
from urllib.error import URLError
import os

def read_counter():
    with urlopen("http://ping-pong-svc:2345/pings",
                 timeout=5) as response:
        return int(response.read().decode("utf-8"))
LOG_FILE = Path("/app/files/output.log")

class Handler(BaseHTTPRequestHandler):
    def do_GET(self):
        try:
            message = os.getenv("MESSAGE")
            with open("/config/information.txt", "r") as f:
                information = f.read().strip()
            log_content = LOG_FILE.read_text(encoding="utf-8")
            counter = read_counter()
            body = (
                f"file content: {information}\n"
                f"env variable: MESSAGE={message}\n"
                f"{log_content.rstrip()}\n"
                f"Ping / Pongs: {counter}\n"
            )

            status = 200
        except FileNotFoundError:
            body = "Waiting for the first log entry...\n"
            status = 503
        except (URLError, TimeoutError):
            body = "Ping-pong service unavailable\n"
            status = 503
        data = body.encode("utf-8")
            
        self.send_response(status)
        self.send_header("Content-Type", "text/plain; charset=utf-8")
        self.send_header("Content-Length", str(len(data)))
        self.end_headers()
        self.wfile.write(data)


server = HTTPServer(("0.0.0.0", 3000), Handler)
server.serve_forever()
