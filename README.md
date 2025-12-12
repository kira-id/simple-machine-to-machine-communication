# Simple Machine-to-Machine Communication for Embedded Devices

Si Bawel is a lightweight, on-premise solution for collecting, processing, and distributing motion-triggered data over local WiFi or the internet. Designed for resource-constrained devices like the Raspberry Pi Zero W, it captures and stores only motion-detected images, minimizing storage and bandwidth usage.

## Why This Repository

This repository provides a practical, embedded-friendly framework for motion-triggered data collection and distribution. It is ideal for scenarios where:
- **Bandwidth is limited**: Only motion-triggered images are stored and transmitted.
- **Privacy is a concern**: Data processing happens on-premise, reducing reliance on cloud services.
- **Resource efficiency is critical**: Optimized for low-power devices like the Raspberry Pi Zero W.

## Background

Si Bawel addresses the need for efficient, on-premise data collection and distribution in environments where continuous recording is impractical. By focusing on motion-triggered events, it reduces storage and processing overhead while ensuring relevant data is captured and distributed.

## Use Cases

- **Security Monitoring**: Capture and distribute images only when motion is detected.
- **Wildlife Observation**: Monitor remote locations with minimal power and bandwidth usage.
- **Industrial Monitoring**: Track equipment or processes where motion indicates significant events.

## Quick Start

1. **Install Dependencies**:
   ```bash
   sudo apt-get install libboost-all-dev
   sudo apt-get install sqlite3 libsqlite3-dev
   ```

2. **Build and Run**:
   ```bash
   mkdir build && cd build
   cmake ..
   make
   ./sibawel
   ```

## Detailed Installation and Usage

### Installation

1. **Dependencies**:
   - **Boost**: Required for various utilities and networking.
     ```bash
     sudo apt-get install libboost-all-dev
     ```
   - **SQLite3**: Used for local data storage.
     ```bash
     sudo apt-get install sqlite3 libsqlite3-dev
     ```

2. **Building**:
   - Navigate to the repository root.
   - Create a build directory and navigate into it:
     ```bash
     mkdir build && cd build
     ```
   - Run CMake to configure the build:
     ```bash
     cmake ..
     ```
   - Compile the project:
     ```bash
     make
     ```

3. **Running**:
   - Execute the compiled binary:
     ```bash
     ./sibawel
     ```

### Configuration

Si Bawel uses an SQLite database (`sibawel_db`) to store metadata and properties. The database structure includes:

#### Database Structure

- **Table `metadata`**:
  - `id INTEGER`
  - `avg_motion_level MEDIUMINT`
  - `var_motion_level MEDIUMINT`
  - `first_data_datetime DATETIME`
  - `last_data_datetime DATETIME`
  - `insert_on DATETIME DEFAULT`

- **Table `properties`**:
  - `id INTEGER`
  - `property VARCHAR(255)`
  - `value VARCHAR(255)`

#### Properties

- `xmpp_jid`: XMPP Jabber ID for communication.
- `xmpp_pass`: XMPP password for authentication.
- Additional properties for camera settings and other configurations.

### Communication

Si Bawel uses XMPP for machine-to-machine communication. The message structure includes:

- `id`: Unique identifier for the message transaction.
- `method` (optional): REST API method (for requests).
- `status` (optional): Status (for responses).
- `version`: Version of the message standard.
- `path` (optional): Path (for requests).
- `data`: Additional data fields.

#### Example Request for POST `get_main_data`

- `start_date`: Start date for data retrieval.
- `end_date`: End date for data retrieval.

## Development Progress

- **Core Functionality**: Motion detection, data storage, and XMPP communication are implemented.
- **HTTP Server**: Basic HTTP server support is included but commented out in the main code.
- **Testing**: Unit tests are available for core functionalities.

## What This Repository Does Not Yet Solve

- **Advanced Motion Detection**: Currently, basic motion detection is implemented. Advanced algorithms for better accuracy are not included.
- **Scalability**: The solution is optimized for single-device use. Multi-device coordination and load balancing are not addressed.
- **Cloud Integration**: While data can be distributed over the internet, direct cloud storage integration is not provided.

## Contributing

Contributions are welcome! Please follow these steps:

1. **Fork the Repository**: Create your own fork of the repository.
2. **Create a Branch**: Make your changes in a new branch.
3. **Submit a Pull Request**: Open a pull request with a clear description of your changes.

## License

This project is licensed under the Apache License 2.0. See the [LICENSE](LICENSE) file for details.
