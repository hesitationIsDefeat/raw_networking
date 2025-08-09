# Raw Networking

## Overview
This project demonstrates how to create and send raw TCP packets directly to a target port without using prebuilt tools or protocols like HTTPS.
It consists of two main components:
- **Client (C)** – Manually builds IP and TCP packets from scratch and sends raw TCP packets over the network.
- **Server (Python + Flask)** – A minimal API that receives and processes the packets sent by the client.

The project is intended for learning purposes — to explore low-level networking concepts like packet structure, checksums, pseudo headers, and raw socket programming.

---

## Features
### Implemented
- **Custom packet construction**:
  - Defined `struct`s for:
    - IPv4 header
    - TCP header
    - TCP pseudo header (for checksum calculation)
- **Checksum functions**:
  - Generic `checksum()` for IP header
  - `tcp_checksum()` for TCP header + payload

### Planned
- Full client-side TCP packet creation.
- Raw socket transmission of crafted TCP packets from the C client directly to the target server port.
- Server-side packet parsing and validation.
- More advanced error handling and logging.

---

## Project Structure
```
project/
├── client/                 # C client code
│   ├── checksum.c
│   ├── checksum.h
│   ├── ipv4.h
│   ├── main.c
│   ├── pseudo_header.h
│   └── tcp.h
├── server/                 # Python Flask server
│   ├── app.py
│   └── requirements.txt
├── .gitignore  
└── README.md
```

---

## Requirements
### Client (C)
- GCC or Clang
- OpenSSL (for HTTPS connection)
- POSIX-compatible system (Linux, BSD, macOS, etc.)

### Server (Python)
- Python 3.8+
- Flask

---

## Running the Project
### 1. Start the server
```bash
cd server
pip install -r requirements.txt
openssl req -x509 -newkey rsa:4096 -keyout key.pem -out cert.pem -days 365 -nodes
sudo python3 app.py
```

### 2. Build and run the client
```bash
cd client
gcc main.c checksum.c -o client -lssl -lcrypto
./client
```

---

## Notes
- Root privileges might be required for raw socket operations.
- This project is **for educational purposes only**.  
  Do **not** use it to send crafted packets to systems you don’t own or control.

---

## License
MIT License — feel free to use, modify, and share under the same terms.