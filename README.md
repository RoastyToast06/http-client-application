# HTTP Client Application — *"gttp"*

## ~Aiden Gomes

## Overview

This application was created as part of a Computer Networks (COIS-4310H) course project, emulating an HTTP communication process + data retrieval in a similar fashion to the GNU `wget` tool.

## Core Features

- Reading command-line arguments to identify valid URL paths
- Converting URL domains into a list of IP addresses, if multiple addresses exist, via DNS protocol
- Creating a socket to the destination IP address on port 80 (HTTP) to connect to the destination server for sending requests
- Sending an HTTP GET request to retrieve document and/or image data from the destination server as specified in the URL argument
- Retrieving and parsing the HTTP response 'packet' from the destination server for respective handling based on status code and body data
- Saving/Downloading the requested URL contents to a local file in the user's current directory

## Tech Stack

This program was implemented in C++ under the C++20 Standard. This program also uses POSIX API functions to execute its core features, such as `socket()` and `connect()`, so this program is intended for POSIX-compatible environments such as Linux and macOS.

The program implements HTTP parsing + handling logic without using high-level HTTP tools like `curl` or `wget` or using commands such as `exec()`. The DNS URL-to-address logic is achieved using a C++ networking tool (`getaddrinfo()`) to translate a given domain/hostname + port into a socket address, though the program currently does not use IPv6 networking or TLS encryption in HTTPS.

This project has been updated to use CMake for configuration. The CMake version required to run this program is version 3.20 or newer, which builds the executable in the 'build/' folder using the source code files in 'src/'.

## How to Run

### Prerequisites

- A C++ compiler with C++20 support
- CMake with a minimum version of 3.20; check versions of both using:

    ```text
    g++ --version
    cmake --version
    ```

- A terminal/command prompt (e.g. Bash, Terminal, etc.)

### Installation

1. Clone the project repository or download the project files
2. Navigate to the project directory
3. Compile the program using:

    ```text
    cmake -S . -B build
    cmake --build build
    ```

### Usage

Run the executable file with a destination URL as a command-line argument:

`./build/gttp <destination_URL>`

(Note: Multiple command-line arguments may be passed to the program)

For example usage, please refer to [Sample Output](./project-gttp.log)

## Limitations

Currently, the program only supports IPv4 connections and the standard HTTP protocol without TLS encryption (HTTPS). The client only connects to destination addresses on port 80, so future iterations may include HTTPS support.

Additionally, the HTTP response parsing logic only reports HTTP 3xx status codes rather than following them (e.g. reporting a new destination for responses with status codes 301 OR 302). Future iterations of this program may support redirection results from HTTP responses.
