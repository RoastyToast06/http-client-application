/*
    [ COIS-4310H: Course Project - HTTP Client Handling Module ]
    [ Aiden Gomes - 0801606] - Nov/Dec 2026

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

#include <string>   // For std::string
#include <fstream>  // For std::ofstream to write response data to a file

using namespace std; // Use standard namespace for convenience

/*
    [ Function: createHTTPRequest ]

    This function takes a URL string as input and creates a HTTP GET request string to send to the destination server.
    It returns the created GET request string for sending and receiving the response from the destination server.
    The request header is based off the HTTP/1.1 protocol [RFC 9110 Section 3.9 + RFC 2616 Section 5.1]
*/
string createHTTPRequest(const string& domain, const string& path)
{
    // Create the HTTP GET request string using the provided URL
    string httpRequest = "GET " + path + " HTTP/1.1\r\n" +  // Specify the HTTP method (GET), the path, and the HTTP version (1.1)
                         "Host: " + domain + "\r\n" +       // Specify the Host header with the domain name of the destination server
                         "Connection: close\r\n\r\n";       // Close connection after receiving response [RFC 2616 Section 8.1.2.1] (\r\n\r\n indicates the end of an HTTP header)

    return httpRequest; // Return the created HTTP GET request string for further processing
}


/*
    [ Function: processHTTPResponse ]

    This function takes an HTTP response string as input and processes it to output the respective information to the user.
    The output returned to the user is a string corresponding to the HTTP status code and the HTML elements retrieved from the destination server.
*/
vector<string> processHTTPResponse(const string& response)
{
    // Get the HTTP status code from the response header (first line)
    // Response header is formatted as "HTTP/1.1 <status code> <status message>" [RFC 9110 Section 3.9 + RFC 2616 Section 6.1.1]
    size_t statusCodePos = response.find("HTTP/1.1 ") + 9;
    string statusCode = response.substr(statusCodePos, 3);

    size_t bodyPos, contentTypePos;  // indices to hold the positions of the body and content-type in the response string
    string htmlBody, contentType;    // strings to hold the HTML body and content-type extracted from the response string
    
    // Handle the HTTP response based on the status code received
    // Only the most common codes are handled here, but more can be added if needed
    switch (stoi(statusCode))
    {
        case 200: 
            // On successful response, extract the HTML body from the response and return it to the user
            cout << "200 OK" << endl;

            // Also extract the HTML Content-Type from the header to determine if the response is an image or HTML text
            contentTypePos = response.find("content-type: ") + 14;                                                  // Add 14 to skip past the "content-type: " field and just get the value
            contentType = response.substr(contentTypePos, response.find("\r\n", contentTypePos) - contentTypePos);  // Subtract contentTypePos from the position of the next "\r\n" to get the length of the content-type value

            // Extract the HTML body from the response by finding the position of the delimiter ("\r\n\r\n") that separates the header from the body
            bodyPos = response.find("\r\n\r\n") + 4;
            htmlBody = response.substr(bodyPos);

            return {statusCode, htmlBody, contentType};

        // If the status code is different from 200, return a corresponding error message to the user
        case 301:
        case 302:
        {
            // If the response is a redirect (301 Moved Permanently), then extract the new location from the response header and return it to the user 
            // [RFC 2616 Section 10.3.2 & Section 10.3.3]
            cout << (statusCode == "301" ? "301 Moved Permanently" : "302 Found") << endl;
            size_t locationPos = response.find("location: ") + 10;
            string newLocation = response.substr(locationPos, response.find("\r\n", locationPos) - locationPos);  // Subtract locationPos from the position of the next "\r\n" to get the length of the new location value
            
            if (newLocation.empty()) newLocation = "Unknown"; // If the new location is empty, set it to "Unknown" to avoid returning an empty string

            if (statusCode == "301") 
                return {statusCode, "Error 301: Moved Permanently - The requested resource has been permanently moved to a new location: " + newLocation};

            else return {statusCode, "Error 302: Found - The requested resource has been temporarily moved to a new location: " + newLocation};
        }

        case 400:
            cout << "400 Bad Request" << endl;
            return {statusCode, "Error 400: Bad Request - The server could not understand the request."};

        case 404:
            cout << "404 Not Found" << endl;
            return {statusCode, "Error 404: Not Found - The requested resource could not be found on the server."};

        case 500:
            cout << "500 Internal Server Error" << endl;
            return {statusCode, "Error 500: Internal Server Error - The server encountered an unexpected issue while processing the request."};

        default:
            cout << statusCode << " Error" << endl;
            return {statusCode, "Error: Received HTTP status code " + statusCode + " from the server."};
    }
}


/*
    [ Function: downloadResponseToFile ]

    This function takes an HTTP response and saves it to a local file with the specified path and content type.
    It returns a string indicating the result of the download operation, including the file size and timestamp of the download completion.
*/
string downloadResponseToFile(const string& response, const string& path, const string& contentType)
{
    // First prune the file path to extract the filename to save the response data to a local file
    size_t lastSlashPos = path.find_last_of('/');                                             // Find the last '/' in the path to identify the filename
    string filename = (lastSlashPos != string::npos) ? path.substr(lastSlashPos + 1) : path;  // If no slash is found, use the entire path as the filename

    // Add an appropriate file extension based on the content type, unless the filename already has an extension (i.e., contains a dot)
    // (Mainly for image files since text files can be saved without an extension, but it's good practice to add one for clarity)
    // [RFC 9110 Section 8.3]
    if (filename.find('.') == string::npos)
    {
        // I've only added the most common content types for images and text files, but more can be added if needed
        if (contentType.find("image/png") != string::npos) filename += ".png";

        else if (contentType.find("image/jpeg") != string::npos) filename += ".jpg";

        else if (contentType.find("image/gif") != string::npos) filename += ".gif";

        else if (contentType.find("image/svg+xml") != string::npos) filename += ".svg";

        else if (contentType.find("image/webp") != string::npos) filename += ".webp";

        else if (contentType.find("text/html") != string::npos) filename += ".html";

        else if (contentType.find("text/plain") != string::npos) filename += ".txt";

        else if (contentType.find("application/json") != string::npos) filename += ".json";
    }

    // Open the output file to write the response data
    // Create a binary output file stream to write the respective response (text or image)
    ofstream outputFile(filename, ios::binary);
    if (outputFile.is_open())
    {
        // Write to the output file the response data (HTML elements or image data) from the HTTP response
        // Use response.data() instead of response.c_str() to avoid null-termination issues with binary data
        outputFile.write(response.data(), response.size());
        outputFile.close();
    }

    else return "Error: Unable to open file for writing response data.";

    // Note the total size of the downloaded file
    int fileSize = response.size();
    string bytesSuffix;

    if (fileSize < 1024) bytesSuffix = to_string(fileSize) + " bytes";  

    else if (fileSize < 1024 * 1024) bytesSuffix = to_string(fileSize / 1024) + " KB";

    else bytesSuffix = to_string(fileSize / (1024 * 1024)) + " MB";

    // Create a timestamp string to indicate when the download was completed
    // (aka trying to achieve the same output format as `wget` for consistency)
    time_t now = time(nullptr);
    char timestamp[20];

    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", localtime(&now));

    return "--" + string(timestamp) + "-- > '" + filename + "' saved [" + bytesSuffix + "]";
}
