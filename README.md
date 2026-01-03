# Solar Powered Voice Controlled Autonomous Assistive Robot

A college assistant robot designed to help students navigate between classrooms using voice commands, autonomous navigation, and IoT connectivity.

## Features

- **Voice Control**: Responds to voice commands for different class schedules
- **Autonomous Navigation**: Uses ultrasonic sensors for obstacle detection and avoidance
- **IoT Connectivity**: Remote control via web interface
- **LCD Display**: Real-time status and distance information
- **Solar Powered**: Environmentally friendly power source
- **Multi-Route Navigation**: Pre-programmed routes for different classrooms

## Hardware Components

### Core Components
- **ESP32/Arduino Microcontroller**: Main processing unit
- **DFRobot DF2301Q Voice Recognition Module**: Voice command processing
- **16x2 LCD Display**: Status and information display
- **2x HC-SR04 Ultrasonic Sensors**: Front and rear obstacle detection
- **4x Relay Modules**: Motor control for movement
- **Buzzer**: Audio feedback for arrival notifications
- **WiFi Module**: IoT connectivity

### Power System
- **Solar Panel**: Primary power source
- **Battery Pack**: Energy storage for continuous operation
- **Charge Controller**: Battery management

### Mechanical Components
- **Chassis**: Robot frame and wheel assembly
- **Motors**: Drive system for movement
- **Mounting Hardware**: Component securing

## Pin Configuration

| Component | Pin | Description |
|-----------|-----|-------------|
| Front Ultrasonic Trigger | 25 | Front sensor trigger |
| Front Ultrasonic Echo | 26 | Front sensor echo |
| Rear Ultrasonic Trigger | 32 | Rear sensor trigger |
| Rear Ultrasonic Echo | 33 | Rear sensor echo |
| Buzzer | 4 | Audio notification |
| Motor Relay 1 | 2 | Left motor forward |
| Motor Relay 2 | 15 | Left motor backward |
| Motor Relay 3 | 13 | Right motor forward |
| Motor Relay 4 | 12 | Right motor backward |
| LCD RS | 5 | LCD register select |
| LCD Enable | 18 | LCD enable |
| LCD D4-D7 | 19,14,27,23 | LCD data pins |

## Software Features

### Voice Commands
- **Command ID 5**: Execute Class Schedule 1 route
- **Command ID 6**: Execute Class Schedule 2 route  
- **Command ID 7**: Execute Class Schedule 3 route

### Movement Functions
- `moveForward()`: Move robot forward
- `moveBackward()`: Move robot backward
- `turnLeft()`: Turn robot left
- `turnRight()`: Turn robot right
- `stopMotors()`: Stop all movement

### Safety Features
- **Obstacle Detection**: Automatic stopping when obstacles detected within 10cm
- **Continuous Monitoring**: Real-time distance measurement
- **Emergency Stop**: IoT remote stop capability

### IoT Control
Remote control via web interface with commands:
- Device 1: Move Forward
- Device 2: Move Backward
- Device 3: Turn Left
- Device 4: Turn Right
- Device 5: Stop

## Installation

### Hardware Setup
1. Connect all components according to the pin configuration
2. Install solar panel and battery system
3. Mount ultrasonic sensors (front and rear)
4. Connect LCD display and voice recognition module
5. Wire relay modules to motor drivers

### Software Setup
1. Install Arduino IDE
2. Install required libraries:
   ```
   - WiFi
   - HTTPClient
   - ArduinoJson
   - LiquidCrystal
   - DFRobot_DF2301Q
   ```
3. Configure WiFi credentials in the code
4. Upload the script to your microcontroller

### Configuration
1. Update WiFi credentials:
   ```c
   #define WIFI_SSID "your_wifi_name"
   #define WIFI_PASSWORD "your_wifi_password"
   ```
2. Configure IoT server URL and username
3. Calibrate ultrasonic sensor positions
4. Test voice recognition commands

## Usage

### Basic Operation
1. Power on the robot
2. Wait for WiFi connection (displayed on LCD)
3. System will show "Listening..." when ready
4. Speak voice commands for navigation

### Voice Commands
- Say the wake word followed by class number
- Robot will execute the corresponding route
- Automatic return journey after reaching destination

### Remote Control
- Access the web interface
- Use directional controls for manual navigation
- Emergency stop available at any time

### Monitoring
- LCD displays current status and distances
- Serial monitor shows detailed operation logs
- Real-time obstacle detection feedback

## Class Routes

### Class Schedule 1
- Forward navigation with obstacle checking
- Right turn to classroom
- Buzzer notification on arrival
- Automatic return via reverse route

### Class Schedule 2  
- Forward navigation to intersection
- Left turn to classroom
- Extended route with multiple checkpoints
- Return with right turn correction

### Class Schedule 3
- Extended forward navigation
- Multiple movement segments
- Longest route with comprehensive return journey

## Troubleshooting

### Common Issues

**WiFi Connection Failed**
- Check credentials in code
- Verify network availability
- Reset and retry connection

**Voice Recognition Not Working**
- Check microphone connections
- Verify DFRobot module wiring
- Test with known working commands

**Obstacle Detection Issues**
- Clean ultrasonic sensor surfaces
- Check sensor wiring and power
- Verify trigger/echo pin connections

**Motor Control Problems**
- Test relay module functionality
- Check motor driver connections
- Verify power supply to motors

**LCD Display Issues**
- Check all LCD pin connections
- Verify power supply (5V)
- Test with simple display code

### Maintenance

**Regular Checks**
- Clean solar panels for optimal charging
- Check battery voltage and connections
- Inspect ultrasonic sensors for debris
- Verify all mechanical connections

**Software Updates**
- Monitor for library updates
- Test new voice recognition patterns
- Optimize route timing based on usage

## Technical Specifications

- **Operating Voltage**: 5V-12V DC
- **Power Consumption**: ~2-5W during operation
- **Detection Range**: 2cm - 400cm (ultrasonic)
- **WiFi**: 802.11 b/g/n
- **Operating Temperature**: -10°C to +50°C
- **Dimensions**: [Specify based on your chassis]
- **Weight**: [Specify based on your build]

## Safety Considerations

- Always test in controlled environment first
- Ensure emergency stop is accessible
- Monitor battery levels regularly
- Keep software updated for security
- Follow local regulations for autonomous vehicles

## Contributing

1. Fork the repository
2. Create a feature branch
3. Make your changes with proper documentation
4. Test thoroughly in safe environment
5. Submit a pull request

## License

This project is licensed under the MIT License - see the LICENSE file for details.

## Support

For technical support or questions:
- Check the troubleshooting section
- Review hardware connections
- Test individual components
- Contact the development team

## Acknowledgments

- DFRobot for voice recognition module
- Arduino community for libraries and support
- Open source contributors for IoT frameworks

---

**Note**: This robot is designed for educational and assistive purposes. Always operate in safe environments and follow local regulations for autonomous vehicles.