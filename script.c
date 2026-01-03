/**
 * Solar Powered Voice Controlled Autonomous Assistive Robot
 * 
 * This Arduino-based robot is designed to assist in college environments by:
 * - Responding to voice commands for different class schedules
 * - Autonomous navigation with obstacle detection
 * - IoT connectivity for remote control
 * - LCD display for status information
 * 
 * Hardware Components:
 * - ESP32/Arduino microcontroller
 * - DFRobot DF2301Q voice recognition module
 * - 2x HC-SR04 ultrasonic sensors for obstacle detection
 * - 16x2 LCD display
 * - 4x relay modules for motor control
 * - WiFi module for IoT connectivity
 * 
 * Author: [Your Name]
 * Date: December 2024
 * Version: 1.0
 */

#include <HTTPClient.h>
#include <WiFi.h>
#include <ArduinoJson.h>
#include <LiquidCrystal.h>
#include <SoftwareSerial.h>
#include "DFRobot_DF2301Q.h"

// Pin Definitions
#define ECHO_PIN_FRONT 26     // Front ultrasonic sensor echo pin
#define TRIG_PIN_FRONT 25     // Front ultrasonic sensor trigger pin
#define ECHO_PIN_REAR 33      // Rear ultrasonic sensor echo pin
#define TRIG_PIN_REAR 32      // Rear ultrasonic sensor trigger pin
#define BUZZER_PIN 4          // Buzzer pin
#define RELAY1_PIN 2          // Motor relay 1
#define RELAY2_PIN 15         // Motor relay 2
#define RELAY3_PIN 13         // Motor relay 3
#define RELAY4_PIN 12         // Motor relay 4

// Constants
#define OBSTACLE_THRESHOLD 10  // Distance threshold for obstacle detection (cm)
#define WIFI_SSID "iotbegin465"
#define WIFI_PASSWORD "iotbegin465"
#define IOT_SERVER_URL "http://iotbegineer.com/api/devices"
#define IOT_USERNAME "iotbegin465"

// Movement delays (milliseconds)
#define MOVE_DELAY_SHORT 1000
#define MOVE_DELAY_MEDIUM 2000
#define MOVE_DELAY_LONG 4000
#define TURN_DELAY 10000
#define BUZZER_DELAY 2000

// Global Variables
long duration_front, duration_rear;
int distance_front, distance_rear;

#include <HTTPClient.h>
// Initialize I2C sensor
DFRobot_DF2301Q_I2C asr;

// Initialize LCD display (rs, en, d4, d5, d6, d7)
const int rs = 5, en = 18, d4 = 19, d5 = 14, d6 = 27, d7 = 23;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

// Sensor status strings for IoT communication
String sensor1_status, sensor2_status, sensor3_status, sensor4_status;
String sensor5_status, sensor6_status, sensor7_status, sensor8_status;
String sms_status;

/**
 * Setup function - initializes all hardware components and connections
 */
void setup() {
  // Initialize LCD display
  lcd.begin(16, 2);
  lcd.clear();

  // Initialize buzzer and relay pins
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  
  pinMode(RELAY1_PIN, OUTPUT);
  pinMode(RELAY2_PIN, OUTPUT);
  pinMode(RELAY3_PIN, OUTPUT);
  pinMode(RELAY4_PIN, OUTPUT);
  
  // Set all relays to OFF initially
  digitalWrite(RELAY1_PIN, LOW);
  digitalWrite(RELAY2_PIN, LOW);
  digitalWrite(RELAY3_PIN, LOW);
  digitalWrite(RELAY4_PIN, LOW);
  
  // Initialize serial communication
  Serial.begin(9600);
  Serial.println("Starting College Assistant Robot...");
  
  // Initialize ultrasonic sensor pins
  pinMode(TRIG_PIN_FRONT, OUTPUT);
  pinMode(ECHO_PIN_FRONT, INPUT);
  pinMode(TRIG_PIN_REAR, OUTPUT);
  pinMode(ECHO_PIN_REAR, INPUT);
  
  // Initialize WiFi connection
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    lcd.setCursor(0, 0);
    lcd.print("Connecting to   ");
    lcd.setCursor(0, 1);
    lcd.print("  WiFi...       ");
    Serial.println("Connecting to WiFi...");
    delay(1000);
  }
  
  Serial.println("WiFi connected successfully!");
  
  // Display welcome message
  lcd.setCursor(0, 0);
  lcd.print("COLLEGE ASSISTANT");
  lcd.setCursor(0, 1);
  lcd.print("ROBOT READY     ");
  delay(3000);
  
  // Initialize voice recognition module
  while (!asr.begin()) {
    Serial.println("Voice recognition module failed, checking connection...");
    lcd.setCursor(0, 0);
    lcd.print("Voice Module    ");
    lcd.setCursor(0, 1);
    lcd.print("Error...        ");
    delay(3000);
  }
  
  Serial.println("Voice recognition initialized successfully!");
  
  // Configure voice recognition settings
  asr.setVolume(4);
  asr.setMuteMode(0);
  asr.setWakeTime(20);
  
  uint8_t wakeTime = asr.getWakeTime();
  Serial.print("Wake time set to: ");
  Serial.println(wakeTime);
  
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("System Ready    ");
  lcd.setCursor(0, 1);
  lcd.print("Listening...    ");
}

