import time
import uuid
from datetime import datetime, timezone
from pathlib import Path
import os
from pathlib import Path

COUNTER_FILE = Path(
    os.getenv("COUNTER_FILE", "/data/counter.txt")
)
def read_counter():
    try:
        return int(COUNTER_FILE.read_text())
    except FileNotFoundError:
        return 0
LOG_DIR = Path("/app/files")
LOG_FILE = LOG_DIR / "output.log"
random_string = str(uuid.uuid4())

def get_timestamp():
    return datetime.now(timezone.utc).isoformat(
        timespec="milliseconds"
    ).replace("+00:00", "Z")


LOG_DIR.mkdir(parents=True, exist_ok=True)

while True:
    line = f"{get_timestamp()}: {random_string}"

    with LOG_FILE.open("a", encoding="utf-8") as file:
        file.write(line + "\n")

    print(line, flush=True)
    time.sleep(5)
