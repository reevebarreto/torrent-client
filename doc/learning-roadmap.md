# BitTorrent Client — Learning Roadmap

A structured guide to the theory, networking concepts, and build order for writing a BitTorrent client from scratch in C++.

---

## 1. The BitTorrent Protocol — start here

Read the **official BitTorrent specification** first. It's surprisingly readable:

- [BEP 3 — The BitTorrent Protocol Specification](https://www.bittorrent.org/beps/bep_0003.html) — this is the core spec
- [BEP index](https://www.bittorrent.org/beps/bep_0000.html) — optional extensions you can add later (DHT, magnet links, etc.)

---

## 2. Concepts you need to understand

### Bencoding

BitTorrent uses a custom serialization format called **bencode** for `.torrent` files and peer messages.

| Type    | Example          | Decoded value       |
|---------|------------------|---------------------|
| Integer | `i42e`           | 42                  |
| String  | `4:spam`         | "spam"              |
| List    | `l4:spami42ee`   | ["spam", 42]        |
| Dict    | `d3:cow3:mooe`   | {"cow": "moo"}      |

You'll write a bencode parser as your very first task. It's small and self-contained — good warm-up.

### .torrent file structure

Once you can parse bencode, a `.torrent` file is just a bencoded dictionary containing:

- `info` — piece length, piece hashes (SHA-1), file names/sizes
- `announce` — the tracker URL
- `announce-list` *(optional)* — list of backup trackers
- `comment`, `created by`, etc. *(optional)*

### The info hash

The **info hash** is a SHA-1 hash of the raw bencoded `info` dictionary. It uniquely identifies a torrent and is used everywhere — when talking to trackers and when connecting to peers.

### Pieces and blocks

The torrent's total data is split into fixed-size **pieces** (e.g. 256 KB each). Each piece has a SHA-1 hash stored in the `.torrent` file — you verify downloaded data against it.

Peers transfer data in smaller **blocks** (typically 16 KB) within a piece. You request blocks, assemble them into a piece, verify the hash, then write to disk.

---

## 3. Networking concepts you need

### TCP basics

Peer connections use plain TCP. You need to understand:

- Sockets: `socket()`, `connect()`, `bind()`, `listen()`, `accept()`, `send()`, `recv()`
- Blocking vs non-blocking I/O
- How to frame messages over a stream (TCP has no message boundaries — you handle this yourself using length-prefix framing)

### The peer wire protocol

Once connected to a peer over TCP, you exchange a specific sequence of messages:

1. **Handshake** — fixed 68-byte message, includes the info hash and your peer ID
2. **Bitfield** — peer tells you which pieces it has
3. **Interested / Not Interested** — you express intent to download
4. **Choke / Unchoke** — peer controls whether it will upload to you
5. **Request / Piece / Cancel** — you request 16 KB blocks; peer sends data back

All messages after the handshake are length-prefixed:

```
[4 bytes: length][1 byte: message ID][payload]
```

### HTTP (for tracker communication)

The tracker is a server that tells you which peers have the torrent. You send it an HTTP GET request with query parameters (info hash, your peer ID, port, bytes downloaded/uploaded/left), and it responds with a bencoded list of peers (IP + port pairs).

You need to know how to:
- Construct and send an HTTP GET request (via POSIX sockets or `libcurl`)
- URL-encode binary data (the info hash must be percent-encoded)
- Parse the response body as bencode

### UDP trackers *(optional — skip initially)*

Many modern trackers use a UDP-based protocol instead of HTTP. Covered in [BEP 15](https://www.bittorrent.org/beps/bep_0015.html). Come back to this once the basic client works end-to-end.

---

## 4. C++ specifics you'll lean on

| Area            | What you'll use                                                              |
|-----------------|------------------------------------------------------------------------------|
| Networking      | POSIX sockets (`<sys/socket.h>`, `<netinet/in.h>`, `<arpa/inet.h>`)         |
| SHA-1 hashing   | OpenSSL (`<openssl/sha.h>`)                                                  |
| File I/O        | `std::fstream` with random-access writes (`seekp`)                           |
| Byte handling   | `std::vector<uint8_t>`, `htonl`/`ntohl` for network byte order               |
| Concurrency     | `std::thread`, `std::mutex`, `std::condition_variable`                       |
| Piece tracking  | `std::bitset` for tracking which pieces you have/need                        |

> **Note on async I/O:** Don't reach for `Boost.Asio` right away. Start with blocking sockets — they're easier to reason about. Add async I/O later once the protocol logic is solid.

---

## 5. Suggested build order

Build it in stages. Each stage should be independently runnable and testable before moving on.

### Stage 1 — Bencode parser
Parse a `.torrent` file and print the announce URL and piece count.  
*No networking involved — pure parsing logic and byte manipulation.*

### Stage 2 — Tracker communication
Send an HTTP GET to the tracker, parse the bencoded peer list, print IP:port pairs.

### Stage 3 — TCP peer connection + handshake
Connect to one peer over TCP and complete the BitTorrent handshake. Print success.

### Stage 4 — Peer wire protocol
Exchange bitfield / interested / unchoke messages. Request one 16 KB block and receive it.

### Stage 5 — Piece download + verification
Download a full piece, SHA-1 verify it against the hash in the `.torrent` file, write it to disk.

### Stage 6 — Multi-piece download
Download all pieces in order, assemble the final file.

### Stage 7 — Multiple peers (concurrency)
Connect to multiple peers simultaneously. Coordinate piece selection so peers aren't all fetching the same piece.

---

## 6. Reference material

| Resource | Notes |
|---|---|
| [BEP 3](https://www.bittorrent.org/beps/bep_0003.html) | The core spec — read it multiple times as you build each stage |
| [Beej's Guide to Network Programming](https://beej.us/guide/bgnet/) | Free, practical, C-focused but all applies to C++ |
| *Computer Networks: A Top-Down Approach* (Kurose & Ross) | Solid foundation for networking concepts |
| [Wireshark](https://www.wireshark.org/) | Capture real BitTorrent traffic — invaluable for debugging protocol behaviour |
| [qBittorrent source](https://github.com/qbittorrent/qBittorrent) | Reference implementation for when you're stuck on specific behaviour |

---

## 7. What to avoid early on

- **Don't start with async I/O.** Blocking sockets are simpler to reason about. Get everything working first.
- **Don't implement DHT / magnet links early.** That's a separate protocol stack on top of everything else. Add it once the basic client works.
- **Don't over-engineer the architecture upfront.** Get it working, then refactor. The structure will become clear once you've built each piece.
