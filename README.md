# sensors

Multithreaded sensor data pipeline in C++17. Producer threads generate random sensor readings, serialize them over UDP, a consumer deserializes into a ring buffer, and a display thread prints live readings. Threshold breaches are logged to file.

## Architecture

```
[Producer threads] --UDP--> [Consumer thread] --> [Ring Buffer] --> [Display thread]
                                                                         |
                                                                    [Logger]
```

## Sensor Types

| Type        | Range        | Unit | Alert         |
|-------------|-------------|------|---------------|
| TEMPERATURE | -40 to 50   | C    | >45 or <-35   |
| WIND_SPEED  | 0 to 100    | m/s  | >90           |
| PROXIMITY   | 0 to 500    | m    | <15           |
| HUMIDITY    | 0 to 100    | %    | >95           |

## Build

Requires `g++` with C++17 support and POSIX sockets (Linux/WSL) or Winsock2 (Windows/MinGW).

```bash
make
```

## Run

```bash
./bin/sensors
```

Ctrl+C to stop. Threshold alerts are appended to `sensors.log`.

## Clean

```bash
make clean
```
