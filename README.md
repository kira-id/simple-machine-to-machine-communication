# Embedded XMPP Framework for Motion-Triggered Data Collection

Si Bawel is a C++ framework designed for embedded devices that enables machine-to-machine communication using the XMPP protocol. It implements motion-triggered data collection with local SQLite storage and XMPP-based distribution, optimized for resource-constrained environments.

## Why This Repository

This repository provides a complete solution for machine-to-machine communication on embedded devices with these key features:

- **XMPP-based communication**: Standardized protocol for reliable machine-to-machine messaging
- **Motion-triggered data collection**: Efficient processing of only relevant motion events from video streams
- **Local SQLite storage**: On-premise data handling with two dedicated tables (metadata and properties)
- **Embedded-friendly**: Optimized for low-power devices with minimal resource usage
- **Concurrent processing**: Runs XMPP communication and motion detection in separate threads

## Background

Si Bawel addresses scenarios where continuous data transmission is impractical due to bandwidth or power constraints. By focusing on motion-triggered events and using XMPP for communication, it provides an efficient solution for distributed device networks. The system combines SQLite for local storage with XMPP for machine-to-machine communication, creating a complete on-premise solution that avoids cloud dependencies.

## Use Cases

- **Remote monitoring systems**: Distribute motion-triggered alerts across device networks
- **Industrial IoT**: Coordinate machinery status updates between embedded devices
- **Security systems**: Transmit motion detection events to monitoring stations
- **Research applications**: Collect and distribute sensor data in remote locations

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

## Development Progress

- **XMPP client**: Full implementation for machine-to-machine communication
- **Motion detection**: Basic image-based motion detection algorithm using OpenCV
- **Data storage**: SQLite database integration for metadata and properties
- **Testing**: Unit tests for core functionality using Catch2 framework
- **HTTP server**: Basic implementation (currently commented out in main code)

## What This Repository Not Yet Solved

- **Multi-device coordination**: Currently focused on single-device operation
- **Advanced motion detection**: Uses basic algorithms without computer vision techniques
- **Cloud integration**: Designed exclusively for on-premise use
- **HTTP server functionality**: Web server features are minimal and not fully integrated

## Contributing

Contributions are welcome through the standard GitHub workflow:
1. Fork the repository
2. Create a feature branch
3. Submit a pull request with clear documentation

## License

Apache License 2.0 - see [LICENSE](LICENSE) for details.