/**
 * Main loop function - handles voice commands and continuous operations
 */
void loop() {
  // Get voice command ID
  uint8_t CMDID = asr.getCMDID();
  
  if (CMDID != 0) {
    Serial.print("Voice Command ID: ");
    Serial.println(CMDID);
  }
  
  // Process voice commands
  switch (CMDID) {
    case 5:
      executeClassSchedule1();
      break;
    case 6:
      executeClassSchedule2();
      break;
    case 7:
      executeClassSchedule3();
      break;
    default:
      // Handle unknown commands
      if (CMDID != 0) {
        Serial.print("Unknown command ID: ");
        Serial.println(CMDID);
      }
  }
  
  // Continuous operations
  checkFrontObstacle();
  checkRearObstacle();
  handleIoTCommands();
  
  delay(1000);  // Main loop delay
}
/**
 * Motor control functions
 */

// Move forward
void moveForward() {
  digitalWrite(RELAY1_PIN, HIGH);
  digitalWrite(RELAY2_PIN, LOW);
  digitalWrite(RELAY3_PIN, HIGH);
  digitalWrite(RELAY4_PIN, LOW);
}

// Move backward
void moveBackward() {
  digitalWrite(RELAY1_PIN, LOW);
  digitalWrite(RELAY2_PIN, HIGH);
  digitalWrite(RELAY3_PIN, LOW);
  digitalWrite(RELAY4_PIN, HIGH);
}

// Turn left
void turnLeft() {
  digitalWrite(RELAY1_PIN, LOW);
  digitalWrite(RELAY2_PIN, HIGH);
  digitalWrite(RELAY3_PIN, HIGH);
  digitalWrite(RELAY4_PIN, LOW);
}

// Turn right
void turnRight() {
  digitalWrite(RELAY1_PIN, HIGH);
  digitalWrite(RELAY2_PIN, LOW);
  digitalWrite(RELAY3_PIN, LOW);
  digitalWrite(RELAY4_PIN, HIGH);
}

// Stop all motors
void stopMotors() {
  digitalWrite(RELAY1_PIN, LOW);
  digitalWrite(RELAY2_PIN, LOW);
  digitalWrite(RELAY3_PIN, LOW);
  digitalWrite(RELAY4_PIN, LOW);
}

// Sound buzzer
void soundBuzzer() {
  digitalWrite(BUZZER_PIN, HIGH);
  delay(BUZZER_DELAY);
  digitalWrite(BUZZER_PIN, LOW);
  delay(BUZZER_DELAY);
}

/**
 * Class schedule execution functions
 */
