# Tuya Daemon

## Purpose

The Tuya Daemon is a C application for a Linux device. It collects system and network information and reports it to Tuya Cloud using the Tuya IoT SDK over MQTT.

The application collects the following information:

- **CPU usage** from `/proc/stat`.
- **Total RAM, free RAM, and system uptime** using `sysinfo()`.
- **IPv4 interface names, addresses, and netmasks** using `getifaddrs()`.
- **Received and transmitted byte counters** from `/sys/class/net/`.

The collected information is converted into JSON and sent to Tuya Cloud. The application can also receive a Tuya action. The implemented `write_to_log` action writes a supplied message to `/tmp/tuya_action.log`.

## Project Structure

```text
src/                 Application C source files
include/             Application header files
certs/               Tuya CA certificate
tuya-sdk/            Tuya SDK and its dependencies
Makefile             Builds the SDK and the application
README.md            Basic build and run instructions
```

### Main Source Files

| File | Purpose |
|---|---|
| `main.c` | Initializes the application and runs the main loop. |
| `opt_conf.c` | Parses device credentials and command-line options. |
| `daemon.c` | Detaches the application from the terminal so it can run in the background. |
| `cpu_info.c` | Calculates CPU utilization using `/proc/stat`. |
| `ram_info.c` | Reads RAM information and system uptime using `sysinfo()`. |
| `network_info.c` | Collects IPv4 interface details and RX/TX byte counters. |
| `system_info.c` | Builds the JSON telemetry payload using cJSON. |
| `tuya_client.c` | Initializes the Tuya MQTT client, sends reports, and handles incoming messages. |

## How It Works

The application follows this execution flow:

1. `main.c` parses the device ID, device secret, and product ID from the command line.
2. If `--daemon` is specified, `daemon.c` detaches the process from the terminal and runs it in the background.
3. `tuya_client.c` initializes the Tuya SDK and connects to the MQTT server using TLS.
4. The main loop collects CPU, memory, uptime, and network information.
5. `system_info.c` converts the collected values into a JSON payload.
6. `tuya_client.c` sends the payload to Tuya Cloud using `tuyalink_thing_property_report()`.
7. The application frees allocated memory, waits for 10 seconds, and repeats the collection and reporting cycle.

The application handles `SIGINT` and `SIGTERM` so it can exit the main loop and disconnect the Tuya client cleanly.

## Build and Run

Build the Tuya SDK and application from the project directory:

```bash
make
```

Run the application using the short options:

```bash
./tuya-daemon -i <DEVICE_ID> -s <DEVICE_SECRET> -p <PRODUCT_ID>
```

Or use the long options:

```bash
./tuya-daemon --device-id <DEVICE_ID> \
              --device-secret <DEVICE_SECRET> \
              --product-id <PRODUCT_ID>
```

Add `--daemon` to run the application in the background:

```bash
./tuya-daemon --device-id <DEVICE_ID> \
              --device-secret <DEVICE_SECRET> \
              --product-id <PRODUCT_ID> \
              --daemon
```
