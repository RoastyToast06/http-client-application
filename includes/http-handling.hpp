/*
    [ HTTP Client Application - HTTP Protocol Handling - Header File ]
    [ Aiden Gomes ] - Nov/Dec 2026

    This header file contains the function declarations for the HTTP handling module of the HTTP client application.
    Key functions include:
        - Creating a HTTP GET request to send to the destination server via a created socket (in main)
        - Receiving the HTTP response from the destination server via the created socket
        - Downloading the response data to a local file with the appropriate file extension based on the content type
    The HTTP handling module is responsible for managing the communication between the HTTP client application and the destination server.
    That way, the HTTP client application can retrieve the HTML elements from the destination server and process them accordingly.

    [ Relevant References Used: ]
    - https://www.rfc-editor.org/info/rfc9110/ 
    - https://www.rfc-editor.org/info/rfc2616/ 
    - https://developer.mozilla.org/en-US/docs/Web/HTTP/Guides/Messages 
    - https://www.w3schools.com/cpp/ref_fstream_ofstream.asp 
    - https://www.geeksforgeeks.org/cpp/stdstringdata-in-c/ 
*/

#pragma once // Include guard to prevent multiple inclusions of this header file (likely wouldn't happen, but it's good practice to include anyway)

#include <string>  // For std::string
#include <fstream> // For std::ofstream to write response data to a file
#include <vector>  // For std::vector to hold mulitple strings

using namespace std; // Use standard namespace for convenience

/*
    [ Function: createHTTPRequest ]

    This function takes a URL string as input and creates a HTTP GET request string to send to the destination server.
    It returns the created GET request string for sending and receiving the response from the destination server.
    The request header is based off the HTTP/1.1 protocol [RFC 9110 Section 3.9 + RFC 2616 Section 5.1]
*/
string createHTTPRequest(const string &domain, const string &path);


/*
    [ Function: processHTTPResponse ]   
    
    This function takes an HTTP response string as input and processes it to output the respective information to the user.
    The output returned to the user is a string corresponding to the HTTP status code and the HTML elements retrieved from the destination server.
*/
vector<string> processHTTPResponse(const string &response);

/*
    [ Function: downloadResponseToFile ]

    This function takes an HTTP response and saves it to a local file with the specified path and content type.
    It returns a string indicating the result of the download operation, including the file size and timestamp of the download completion.
*/
string downloadResponseToFile(const string &response, const string &path, const string &contentType);
