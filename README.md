# Mbed OS Embedded Projects (STM32 DISCO-L475VG-IOT01A)

Embedded-systems coursework for **IKT104 — Embedded and IoT Programming** at the University of Agder, targeting the **STM32 DISCO-L475VG-IOT01A** IoT Discovery board on **Arm Mbed OS 6**.

Five C/C++ projects exercising GPIO, serial I/O, I²C sensors, an RGB LCD, interrupt handling, WiFi sockets, and the Mbed RTOS scheduler.

## The board

[**STM32 DISCO-L475VG-IOT01A**](https://www.st.com/en/evaluation-tools/b-l475e-iot01a.html) — a Cortex-M4 development board built for IoT prototyping. On-board peripherals used across these projects:

- **MEMS sensors**: HTS221 (temperature + humidity)
- **WiFi**: Inventek **ISM43362** module
- External: DFRobot RGB LCD over I²C, push button, LEDs

## Projects

| Folder | Topic | Peripherals / Mbed APIs |
|--------|-------|-------------------------|
| [`assignment_1/`](assignment_1/) | **Serial-controlled LED** — read a byte from UART (`'0'` / `'1'`) and toggle a digital output. | `DigitalOut`, `Serial`, polling I/O |
| [`assignment_3/`](assignment_3/) | **HTS221 sensor + RGB LCD display** with **button-driven mode switch** between temperature and humidity views. | `DevI2C`, `HTS221Sensor`, `DFRobot_RGBLCD1602`, `InterruptIn` |
| [`assignment_6/`](assignment_6/) | **WiFi networking** — connect via ISM43362, get a DHCP IP, open a TCP socket. | `NetworkInterface`, `SocketAddress`, TCP sockets, Mbed's `nsapi` |
| [`assignment_7/`](assignment_7/) | **IoT telemetry** — read HTS221 temperature + humidity every 5 s, format as JSON, and `POST /api/v1/<token>/telemetry` to a [Thingsboard](https://thingsboard.io/) server over TCP. | `HTS221Sensor`, `DevI2C`, `TCPSocket`, `gethostbyname`, JSON over HTTP |
| [`assignment_8n/`](assignment_8n/) | **RTOS thread scheduling** — two threads toggling separate LEDs, demonstrating round-robin vs priority scheduling. Two compile-time switches (`DEMAND_CPU_100_PERCENT`, `DIFFERENT_THREAD_PRIORITY`) flip the behavior. | `Thread`, `ThisThread`, RTOS priorities |
| [`mbed-os-example-blinky/`](mbed-os-example-blinky/) | Mbed's stock blinky used as the "hello world" sanity check after toolchain setup. | `DigitalOut`, `wait_us` / `ThisThread::sleep_for` |

## Building and flashing

These projects use **Mbed CLI 2** (`mbed-tools`) and require the Mbed OS source tree, which is **not** committed here — Mbed manages it via the `mbed-os.lib` reference file.

### One-time setup

```bash
pip install mbed-tools
```

### Per project

```bash
cd assignment_3
mbed-tools deploy            # Fetches mbed-os and any other .lib dependencies
mbed-tools compile -m DISCO_L475VG_IOT01A -t GCC_ARM
```

The resulting `.bin` in `BUILD/` can be flashed to the board by drag-and-dropping onto the `DIS_L4IOT` USB drive, or by passing `--flash` to the compile command.

### Serial console

All projects use **115200 baud** over USB. Open a terminal with PuTTY / `screen` / VS Code Serial Monitor on the ST-Link virtual COM port.

## Configuration before flashing

### WiFi credentials (assignments 6 and 7)

Both networked projects have placeholder credentials in `mbed_app.json`:

```json
"nsapi.default-wifi-ssid": "\"YOUR_WIFI_SSID\"",
"nsapi.default-wifi-password": "\"YOUR_WIFI_PASSWORD\""
```

Replace with your own SSID/password before flashing, or override them in a `mbed_app.local.json` (gitignored).

### Thingsboard token (assignment_7)

`assignment_7/main.cpp` posts telemetry to an IoT server using a device access token. Edit these two constants at the top of `main.cpp`:

```cpp
const char *TOKEN = "YOUR_DEVICE_ACCESS_TOKEN";
const char *SERVER_IP = "YOUR_SERVER_IP";
```

The token is the per-device access token from your Thingsboard installation (Device → Manage Credentials). The default port is `9090`.

## Tech stack

- **Arm Mbed OS 6** (C++17)
- **GCC ARM** toolchain
- Target: **DISCO-L475VG-IOT01A** (STM32L4 Cortex-M4 @ 80 MHz)

## Notes

- The actual Mbed OS source (~hundreds of MB) is fetched on demand via the `.lib` references and excluded from this repo via `.gitignore`.
- `BUILD/` outputs are also excluded.
- Variable names and a few comments are in English, Norwegian (Bokmål), and occasionally Arabic — the course was taught in Norwegian.
