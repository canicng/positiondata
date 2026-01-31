/*
 * Orientation Data Logger
 * 
 * This example demonstrates how to collect and store orientation data 
 * (roll, pitch, heading) from an orientation sensor using the Adafruit 
 * Unified Sensor abstraction layer.
 * 
 * The data is logged to:
 * 1. SD card (if available) - stored as CSV file
 * 2. Serial output (always) - for monitoring
 * 
 * Hardware Requirements:
 * - Arduino board (Uno, Mega, etc.)
 * - Orientation sensor (e.g., Adafruit BNO055)
 * - SD card module (optional, for persistent storage)
 * 
 * Connections:
 * - Orientation sensor: I2C (SDA, SCL)
 * - SD card module: SPI (MISO, MOSI, SCK, CS on pin 10)
 * 
 * Author: Adafruit Industries
 * License: Apache 2.0
 */

#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <SD.h>

// Configuration
#define SD_CS_PIN 10              // SD card chip select pin
#define LOG_INTERVAL_MS 100       // Log data every 100ms (10Hz)
#define SERIAL_BAUD 115200        // Serial communication speed

// Global variables
File dataFile;
bool sdAvailable = false;
unsigned long lastLogTime = 0;
unsigned long recordCount = 0;

// Forward declarations
void initializeSensors();
void initializeSD();
void logOrientationData(sensors_event_t &event);
void printOrientationData(sensors_event_t &event);

/*
 * Setup function - runs once at startup
 */
void setup() {
  // Initialize serial communication
  Serial.begin(SERIAL_BAUD);
  while (!Serial) {
    ; // Wait for serial port to connect (needed for native USB)
  }
  
  Serial.println("Orientation Data Logger");
  Serial.println("=====================");
  Serial.println();
  
  // Initialize SD card
  initializeSD();
  
  // Initialize orientation sensor
  initializeSensors();
  
  // Print CSV header to serial
  Serial.println("Timestamp(ms),Roll(deg),Pitch(deg),Heading(deg)");
  
  Serial.println();
  Serial.println("Starting data collection...");
  Serial.println();
}

/*
 * Main loop - runs continuously
 */
void loop() {
  // Check if it's time to log data
  unsigned long currentTime = millis();
  
  if (currentTime - lastLogTime >= LOG_INTERVAL_MS) {
    lastLogTime = currentTime;
    
    // Get sensor event
    sensors_event_t event;
    
    // Note: This is a template. In actual use, you would call
    // your specific sensor's getEvent() method here.
    // Example: orientationSensor.getEvent(&event);
    
    // For demonstration, we'll create sample data
    // In real use, remove this and use actual sensor data
    event.type = SENSOR_TYPE_ORIENTATION;
    event.timestamp = currentTime;
    event.orientation.roll = 0.0;    // Replace with sensor.getEvent()
    event.orientation.pitch = 0.0;   // Replace with sensor.getEvent()
    event.orientation.heading = 0.0; // Replace with sensor.getEvent()
    
    // Log the data
    logOrientationData(event);
    
    // Print to serial
    printOrientationData(event);
    
    recordCount++;
  }
}

/*
 * Initialize orientation sensor
 * NOTE: Modify this function to initialize your specific orientation sensor
 */
void initializeSensors() {
  Serial.println("Initializing orientation sensor...");
  
  // TODO: Add your sensor initialization code here
  // Example for BNO055:
  // if (!bno.begin()) {
  //   Serial.println("ERROR: No orientation sensor detected!");
  //   Serial.println("Check your wiring and I2C address.");
  //   while (1);
  // }
  
  Serial.println("NOTE: This is a template. Please configure your specific sensor.");
  Serial.println("Example sensors: BNO055, LSM9DS1, etc.");
  Serial.println();
  
  // For template purposes, we'll continue without actual sensor
  Serial.println("Sensor initialization complete (template mode)");
  Serial.println();
}

/*
 * Initialize SD card for data logging
 */
void initializeSD() {
  Serial.print("Initializing SD card...");
  
  if (!SD.begin(SD_CS_PIN)) {
    Serial.println(" FAILED");
    Serial.println("SD card not available. Data will only be logged to Serial.");
    sdAvailable = false;
    return;
  }
  
  Serial.println(" SUCCESS");
  sdAvailable = true;
  
  // Create or open the log file
  char filename[] = "ORIENT00.CSV";
  
  // Find an available filename
  for (uint8_t i = 0; i < 100; i++) {
    filename[6] = i / 10 + '0';
    filename[7] = i % 10 + '0';
    
    if (!SD.exists(filename)) {
      break;
    }
  }
  
  dataFile = SD.open(filename, FILE_WRITE);
  
  if (dataFile) {
    Serial.print("Logging to: ");
    Serial.println(filename);
    
    // Write CSV header
    dataFile.println("Timestamp(ms),Roll(deg),Pitch(deg),Heading(deg)");
    dataFile.flush();
  } else {
    Serial.println("ERROR: Could not create log file");
    sdAvailable = false;
  }
  
  Serial.println();
}

/*
 * Log orientation data to SD card
 */
void logOrientationData(sensors_event_t &event) {
  if (!sdAvailable || !dataFile) {
    return;
  }
  
  // Write data in CSV format
  dataFile.print(event.timestamp);
  dataFile.print(",");
  dataFile.print(event.orientation.roll, 2);
  dataFile.print(",");
  dataFile.print(event.orientation.pitch, 2);
  dataFile.print(",");
  dataFile.println(event.orientation.heading, 2);
  
  // Flush every 10 records to ensure data is written
  if (recordCount % 10 == 0) {
    dataFile.flush();
  }
}

/*
 * Print orientation data to Serial monitor
 */
void printOrientationData(sensors_event_t &event) {
  // CSV format for easy data collection
  Serial.print(event.timestamp);
  Serial.print(",");
  Serial.print(event.orientation.roll, 2);
  Serial.print(",");
  Serial.print(event.orientation.pitch, 2);
  Serial.print(",");
  Serial.println(event.orientation.heading, 2);
}
