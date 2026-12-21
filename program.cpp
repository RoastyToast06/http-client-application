/*
    [ HTTP Client Application - 'gttp' ]
    [ ~Aiden Gomes~ ] - Nov/Dec 2026

    This program is a custom HTTP client application similar to Linux's `wget`.
    The key functions of this program include:
        - Entering a destination URL to retrieve the HTML elements from the command line argument
        - Parsing the URL domain into an IP address via DNS
        - Connecting to the destination IP address via a TCP handshake
        - Sending an HTTP GET request to the destination to attempt retrieving data
        - Parsing the response data and printing the HTML elements to the console
        - Downloading the HTML elements to a local file if the user chooses to do so
    
    Compilation: `g++ std=c++20 [-Wall] program.cpp dns-parsing.cpp http-handling.cpp -o gttp`
    Usage: `./gttp <destination_url>`

    (I named my program `gttp` just cause my last name starts with a G and the project revolves around HTTP, also sounds better than `G-get` or something similar)

    [ Relevant References Used: ]
    - https://www.rfc-editor.org/info/rfc9110/ 
    - https://www.rfc-editor.org/info/rfc2616/ 
*/

#include <iostream>         // For standard I/O functions
#include <sys/socket.h>     // For socket functions
#include <netinet/in.h>     // For sockaddr_in structure
#include <unistd.h>         // For close() function to close sockets
#include "includes/dns-parsing.hpp"  // For DNS parsing functions
#include "includes/http-handling.hpp" // For HTTP handling functions

// -- Globals & Constants -- //
const int DEST_PORT = 80;  // Default HTTP port

using namespace std;

int main(int argc, char *argv[]) 
{
    if (argc == 1)
    {
        cerr << "Usage: ./gttp <destination_url>" << endl;
        return 1;
    }

    // To operate on multiple command line arguments, we can iterate through each argument
    for (int i = 1; i < argc; i++)
    {
        // Extract the destination URL from the command line argument and parse it
        // (aka split the URL into its domain name & path components)
        string destinationURL = argv[i];
        string parsedURL = parseURL(destinationURL);

        // Print the parsed URL to the console in similar fashion to `wget`
        // Format consists of `--<YYYY-MM-DD> <timestamp>-- <parsed_url>` to indicate the start of the request
        time_t now = time(nullptr);

        // Use strftime() to format the timestamp in a human-readable format (YYYY-MM-DD HH:MM:SS)
        char timestamp[20];
        strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", localtime(&now));

        cout << "--" << timestamp << "-- http://" << parsedURL << endl;  // Include the protocol prefix back in for output consistency with `wget`

        // Resolve the domain name to an IP address
        string domainName = parsedURL.substr(0, parsedURL.find('/')); 
        cout << "Resolving " << domainName << " -> ";

        vector<string> ipAddresses = resolveToIP(domainName);

        // Function already prints error message, so skip to the next command line argument (if there are any) instead of exiting the program
        if (ipAddresses.empty()) continue; 

        for (const auto& ip : ipAddresses) cout << "... " << ip;
        cout << endl;

        // Now that we have a valid IP address, we can proceed to socket creation to attempt connecting to the destination server
        // AF_INET specifies IPv4, SOCK_STREAM specifies TCP, and 0 lets the system choose the appropriate protocol (TCP in this case)
        int socketForRequest = socket(AF_INET, SOCK_STREAM, 0);
        if (socketForRequest < 0)
        {
            cerr << "Error: Unable to create socket for HTTP request.\n\n" << endl;
            continue; // Skip to the next command line argument instead of exiting the program, so the other URLs can still be processed
        }

        // Set up the sockaddr_in structure to specify the destination server's address and port
        struct sockaddr_in destAddr = {
            .sin_family = AF_INET,                             // IPv4
            .sin_port = htons(DEST_PORT),                      // Convert port number to network byte order
            .sin_addr = { inet_addr(ipAddresses[0].c_str()) }  // Convert IP address string to binary form (taking the first resolved IP address for simplicity)
        };

        cout << "Connecting to " << parsedURL << " [ " << ipAddresses[0] << " ]:" << DEST_PORT << "...";

        // Attempt to connect to the destination server using the socket and the specified address
        if (connect(socketForRequest, (struct sockaddr*)&destAddr, sizeof(destAddr)) < 0)
        {
            cerr << "Error: Unable to connect to the destination server at " << ipAddresses[0] << ":" << DEST_PORT << "\n\n" << endl;
            continue;
        }

        cout << " connected." << endl;

        // Create the HTTP GET request
        // First extract the path from the parsed URL, defaulting to "/" if no path is specified [RFC 9110 Section 4.2.3]
        string pathName = (parsedURL.find('/') != string::npos) ? parsedURL.substr(parsedURL.find('/')) : "/";
        string httpRequest = createHTTPRequest(domainName, pathName);

        // Send GET request to the destination server via the created socket
        // Use a while loop to account for partial sends, ensuring that the entire request is sent before proceeding
        int bytesSent = send(socketForRequest, httpRequest.c_str(), httpRequest.length(), 0);
        while (bytesSent > 0)
        {
            if (bytesSent == -1)
            {
                cerr << "Error: Unable to send HTTP request to the destination server." << endl;
                break;
            }

            // If not all bytes were sent, continue sending the remaining bytes
            bytesSent = send(socketForRequest, httpRequest.c_str() + bytesSent, httpRequest.length() - bytesSent, 0);
        }

        cout << "HTTP request sent, awaiting response..."; 

        // Continuously receive the HTTP response from the destination server until the connection is closed
        string response;    // String to hold the received response data
        char buffer[4096];  // Buffer to hold the received data
        while (true)
        {
            // Receive data from the destination server via the socket
            // (sizeof(buffer) - 1) is used to leave space for the null terminator
            ssize_t bytesReceived = recv(socketForRequest, buffer, sizeof(buffer) - 1, 0);
            
            // Check for errors or end of data
            // If bytesReceived is negative, an error occurred during the receive operation
            if (bytesReceived < 0)
            {
                cerr << "Error: Unable to receive data from the destination server." << endl;
                break; // Exit the loop if there is an error receiving data
            }
    
           // If bytesReceived is zero, it indicates that the connection has been closed by the server
           else if (bytesReceived == 0) break;
    
           // If bytesReceived is positive, we have received data from the server
           // Use append() to add the received data to the response string, ensuring that we only append the actual number of bytes received
           else response.append(buffer, bytesReceived);
        }
    
        close(socketForRequest); // Close the socket after receiving the response

        // Process the received HTTP response into a string vector to extract both status code and content-type
        vector<string> processedResponse = processHTTPResponse(response);

        // If the response wasn't successful (i.e., not a 200 OK), print the error message and exit
        if (processedResponse[1].find("Error") != string::npos)
            cout << processedResponse[1] << endl;

        else
        {
            // Also print the file size and content type to match the `wget` output format
            cout << "Length: " << processedResponse[1].size() << " [" << processedResponse[2] << "]" << endl;

            // Download the HTML elements to a local file
            string downloadResult = downloadResponseToFile(processedResponse[1], pathName, processedResponse[2]);
            cout << downloadResult << endl;
        }

        cout << "\n\n"; // Add spacing between multiple command line arguments for clarity
    }

    
    return 0;
}