void executeClassSchedule1() {
  Serial.println("Executing Class Schedule 1");
  lcd.setCursor(0, 0);
  lcd.print("CLASS 1 ROUTE   ");
  
  // Phase 1: Move forward with obstacle checking
  moveForward();
  delay(MOVE_DELAY_SHORT);
  checkFrontObstacle();
  
  moveForward();
  delay(MOVE_DELAY_MEDIUM);
  checkFrontObstacle();
  
  moveForward();
  delay(MOVE_DELAY_MEDIUM);
  checkFrontObstacle();
  
  moveForward();
  delay(MOVE_DELAY_SHORT);
  checkFrontObstacle();
  
  // Turn right
  turnRight();
  delay(TURN_DELAY);
  
  // Continue forward
  moveForward();
  delay(MOVE_DELAY_LONG);
  
  stopMotors();
  delay(MOVE_DELAY_SHORT);
  
  // Sound arrival buzzer
  soundBuzzer();
  
  // Phase 2: Return journey
  moveBackward();
  delay(3000);
  checkRearObstacle();
  
  moveBackward();
  delay(MOVE_DELAY_SHORT);
  checkRearObstacle();
  
  // Turn left for return
  turnLeft();
  delay(TURN_DELAY);
  
  moveBackward();
  delay(MOVE_DELAY_MEDIUM);
  checkRearObstacle();
  
  moveBackward();
  delay(MOVE_DELAY_MEDIUM);
  checkRearObstacle();
  
  moveBackward();
  delay(MOVE_DELAY_SHORT);
  checkRearObstacle();
  
  moveBackward();
  delay(MOVE_DELAY_SHORT);
  checkRearObstacle();
  
  stopMotors();
  delay(MOVE_DELAY_SHORT);
  
  Serial.println("Class Schedule 1 completed");
}
void executeClassSchedule2() {
  Serial.println("Executing Class Schedule 2");
  lcd.setCursor(0, 0);
  lcd.print("CLASS 2 ROUTE   ");
  
  // Phase 1: Navigate to Class 2
  moveForward();
  delay(MOVE_DELAY_MEDIUM);
  checkFrontObstacle();
  
  moveForward();
  delay(MOVE_DELAY_MEDIUM);
  checkFrontObstacle();
  
  moveForward();
  delay(MOVE_DELAY_SHORT);
  checkFrontObstacle();
  
  // Turn left for Class 2
  turnLeft();
  delay(TURN_DELAY);
  
  moveForward();
  delay(MOVE_DELAY_LONG);
  
  stopMotors();
  delay(MOVE_DELAY_SHORT);
  
  // Sound arrival buzzer
  soundBuzzer();
  
  // Phase 2: Return journey
  moveBackward();
  delay(MOVE_DELAY_MEDIUM);
  checkRearObstacle();
  
  moveBackward();
  delay(MOVE_DELAY_MEDIUM);
  checkRearObstacle();
  
  // Turn right for return
  turnRight();
  delay(8000);  // Longer turn for Class 2 route
  
  moveBackward();
  delay(MOVE_DELAY_MEDIUM);
  checkRearObstacle();
  
  moveBackward();
  delay(MOVE_DELAY_MEDIUM);
  checkRearObstacle();
  
  moveBackward();
  delay(MOVE_DELAY_SHORT);
  checkRearObstacle();
  
  stopMotors();
  delay(MOVE_DELAY_SHORT);
  
  Serial.println("Class Schedule 2 completed");
}
void executeClassSchedule3() {
  Serial.println("Executing Class Schedule 3");
  lcd.setCursor(0, 0);
  lcd.print("CLASS 3 ROUTE   ");
  
  // Phase 1: Extended navigation to Class 3
  for (int i = 0; i < 7; i++) {
    moveForward();
    delay(MOVE_DELAY_SHORT);
    checkFrontObstacle();
  }
  
  stopMotors();
  delay(MOVE_DELAY_SHORT);
  
  // Sound arrival buzzer
  soundBuzzer();
  
  // Phase 2: Extended return journey
  for (int i = 0; i < 7; i++) {
    moveBackward();
    delay(MOVE_DELAY_SHORT);
    checkRearObstacle();
  }
  
  stopMotors();
  delay(MOVE_DELAY_SHORT);
  
  Serial.println("Class Schedule 3 completed");
}

/**
 * Obstacle detection functions
 */

// Check front obstacle using front ultrasonic sensor
void checkFrontObstacle() {
  digitalWrite(TRIG_PIN_FRONT, LOW);
  delayMicroseconds(4);
  digitalWrite(TRIG_PIN_FRONT, HIGH);
  delayMicroseconds(15);
  digitalWrite(TRIG_PIN_FRONT, LOW);
  
  duration_front = pulseIn(ECHO_PIN_FRONT, HIGH);
  distance_front = duration_front * (0.034 / 2);
  
  // Display distance on LCD
  lcd.setCursor(0, 1);
  lcd.print("F:");
  lcd.print(distance_front);
  lcd.print("cm  ");
  
  Serial.print("Front distance: ");
  Serial.println(distance_front);
  
  // Stop if obstacle detected
  while (distance_front < OBSTACLE_THRESHOLD && distance_front > 0) {
    stopMotors();
    
    lcd.setCursor(0, 0);
    lcd.print("OBSTACLE FRONT! ");
    lcd.setCursor(0, 1);
    lcd.print("F:");
    lcd.print(distance_front);
    lcd.print("cm STOP");
    
    Serial.println("Front obstacle detected - stopping");
    
    // Re-check distance
    digitalWrite(TRIG_PIN_FRONT, LOW);
    delayMicroseconds(4);
    digitalWrite(TRIG_PIN_FRONT, HIGH);
    delayMicroseconds(15);
    digitalWrite(TRIG_PIN_FRONT, LOW);
    
    duration_front = pulseIn(ECHO_PIN_FRONT, HIGH);
    distance_front = duration_front * (0.034 / 2);
    
    delay(500);  // Wait before re-checking
  }
  
  // Clear obstacle message
  lcd.setCursor(0, 0);
  lcd.print("                ");
}

