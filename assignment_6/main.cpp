#include "ISM43362Interface.h"
#include <cstdio>

int main() {
    // Initialize the network interface
    NetworkInterface *netInterface = NetworkInterface::get_default_instance();
    if (netInterface == nullptr) {
        printf("No network interface detected.\n");
        return -1;
    }

    // Connect to the network
    nsapi_error_t connectionStatus = netInterface->connect();
    if (connectionStatus != NSAPI_ERROR_OK) {
        printf("Failed to connect to the network, error: %d\n", connectionStatus);
        return -1;
    }
    printf("Network connection established successfully!\n");

    // Get and display the IP address assigned by the network
    SocketAddress ip;
    if (netInterface->get_ip_address(&ip) == NSAPI_ERROR_OK) {
        printf("Device IP address: %s\n", ip.get_ip_address());
    } else {
        printf("No IP address assigned.\n");
        netInterface->disconnect();
        return -1;
    }

    // Create a TCP socket
    TCPSocket socket;
    socket.open(netInterface);

    // Resolve the hostname to an IP address
    SocketAddress serverAddr;
    nsapi_error_t dnsStatus = netInterface->gethostbyname("www.mocky.io", &serverAddr);
    if (dnsStatus != NSAPI_ERROR_OK) {
        printf("DNS resolution failed, error: %d\n", dnsStatus);
        socket.close();
        netInterface->disconnect();
        return -1;
    }
    serverAddr.set_port(80);
    printf("Resolved server IP: %s\n", serverAddr.get_ip_address());

    // Connect to the server
    nsapi_error_t connectStatus = socket.connect(serverAddr);
    if (connectStatus != NSAPI_ERROR_OK) {
        printf("Failed to connect to server, error: %d\n", connectStatus);
        socket.close();
        netInterface->disconnect();
        return -1;
    }
    printf("Connected to server at www.mocky.io\n");

    // Send an HTTP GET request to the server
    const char *httpRequest = "GET /v3/8dc9d952-8937-4eec-978b-40bc0a5daba1 HTTP/1.1\r\nHost: www.mocky.io\r\nConnection: close\r\n\r\n";
    int bytesSent = socket.send(httpRequest, strlen(httpRequest));
    printf("Sent %d bytes to the server.\n", bytesSent);

    // Receive and print the server's response
    char serverResponse[1024] = {0};
    int bytesRead;
    while ((bytesRead = socket.recv(serverResponse, sizeof(serverResponse) - 1)) > 0) {
        printf("%.*s", bytesRead, serverResponse);
    }
    printf("\nComplete response received.\n");

    // Close the socket and disconnect from the network
    socket.close();
    netInterface->disconnect();
    printf("Disconnected from the network.\n");

    return 0;
}
