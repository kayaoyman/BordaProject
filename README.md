# Borda Technologies Project: Multi-Sensor Integration & Data Processing

This project implements a sensor data collection and processing system using an **STM32 NUCLEO-401RE** development board. It features real-time temperature monitoring, data filtering (Standard Deviation, Median), and simulated BLE transmission.

## Supported Sensors & Hardware

| Component | Model | I2C Address | Connection Notes |
| :--- | :--- | :--- | :--- |
| **Temperature Sensor** | TMP102 | `0x48` | AD0 pin connected to GND. |
| **Pressure Sensor** | BME280 | `0x76` | SDO connected to GND. | 
| **CO2 Sensor** | SGP30 | `0x58` | Standard I2C configuration. |
| **BLE Module** | HM-10 | UART | Mimicked via terminal emulator (PuTTY). |

#### It is important to note that the SGP30 and BME280 generate randomized signals as a way to fabricate data. Do revise code if sensors are present

### Hardware Configuration
The connection between the STM NUCLEO-401RE and the sensors follows standard I2C procedures, utilizing:
* Pull-up resistors on SDA/SCL lines.
* 3.3V power supply.

## Implementation Details

### Data Stream & Filtering
The system samples temperature data and calculates statistical metrics in real-time. The output stream includes:
* **Current Temperature** (Celsius)
* **Standard Deviation (stddev)**
* **Maximum & Minimum** values recorded
* **Median** value

### BLE Communication Strategy
Due to module-specific limitations regarding advertisement intervals, a custom timing logic is implemented:
* **Active Window:** Advertises for 7 seconds (maximum supported).
* **Pause Window:** Pauses for 23 seconds.
* **Total Interval:** Results in a consistent 30-second cycle.

## Concurrency & Data Integrity

The project utilizes multi-threaded logic to handle producer (sensor reading) and consumer (data processing/output) tasks.

### Race Condition Management
To prevent data corruption when both threads access the shared buffer simultaneously, a **Mutex** is implemented. 
* The producer thread locks the buffer during write operations.
* The consumer thread is blocked until the buffer is released, ensuring reliable data reads.

### Producer-Consumer Synchronization
In scenarios where the consumer thread is slower than the producer (e.g., due to BLE delays or complex filtering), the system prevents data loss by:
* Implementing a controlled delay in the producer thread.
* This ensures the circular buffer is not overwritten before the consumer processes the existing data, maintaining system stability.

## Getting Started
The codebase contains both the primary sensor tasks and additional concurrency logic. By default, specific bonus tasks in `main.c` are commented out to prevent execution confusion while the primary system runs.
