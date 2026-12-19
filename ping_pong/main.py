from http.server import HTTPServer, BaseHTTPRequestHandler
from urllib.parse import urlparse
import os
import psycopg
import time
def get_connection():
    return psycopg.connect(
        host=os.environ["POSTGRES_HOST"],
        port=5432,
        dbname=os.environ["POSTGRES_DB"],
        user=os.environ["POSTGRES_USER"],
        password=os.environ["POSTGRES_PASSWORD"],
        connect_timeout=5
    )
def init_db():
    with get_connection() as conn:
        with conn.cursor() as cur:
            cur.execute("""
                CREATE TABLE IF NOT EXISTS counters (
                    id INTEGER PRIMARY KEY,
                    count INTEGER NOT NULL
                )
            """)

            cur.execute("""
                INSERT INTO counters (id, count)
                VALUES (1, 0)
                ON CONFLICT (id) DO NOTHING
            """)
def get_counter():
    with get_connection() as conn:
        with conn.cursor() as cur:
            cur.execute("""
                SELECT count FROM counters
                WHERE id = 1
            """)
            return cur.fetchone()[0]
def increment_counter():
    with get_connection() as conn:
        with conn.cursor() as cur:
            cur.execute("""
                UPDATE counters
                SET count = count + 1
                WHERE id = 1
                RETURNING count - 1
            """)
            return cur.fetchone()[0]
def wait_for_db():
    while True:
        try:
            init_db()
            print("Database initialized", flush=True)
            break
        except psycopg.OperationalError:
            print("Waiting for database...", flush=True)
            time.sleep(2)
class Handler(BaseHTTPRequestHandler):
    def do_GET(self):
        path = urlparse(self.path).path
        if self.path == "/pingpong":
            count = increment_counter()
            body = f"pong {count}\n"

        elif self.path == "/pings":
            body = str(get_counter())
        elif self.path == "/":
            body = "OK"

        else:
            self.send_error(404)
            return
        
        self.send_response(200)
        self.send_header("Content-Type", "text/plain")
        self.end_headers()
        self.wfile.write(body.encode("utf-8"))

wait_for_db()

server = HTTPServer(("0.0.0.0", 3000), Handler)
server.serve_forever()