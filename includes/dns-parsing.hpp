/*
    [ COIS-4310H: Course Project - HTTP DNS Parsing Module ]
    [ Aiden Gomes - 0801606] - Nov/Dec 2026

    This header file contains the function declarations for the DNS parsing module of the HTTP client application. The key functions of this module include:
        - Parsing a given URL to extract the domain name and path
        - Resolving the domain name into an IP address via DNS lookup
        - Returning the resolved IP address for further processing in the HTTP client application

    [ Relevant References Used: ]
    - https://www.rfc-editor.org/info/rfc9110/ 
    - https://man7.org/linux/man-pages/man3/getaddrinfo.3.html 
    - https://man7.org/linux/man-pages/man3/inet_ntop.3.html 
*/

#pragma once // Include guard to prevent multiple inclusions of this header file

#include <string>       // For std::string
#include <netdb.h>      // For getaddrinfo() and related structures
#include <arpa/inet.h>  // For inet_ntop() to convert IP addresses to string format
#include <vector>       // For std::vector to hold multiple IP addresses (aka a linked list of IP addresses)

using namespace std; // Use standard namespace for convenience

/*
    [ Function: parseURL ]

    This function takes a URL string as input and parses it to extract the domain name and path.
    It handles URLs with or without the protocol prefix (e.g., "http://", "https://") and returns a string containing the domain name and path for further processing.
*/
string parseURL(const string &url);


/*
    [ Function: resolveToIP ]

    This function takes a domain name string as input and resolves it to an IP address.
    It returns a list of IP addresses (as strings) corresponding to the resolved domain name for further processing in the HTTP client application.
    The purpose is to designate the destination server's IP address for socket creation and connection in the HTTP client application.
    [RFC 9110 Section 4.2.1]
*/
vector<string> resolveToIP(const string &domain);