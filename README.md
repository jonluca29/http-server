- Only GET is fully implemented — PUT, POST, and DELETE are recognized but not handled
- Single-threaded: one request is handled at a time
- Only serves `text/html` content
## Build
 
Requires GCC or Clang and Make.
 
```bash
make
```
 
## Usage
 
Place any `.html` files you want to serve in the same directory as the binary, then run:
 
```bash
./server
```
 
The server listens on port `3490`. Visit [http://localhost:3490](http://localhost:3490) in your browser — it will serve `index.html` by default.
 
## Project Structure
 
```
.
├── server.c        # Entry point: socket setup, accept loop, request routing
├── getMethod.c     # GET handler: sends HTTP response header and file body
├── getMethod.h     # Header for getMethod.c
└── Makefile
```

