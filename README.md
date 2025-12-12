# Embedded Motion-Triggered Data Collection and Distribution

Si Bawel is a lightweight C++ framework for embedded devices that captures, stores, and distributes motion-triggered images with minimal resource usage. It runs on-premise and uses XMPP for machine-to-machine communication, making it ideal for bandwidth-constrained environments.

## Why This Repository

This repository provides a practical solution for motion-triggered data collection on resource-limited devices:
- **Bandwidth efficiency**: Only motion-detected images are processed and transmitted
- **On-premise processing**: All data handling occurs locally, eliminating cloud dependencies
- **Embedded-friendly**: Optimized for low-power devices like Raspberry Pi Zero W
- **XMPP communication**: Standardized protocol for machine-to-machine messaging

## Background

Si Bawel addresses scenarios where continuous video recording is impractical due to storage, bandwidth, or power constraints. By focusing exclusively on motion-triggered events, it reduces resource usage while capturing relevant data. The system uses SQLite for local storage and XMPP for communication, providing a complete on-premise solution.

## Use Cases

- **Remote security monitoring**: Capture and transmit images only when motion is detected
- **Wildlife research**: Monitor remote locations with minimal power consumption
- **Industrial equipment monitoring**: Track machinery where motion indicates operational status
- **IoT sensor networks**: Distribute motion-triggered data across device networks

## Quick Start

```bash
sudo apt-get install libboost-all-dev sqlite3 libsqlite3-dev
mkdir build && cd build
cmake ..
make
./sibawel
```

## Detailed Installation and Usage

### Dependencies

The project requires:
- **Boost libraries** (for networking and utilities):
  ```bash
  sudo apt-get install libboost-all-dev
  ```
- **SQLite3** (for local data storage):
  ```bash
  sudo apt-get install sqlite3 libsqlite3-dev
  ```

### Building

1. Create and enter build directory:
   ```bash
   mkdir build && cd build
   ```
2. Configure with CMake:
   ```bash
   cmake ..
   ```
3. Compile:
   ```bash
   make
   ```

### Running

Execute the compiled binary:
```bash
./sibawel
```

### Configuration

Si Bawel uses an SQLite database (`sibawel_db`) with two main tables:

**Metadata table** (stores motion detection data):
- `id`: Record identifier
- `avg_motion_level`: Average motion level
- `var_motion_level`: Motion level variance
- `first_data_datetime`: First detection timestamp
- `last_data_datetime`: Last detection timestamp
- `insert_on`: Record creation timestamp

**Properties table** (stores configuration):
- `id`: Property identifier
- `property`: Property name (e.g., `xmpp_jid`, `xmpp_pass`)
- `value`: Property value

### Communication Protocol

The system uses XMPP for machine-to-machine communication with this message structure:
- `id`: Transaction identifier
- `method`: REST API method (for requests)
- `status`: Response status
- `version`: Protocol version
- `path`: API endpoint
- `data`: Payload containing:
  - `start_date`: Data retrieval start time
  - `end_date`: Data retrieval end time

## Current Implementation

- **Motion detection**: Basic image-based motion detection
- **Data storage**: SQLite database for metadata and properties
- **XMPP client**: Full implementation for machine-to-machine communication
- **HTTP server**: Basic implementation (currently commented out in main code)
- **Testing**: Unit tests for core functionality

## Limitations

- **Single-device focus**: Not designed for multi-device coordination
- **Basic motion detection**: Uses simple algorithms without advanced computer vision
- **No cloud integration**: Designed for on-premise use only
- **Limited HTTP features**: Web server functionality is minimal

## Contributing

Contributions are welcome through the standard GitHub workflow:
1. Fork the repository
2. Create a feature branch
3. Submit a pull request with clear documentation

## License

Apache License 2.0 - see [LICENSE](LICENSE) for details.
