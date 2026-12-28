# REDIS

Redis is an open-source, in-memory data structure store widely used as a low-latency database, cache, message broker, and streaming engine. Because it keeps active data in RAM rather than waiting on disk lookups for every read and write, it delivers fast response times for workloads like session storage, leaderboards, rate limiting, and real-time queues.
In this challenge, I am building my own Redis-compatible server from scratch in C++ to understand how production key-value stores work under the hood—from raw network sockets and protocol parsing to custom memory management and disk persistence.

# Goals & Core Features

• TCP Networking & Concurrency: Accept TCP connections on a server socket, handle multiple clients concurrently, and keep connections open across repeated requests.
• RESP Protocol Parsing: Decode incoming Redis Serialization Protocol (RESP) frames from raw byte streams and encode valid replies such as simple strings, bulk strings, integers, arrays, and errors.
• Core Commands: Support foundational commands including PING, ECHO, SET, GET, and DEL, plus key expiration options like PX and EX.
• In-Memory Storage Engine: Store keys and values in a custom open-addressing hash table with load-factor resizing and tombstone states (EMPTY, OCCUPIED, DELETED) so deletions never break linear probing chains.
• RDB Persistence: Parse binary Redis Database (RDB) snapshot files on startup to reload saved keys, values, and expiry timestamps back into memory.
• Stretch Milestones: Add list and pub/sub commands, active expiry cleanup, and basic replication handshake support (INFO, REPLCONF, PSYNC).

# How a Request Flows

1. A client opens a TCP connection and sends a command encoded in RESP.
2. The server reads the incoming bytes, splits complete frames, and extracts the command name and arguments.
3. The command handler runs the operation against the in-memory hash table and checks key expiry rules.
4. The server formats the result as a RESP reply and writes it back over the client socket.

# Why Build It from Scratch

Using a database teaches its API; rebuilding one teaches the trade-offs behind it. Implementing networking, protocol framing, hash-table collision handling, and binary file parsing by hand turns abstract systems concepts into working code.