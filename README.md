# COIS-4310H: HTTP Client Application — *"gttp"*

### Aiden Gomes (0801606)

---

## Overview

This application was created as part of a Computer Networks course project, emulating an HTTP communication process + data retrieval in similar fashion to the GNU 'wget' tool.

## Core Features

- Reading command line arguments to identify valid URL paths
- Converting URL domains into a list of IP addresses, if multiple addresses exist, via DNS protocol
- Creating a socket to the destination IP address on port 80 (HTTP) to connect to the destination server for sending requests
- Sending an HTTP GET request to retrieve document and/or image data from the destination server as specified in the URL argument
- Retrieving and parsing the HTTP response 'packet' from the destination server for respective handling based on status code and body data
- Saving/Downloading the requested URL contents to a local file in the user's current directory, similar to how 'wget' functions

## Tech Stack

This program was implemented in C++ under the C++20 Standard as it uses the initializer `sockaddr_in`. This program also uses POSIX API functions to execute its core features, such as `socket()` and `connect()`, so this program is intended for POSIX-compatible environments such as Linux and macOS.

Moreover, the program implements an HTTP parsing + handling logic without using high-level HTTP tools like `curl` or `wget` or using commands such as `exec()`. The DNS URL-to-address logic is achieved using a C++ networking tool (`getaddrinfo()`) to translate a given domain/hostname + port into a socket address, though the program does not use IPv6 networking or TLS encryption in HTTPS.

## How to Run

1. Install a C++ compiler with C++20 support
2. Compile the main program (`g++ -std=c++20 -Wall program.cpp -o gttp` — also ensure header files `dns-parsing.hpp` and `http-handling.hpp` are inside the same directory to access core program functions)
3. Run the executable program with a command line argument (`./gttp <destination_url>`)

(Note: multiple command line arguments are allowed when executing the program)

## Example Usage

For example usage, please refer to [Sample Output](./project-gttp.log)

## Limitations

Currently, the program only supports IPv4 connections and standard HTTP without TLS encryption. The client only connects to destination addresses on port 80. Future iterations may include HTTPS support.

Additionally, the HTTP response parsing logic only reports HTTP 3xx status codes rather than following them (e.g. reporting a new destination for responses with status codes 301 OR 302). Future iterations of this program may support redirection results from HTTP responses.