# Event Loop Based Web Server (C++)

## 📌 Project Goals
This project is a **learning-oriented implementation** of an event-driven web server in C++.  
It demonstrates:
- Using an **event loop** with `select()` to handle multiple connections concurrently.
- Organizing code in an **OOP structure** (`Server`, `Connection`, `EventLoop`).
- Clean separation of **headers** (`include/`) and **sources** (`src/`).
- Building with **CMake** inside a `build/` directory.
- Graceful shutdown handling (signal + self-pipe trick).

This is **not production-grade**, but a hands-on exploration of how event-driven servers like Node.js or nginx work internally.

---

## 🏗️ Codebase Structure

```
event_server/
├── include/             # Header files
│   ├── Connection.h     # Handles client connections
│   ├── EventLoop.h      # Simple event loop abstraction
│   └── Server.h         # TCP server logic
├── src/                 # C++ source files
│   ├── Connection.cpp
│   ├── EventLoop.cpp
│   ├── Server.cpp
│   └── main.cpp
├── CMakeLists.txt       # CMake build configuration
├── Dockerfile           # Container build
└── README.md            # Project documentation (this file)
```

### 🔑 Key Components
- **Server**  
  - Listens on a given port (passed via CLI `--port <N>`).  
  - Uses `select()` to multiplex connections.  
  - Handles graceful shutdown on `SIGINT` (Ctrl+C).  

- **Connection**  
  - Wraps a client socket.  
  - Handles basic HTTP-like requests and returns a response.  

- **EventLoop**  
  - Abstraction layer over the main loop.  
  - Calls `Server::runOnce()` each cycle.  

---

## ⚙️ Local Build & Run

### Prerequisites
- C++17 compiler (`g++` or `clang++`)
- CMake (`>= 3.10`)
- Make

### Build
```bash
mkdir build && cd build
cmake ..
make
```

### Run
```bash
./bin/event_server --port 8080
```

Then visit: [http://localhost:8080](http://localhost:8080)

---

## 🐳 Dockerized Setup

### Build Image
```bash
docker build -t event-server .
```

### Run on default port (8080)
```bash
docker run --rm -p 8080:8080 event-server
```

### Run on custom port (9090)
```bash
docker run --rm -p 9090:9090 event-server ./build/bin/event_server --port 9090
```

---

## ✅ Implementation Details

- **I/O Multiplexing**: Uses `select()` to watch the server socket + active client sockets.  
- **Non-blocking Shutdown**: Implements a **self-pipe trick** so `select()` wakes up immediately on shutdown.  
- **OOP Design**: Clean separation between server, connection handling, and loop.  
- **Minimal HTTP Handling**: Returns a static response to any client request (educational purpose).  

---

## 🚀 Future Improvements

- Switch from `select()` → `epoll` (Linux) or `kqueue` (BSD/macOS) for scalability.  
- Implement a proper **thread pool** for request handling.  
- Add **HTTP parsing** and routing.  
- Containerize with a **multi-stage Dockerfile** for smaller runtime image.  

---

## ⚠️ Disclaimer
This project is built **for learning purposes only**.  
It is **not secure or efficient enough for production use**.

## 📜 License

[MIT](./LICENSE) © 2025 Bruno Maio