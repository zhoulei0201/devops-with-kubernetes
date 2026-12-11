FROM debian:bookworm-slim AS builder
RUN apt-get update && \
    apt-get install -y --no-install-recommends \
    g++ cmake make && \
    rm -rf /var/lib/apt/lists/*
WORKDIR /app
COPY main.cpp CMakeLists.txt ./
COPY include/ include/
RUN cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && \
    cmake --build build
FROM debian:bookworm-slim
RUN apt-get update && \
    apt-get install -y --no-install-recommends \
    libstdc++6 curl ca-certificates && \
    rm -rf /var/lib/apt/lists/*
WORKDIR /app
COPY --from=builder /app/build/todo-app /app/todo-app
CMD ["./todo-app"]
