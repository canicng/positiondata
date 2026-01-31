# Orientation Data Logger

This example demonstrates how to collect and store orientation data (roll, pitch, heading) from an orientation sensor using the Adafruit Unified Sensor abstraction layer.

## Features

- **Real-time data collection**: Collects orientation data at configurable intervals (default: 10Hz)
- **Dual logging**:
  - SD card storage (CSV format) for persistent data logging
  - Serial output for real-time monitoring
- **CSV format**: Easy to import into spreadsheet applications or data analysis tools
- **Automatic file naming**: Creates sequentially numbered log files (ORIENT00.CSV, ORIENT01.CSV, etc.)

## Hardware Requirements

- Arduino board (Uno, Mega, ESP32, etc.)
- Orientation sensor compatible with Adafruit Unified Sensor library:
  - **BNO055** - 9-DOF absolute orientation sensor (recommended)
  - **LSM9DS1** - 9-DOF IMU with orientation calculation
  - Any other sensor that provides `SENSOR_TYPE_ORIENTATION` data
- SD card module (optional, but recommended for data logging)
  - Standard SPI SD card module
  - MicroSD or full-size SD card

## Wiring

### Orientation Sensor (I2C)
- **VIN** → Arduino 5V (or 3.3V depending on sensor)
- **GND** → Arduino GND
- **SCL** → Arduino SCL (A5 on Uno)
- **SDA** → Arduino SDA (A4 on Uno)

### SD Card Module (SPI)
- **VCC** → Arduino 5V
- **GND** → Arduino GND
- **CS** → Arduino Digital Pin 10 (configurable)
- **MOSI** → Arduino Digital Pin 11
- **MISO** → Arduino Digital Pin 12
- **SCK** → Arduino Digital Pin 13

## Configuration

Edit the following defines in the sketch to customize behavior:

```cpp
#define SD_CS_PIN 10              // SD card chip select pin
#define LOG_INTERVAL_MS 100       // Log data every 100ms (10Hz)
#define SERIAL_BAUD 115200        // Serial communication speed
```

## Installation

1. Install the required libraries via Arduino Library Manager:
   - Adafruit Unified Sensor
   - Your specific sensor library (e.g., Adafruit BNO055)
   - SD library (included with Arduino IDE)

2. Modify the `initializeSensors()` function to initialize your specific sensor:

```cpp
void initializeSensors() {
  Serial.println("Initializing orientation sensor...");
  
  // Example for BNO055:
  if (!bno.begin()) {
    Serial.println("ERROR: No orientation sensor detected!");
    Serial.println("Check your wiring and I2C address.");
    while (1);
  }
  
  Serial.println("Sensor initialized successfully");
}
```

3. Update the `loop()` function to get actual sensor data:

```cpp
void loop() {
  unsigned long currentTime = millis();
  
  if (currentTime - lastLogTime >= LOG_INTERVAL_MS) {
    lastLogTime = currentTime;
    
    sensors_event_t event;
    orientationSensor.getEvent(&event);  // Get real sensor data
    
    logOrientationData(event);
    printOrientationData(event);
    
    recordCount++;
  }
}
```

## Usage

1. Upload the sketch to your Arduino
2. Open Serial Monitor (115200 baud)
3. Insert SD card (if using)
4. Reset the Arduino
5. Watch the data stream in Serial Monitor
6. Data is automatically saved to SD card in CSV format

## Data Format

The logged data is in CSV format with the following columns:

```
Timestamp(ms),Roll(deg),Pitch(deg),Heading(deg)
```

Example data:
```
1000,5.23,12.45,270.18
1100,5.31,12.52,270.25
1200,5.28,12.48,270.21
```

### Orientation Values

- **Roll**: Rotation around the longitudinal axis (X-axis)
  - Range: -90° to +90°
  - Positive values indicate rolling right
  
- **Pitch**: Rotation around the lateral axis (Y-axis)
  - Range: -180° to +180°
  - Positive values indicate pitching up
  
- **Heading**: Angle from magnetic north (Z-axis)
  - Range: 0° to 359°
  - 0° = North, 90° = East, 180° = South, 270° = West

## Troubleshooting

### "No orientation sensor detected"
- Check I2C connections (SDA, SCL)
- Verify sensor power (VIN, GND)
- Check I2C address (use I2C scanner sketch)
- Ensure sensor library is installed

### "SD card initialization FAILED"
- Check SD card is properly inserted
- Verify SD card module connections
- Try a different SD card (FAT16 or FAT32 formatted)
- Check CS pin matches `SD_CS_PIN` define

### No data in Serial Monitor
- Check Serial Monitor baud rate (115200)
- Verify USB cable is data-capable
- Try pressing reset button on Arduino

## License

Apache License 2.0
