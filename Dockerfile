# Build stage
FROM ubuntu:22.04 as builder

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    git \
    libssl-dev \
    libasio-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# Copy CMake configuration
COPY CMakeLists.txt .

# Copy source code and static assets
COPY src/ src/
COPY include/ include/

# Build project
RUN mkdir build && cd build && \
    cmake .. && \
    make -j$(nproc)

# Final minimal stage
FROM ubuntu:22.04

RUN apt-get update && apt-get install -y \
    libssl-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# Copy the built binary and necessary data folders
COPY --from=builder /app/build/password_analyzer .
COPY public/ public/
COPY data/ data/

EXPOSE 8080

CMD ["./password_analyzer"]
