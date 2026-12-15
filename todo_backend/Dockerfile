FROM debian:bookworm-slim AS builder

RUN apt-get update && \
    apt-get install -y --no-install-recommends \
    g++ cmake make libpq-dev && \
    rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY main.cpp CMakeLists.txt ./
COPY include/ include/

RUN cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && \
    cmake --build build

FROM debian:bookworm-slim

RUN apt-get update && \
    apt-get install -y --no-install-recommends \
    libstdc++6 libpq5 && \
    rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY --from=builder /app/build/todo-backend /app/todo-backend

CMD ["./todo-backend"]