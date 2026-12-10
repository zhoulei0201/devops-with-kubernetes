from http.server import HTTPServer, BaseHTTPRequestHandler
from urllib.parse import urlparse

counter = 0

class Handler(BaseHTTPRequestHandler):
    def do_GET(self):
        global counter
        if urlparse(self.path).path != "/pingpong":
            self.send_error(404)
            return
        body = f"pong {counter}"
        counter += 1

        self.send_response(200)
        self.send_header("Content-Type", "text/plain")
        self.end_headers()
        self.wfile.write(body.encode("utf-8"))

server = HTTPServer(("0.0.0.0", 3000), Handler)
server.serve_forever()