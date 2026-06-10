#include <arpa/inet.h>
#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <sstream>
#include <string>
#include <sys/socket.h>
#include <unistd.h>

constexpr int PORT = 8080;
constexpr int BACKLOG = 10;
constexpr int BUFFER_SIZE = 8192;

struct HttpRequest {
    std::string method;
    std::string path;
    std::string version;
};

HttpRequest parseRequest(const std::string& rawRequest) {
    std::istringstream requestStream(rawRequest);
    HttpRequest request;

    requestStream >> request.method >> request.path >> request.version;

    return request;
}

std::string buildResponse(
    int statusCode,
    const std::string& statusText,
    const std::string& contentType,
    const std::string& body
) {
    std::ostringstream response;

    response << "HTTP/1.1 " << statusCode << " " << statusText << "\r\n";
    response << "Content-Type: " << contentType << "\r\n";
    response << "Content-Length: " << body.size() << "\r\n";
    response << "Connection: close\r\n";
    response << "\r\n";
    response << body;

    return response.str();
}

std::string handleRoute(const HttpRequest& request) {
    if (request.method != "GET") {
        return buildResponse(
            405,
            "Method Not Allowed",
            "application/json; charset=UTF-8",
            R"({"error":"Only GET method is supported"})"
        );
    }

    if (request.path == "/") {
        std::string body =
            "<!DOCTYPE html>"
            "<html lang=\"pl\">"
            "<head>"
            "<meta charset=\"UTF-8\">"
            "<title>C++ HTTP Server</title>"
            "</head>"
            "<body>"
            "<h1>Witaj z serwera HTTP w C++!</h1>"
            "<p>Serwer dziala poprawnie.</p>"
            "<ul>"
            "<li><a href=\"/status\">/status</a></li>"
            "<li><a href=\"/api/message\">/api/message</a></li>"
            "</ul>"
            "</body>"
            "</html>";

        return buildResponse(200, "OK", "text/html; charset=UTF-8", body);
    }

    if (request.path == "/status") {
        return buildResponse(
            200,
            "OK",
            "application/json; charset=UTF-8",
            R"({"status":"ok","server":"cpp-http-server"})"
        );
    }

    if (request.path == "/api/message") {
        return buildResponse(
            200,
            "OK",
            "application/json; charset=UTF-8",
            R"({"message":"Hello from C++ HTTP server"})"
        );
    }

    return buildResponse(
        404,
        "Not Found",
        "application/json; charset=UTF-8",
        R"({"error":"Route not found"})"
    );
}

int createServerSocket() {
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (serverSocket < 0) {
        std::cerr << "Error: cannot create socket\n";
        return -1;
    }

    int opt = 1;
    if (setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        std::cerr << "Error: setsockopt failed\n";
        close(serverSocket);
        return -1;
    }

    sockaddr_in serverAddress{};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_addr.s_addr = INADDR_ANY;
    serverAddress.sin_port = htons(PORT);

    if (bind(serverSocket, reinterpret_cast<sockaddr*>(&serverAddress), sizeof(serverAddress)) < 0) {
        std::cerr << "Error: bind failed. Port may already be in use.\n";
        close(serverSocket);
        return -1;
    }

    if (listen(serverSocket, BACKLOG) < 0) {
        std::cerr << "Error: listen failed\n";
        close(serverSocket);
        return -1;
    }

    return serverSocket;
}

void handleClient(int clientSocket) {
    char buffer[BUFFER_SIZE] = {0};

    ssize_t bytesRead = read(clientSocket, buffer, BUFFER_SIZE - 1);

    if (bytesRead <= 0) {
        close(clientSocket);
        return;
    }

    std::string rawRequest(buffer, bytesRead);
    HttpRequest request = parseRequest(rawRequest);

    std::cout << request.method << " " << request.path << " " << request.version << "\n";

    std::string response = handleRoute(request);

    send(clientSocket, response.c_str(), response.size(), 0);
    close(clientSocket);
}

int main() {
    int serverSocket = createServerSocket();

    if (serverSocket < 0) {
        return 1;
    }

    std::cout << "Server running at http://localhost:" << PORT << "\n";
    std::cout << "Press CTRL+C to stop.\n";

    while (true) {
        sockaddr_in clientAddress{};
        socklen_t clientAddressLength = sizeof(clientAddress);

        int clientSocket = accept(
            serverSocket,
            reinterpret_cast<sockaddr*>(&clientAddress),
            &clientAddressLength
        );

        if (clientSocket < 0) {
            std::cerr << "Warning: accept failed\n";
            continue;
        }

        handleClient(clientSocket);
    }

    close(serverSocket);
    return 0;
}
