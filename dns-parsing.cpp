/*
    [ HTTP Client Application - DNS Parsing Module ]
    [ ~Aiden Gomes~ ] - Dec 2026

    This file contains the implementation of the DNS parsing functions for the HTTP client application.
    Key functions include:
        - Parsing a given URL to extract the domain name and path
        - Resolving the domain name into an IP address via DNS lookup
        - Returning the resolved IP address for further processing in the HTTP client application
*/

#include "includes/dns-parsing.hpp"
#include <iostream>
#include <string>
#include <netdb.h>
#include <arpa/inet.h>

using namespace std;

/*
    [ Function: parseURL ]

    This function takes a URL string as input and parses it to extract the domain name and path.
    It handles URLs with or without the protocol prefix (e.g., "http://") and returns a string containing the domain name and path for further processing.
*/
string parseURL(const string &url)
{
    // Find the '://' delimiter to identify the start of the domain name
    // Then extract the domain name & path from the URL by splitting the string at the appropriate indices
    size_t protocolPos = url.find("://");
    size_t pathPos = (protocolPos != string::npos) ? url.find('/', protocolPos + 3) : url.find('/'); // protocolPos + 3 to skip past the '://'

    string domainName = (protocolPos != string::npos) ? url.substr(protocolPos + 3, pathPos - (protocolPos + 3)) : url.substr(0, pathPos);
    string pathName = (pathPos != string::npos) ? url.substr(pathPos) : "/"; // Default to root path if no path is specified

    return domainName + pathName; // Return the combined domain name and path for further processing
}


/*
    [ Function: resolveToIP ]

    This function takes a domain name string as input and resolves it to an IP address.
    It returns a list of IP addresses (as strings) corresponding to the resolved domain name for further processing in the HTTP client application.
    The main purpose is to designate the destination server's IP address for socket creation and connection in the HTTP client application.
*/
vector<string> resolveToIP(const string &domain)
{
    // Init addrinfo struct to specify the desired socket type and protocol for the DNS lookup
    // We don't need to specify every field in the struct; we only need the ones relevant to our use case (IPv4, TCP stream sockets)
    struct addrinfo hints = {
        .ai_family = AF_INET,       // Allow only IPv4 addresses (just for simplicity; can be changed to AF_UNSPEC for both IPv4 and IPv6)
        .ai_socktype = SOCK_STREAM, // TCP stream sockets
    };

    struct addrinfo *res; // Pointer to hold the result of the DNS lookup

    // Perform the DNS lookup using getaddrinfo() to resolve the domain name to an IP address
    // getaddrinfo() takes the hostname (converted to C-style string), service (nullptr for default), the address hints (filtering results), and the result pointer to store the address
    int status = getaddrinfo(domain.c_str(), nullptr, &hints, &res);
    if (status != 0)
    {
        cerr << "Error: Unable to resolve domain name '" << domain << "' to an IP address. " << gai_strerror(status) << "\n\n"
             << endl;
        return {}; // Return an empty vector if the DNS lookup fails
    }

    // Collect the IP addresses into a strings list to return
    vector<string> ipAddresses;
    for (struct addrinfo *entry = res; entry != nullptr; entry = entry->ai_next)
    {
        char ipStr[INET_ADDRSTRLEN];                                     // Buffer to hold the string representation of the IP address
        struct sockaddr_in *ipv4 = (struct sockaddr_in *)entry->ai_addr; // Cast getaddrinfo() result to socket address to access the sin_addr field for IPv4 addresses
        inet_ntop(AF_INET, &(ipv4->sin_addr), ipStr, sizeof(ipStr));     // Convert the binary IP address to a string representation using inet_ntop()
        ipAddresses.push_back(string(ipStr));                            // Add the resolved IP address to the list of IP addresses
    }

    freeaddrinfo(res); // Free the memory allocated for the addrinfo struct after use

    return ipAddresses; // Return the list of resolved IP addresses for further processing
}