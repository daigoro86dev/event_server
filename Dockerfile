FROM debian:bookworm-slim

# Install required build tools
RUN apt-get update && apt-get install -y \
    cmake g++ make \
    && rm -rf /var/lib/apt/lists/*

# Set working directory
WORKDIR /app

# Copy project files
COPY . .

# Build
RUN mkdir build && cd build && cmake .. && make

# Expose default port
EXPOSE 8080

# Run the server (default port can be overridden with -p)
CMD ["./build/bin/event_server", "--port", "8080"]