// Check rear obstacle using rear ultrasonic sensor  
void checkRearObstacle() {
  digitalWrite(TRIG_PIN_REAR, LOW);
  delayMicroseconds(4);
  digitalWrite(TRIG_PIN_REAR, HIGH);
  delayMicroseconds(15);
  digitalWrite(TRIG_PIN_REAR, LOW);
  
  duration_rear = pulseIn(ECHO_PIN_REAR, HIGH);
  distance_rear = duration_rear * (0.034 / 2);
  
  // Display distance on LCD
  lcd.setCursor(8, 1);
  lcd.print("R:");
  lcd.print(distance_rear);
  lcd.print("cm  ");
  
  Serial.print("Rear distance: ");
  Serial.println(distance_rear);
  
  // Stop if obstacle detected
  while (distance_rear < OBSTACLE_THRESHOLD && distance_rear > 0) {
    stopMotors();
    
    lcd.setCursor(0, 0);
    lcd.print("OBSTACLE REAR!  ");
    lcd.setCursor(8, 1);
    lcd.print("R:");
    lcd.print(distance_rear);
    lcd.print("cm STOP");
    
    Serial.println("Rear obstacle detected - stopping");
    
    // Re-check distance
    digitalWrite(TRIG_PIN_REAR, LOW);
    delayMicroseconds(4);
    digitalWrite(TRIG_PIN_REAR, HIGH);
    delayMicroseconds(15);
    digitalWrite(TRIG_PIN_REAR, LOW);
    
    duration_rear = pulseIn(ECHO_PIN_REAR, HIGH);
    distance_rear = duration_rear * (0.034 / 2);
    
    delay(500);  // Wait before re-checking
  }
  
  // Clear obstacle message
  lcd.setCursor(0, 0);
  lcd.print("                ");
}
/**
 * IoT communication function
 * Handles remote control commands from web server
 */
void handleIoTCommands() {
  HTTPClient http;
  http.begin(IOT_SERVER_URL);
  http.addHeader("username", IOT_USERNAME);
  
  int httpCode = http.GET();
  
  if (httpCode > 0) {
    String payload = http.getString();
    
    // Parse JSON response
    StaticJsonDocument<300> parseload;
    DeserializationError error = deserializeJson(parseload, payload);
    
    if (!error) {
      JsonObject load_data = parseload["data"];
      String device1_status = load_data["device1"];
      String device2_status = load_data["device2"];
      String device3_status = load_data["device3"];
      String device4_status = load_data["device4"];
      String device5_status = load_data["device5"];
      
      // Process remote commands
      if (device1_status == "1" && device2_status == "0" && device3_status == "0" && 
          device4_status == "0" && device5_status == "0") {
        // Remote forward command
        moveForward();
        checkFrontObstacle();
        
      } else if (device1_status == "0" && device2_status == "1" && device3_status == "0" && 
                 device4_status == "0" && device5_status == "0") {
        // Remote backward command
        moveBackward();
        checkRearObstacle();
        
      } else if (device1_status == "0" && device2_status == "0" && device3_status == "1" && 
                 device4_status == "0" && device5_status == "0") {
        // Remote left turn command
        turnLeft();
        
      } else if (device1_status == "0" && device2_status == "0" && device3_status == "0" && 
                 device4_status == "1" && device5_status == "0") {
        // Remote right turn command
        turnRight();
        
      } else if (device1_status == "0" && device2_status == "0" && device3_status == "0" && 
                 device4_status == "0" && device5_status == "1") {
        // Remote stop command
        stopMotors();
      }
    } else {
      Serial.println("JSON parsing failed");
    }
  } else {
    Serial.print("HTTP request failed, error: ");
    Serial.println(httpCode);
  }
  
  http.end();
}

