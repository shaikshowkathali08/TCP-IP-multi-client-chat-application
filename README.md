TCP/IP Multi-Client Chat Application

A real-time Multi-Client Chat Application developed in C using TCP/IP socket programming and pthreads. This project allows multiple clients to connect to a central server and communicate simultaneously through a client-server architecture.

---

--> Features

- Multi-client communication
- Real-time message broadcasting
- TCP/IP socket programming
- Multi-threading using pthread
- Client-server architecture
- Command-line chat interface
- Reliable communication using TCP

---

--> Technologies Used

| Technology | Purpose |
|---|---|
| C Language | Core programming |
| TCP/IP Protocol | Network communication |
| Socket Programming | Client-server communication |
| pthread Library | Multi-threading |
| Linux/Unix | Execution environment |

---

--> Concepts Used

- Socket Programming
- TCP/IP Communication
- Client-Server Architecture
- Multi-threading
- Structures
- Arrays
- Functions
- Pointers

---

--> Project Structure

```text
tcp-ip-multi-client-chat-application/
│
├── server.c
├── client.c
└── README.md
```

---

--> How to Compile

1. Compile Server

```bash
gcc server.c -o server -pthread
```

2. Compile Client

```bash
gcc client.c -o client -pthread
```

---

--> How to Execute

Step 1: Run Server

```bash
./server
```

Output:

```text
=====================================
 Multi-Client Chat Server Started
 Listening on port 8080
=====================================
```

---

Step 2: Run Client

Open another terminal and execute:

```bash
./client
```

Enter your name:

```text
Enter your name: 
```

---

Step 3: Run Multiple Clients

Open multiple terminals and run:

```bash
./client
```

Now clients can communicate with each other in real time.

---

--> Sample Output

1. Server Output

```text
Multi-Client Chat Server Started
Listening on port 8080

Shaik Ali joined the chat.
Shaik Showkath joined the chat.

Shaik Ali: Hi Showkath
Shaik Showkath: Hello Ali
Shaik Ali: How are you maan
Shaik Showkath: Fine broo
```

---

2. Client Output

```text
Enter your name: Shaik Ali
Connected to server. Type 'exit' to leave.

Shaik Showkath: Hello Ali
Shaik Showkath: Fine broo
```

---

--> Flowchart

```text
                    +----------------------+
                    |        START         |
                    +----------------------+
                               |
                               v
                 +---------------------------+
                 | Create Server Socket      |
                 +---------------------------+
                               |
                               v
                 +---------------------------+
                 | Bind Socket to IP & Port  |
                 +---------------------------+
                               |
                               v
                 +---------------------------+
                 | Listen for Connections    |
                 +---------------------------+
                               |
                               v
                 +---------------------------+
                 | Client Connection Request |
                 +---------------------------+
                               |
                               v
                 +---------------------------+
                 | Accept Client Connection  |
                 +---------------------------+
                               |
                               v
                 +---------------------------+
                 | Create Thread for Client  |
                 +---------------------------+
                               |
                               v
                 +---------------------------+
                 | Receive Message from      |
                 | Client                    |
                 +---------------------------+
                               |
                               v
                 +---------------------------+
                 | Broadcast Message to      |
                 | Other Clients             |
                 +---------------------------+
                               |
                               v
                 +---------------------------+
                 | Client Disconnects?       |
                 +---------------------------+
                         | Yes        | No
                         v            |
              +-------------------+  |
              | Close Client      |  |
              | Socket            |  |
              +-------------------+  |
                         |           |
                         +-----------+
                               |
                               v
                    +----------------------+
                    |         END          |
                    +----------------------+
```

---

--> Applications

- Online Chat Systems
- Messaging Applications
- Group Communication Platforms
- Networking Practice Projects
- Real-time Communication Systems

---

--> Advantages

- Supports multiple clients simultaneously
- Reliable communication using TCP
- Fast real-time messaging
- Demonstrates practical networking concepts
- Easy to understand and execute

---

--> Conclusion

This project demonstrates real-time communication using TCP/IP socket programming in C. It provides practical understanding of networking, multi-threading, and client-server communication concepts.

---


--> Author

Shaik Ali
