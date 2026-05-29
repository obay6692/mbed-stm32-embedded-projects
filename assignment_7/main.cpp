#include "mbed.h"
#include "HTS221Sensor.h"

// Configuration constants
// Replace TOKEN and SERVER_IP with your own values before flashing.
// TOKEN is the device access token from your Thingsboard / IoT server.
constexpr auto WAIT_DURATION = 5000ms;
const char *TOKEN = "YOUR_DEVICE_ACCESS_TOKEN";
const char *SERVER_IP = "YOUR_SERVER_IP";
constexpr uint16_t SERVER_PORT = 9090;

//Sizes
constexpr size_t REQ_BUF_SIZE = 512;
constexpr size_t RESP_BUF_SIZE = 512;
constexpr size_t JSON_SIZE = 256;

// Initialize sensor interface
DevI2C i2c_bus(PB_11, PB_10);

int main() {
    DigitalOut led(LED1);

    // Initialize HTS221 sensor
    HTS221Sensor sensor(&i2c_bus);
    if (sensor.init(nullptr) != 0) {
        printf("Error initializing HTS221 sensor\n");
        return -1;
    }
    sensor.enable();

    // Setup network interface
    NetworkInterface *net = NetworkInterface::get_default_instance();
    if (!net) {
        printf("No interface found\n");
        return -1;
    }

    // Connect to network
    printf("Attempting to connect to network...\n");
    auto connect_result = net->connect();
    if (connect_result != 0) {
        printf("Network connection failed: %d\n", connect_result);
        return -2;
    }
    printf("Network connected successfully\n");

    while (true) {
        led = !led; // Toggle LED

        // TCP socket
        TCPSocket tcp_socket;
        tcp_socket.open(net);
        SocketAddress srv_addr;
        net->gethostbyname(SERVER_IP, &srv_addr);
        srv_addr.set_port(SERVER_PORT);

        if (tcp_socket.connect(srv_addr) != 0) {
            printf("Reconnection to server failed\n");
            tcp_socket.close();
            continue;
        }

        // Read sensor data
        float temperature = 0.0f, humidity = 0.0f;
        sensor.get_temperature(&temperature);
        sensor.get_humidity(&humidity);

        // Prepare JSON payload
        char json_payload[JSON_SIZE];
        snprintf(json_payload, JSON_SIZE, "{\"temp\": %.2f, \"hei\": %.2f}", temperature, humidity);

        // Prepare HTTP request
        char http_request[REQ_BUF_SIZE];
        snprintf(http_request, REQ_BUF_SIZE,
                 "POST /api/v1/%s/telemetry HTTP/1.1\r\n"
                 "Host: %s\r\n"
                 "Connection: close\r\n"
                 "Content-Type: application/json\r\n"
                 "Content-Length: %d\r\n\r\n%s",
                 TOKEN, SERVER_IP, strlen(json_payload), json_payload);

        // Send data over TCP
        auto send_count = tcp_socket.send(http_request, strlen(http_request));
        if (send_count < 0) {
            printf("Data send failed: %d\n", send_count);
        } else {
            printf("Sent %d bytes\n", send_count);
        }

        tcp_socket.close();
        ThisThread::sleep_for(WAIT_DURATION);
    }
}