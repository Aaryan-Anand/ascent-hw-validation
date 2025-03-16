# Ascent R2 Hardware Validation Suite

This repository contains the hardware validation and calibration suite for the Ascent R2 flight computer. The suite is designed to perform comprehensive testing of newly assembled Ascent R2 PCBs to ensure proper hardware functionality and sensor calibration.

<div align="center" style="display: flex; justify-content: space-between; gap: 20px; margin: 20px;">
  <div style="flex: 1; text-align: center;">
    <img src="docs/images/Ascent_R2_Top.jpg" alt="Ascent R2 PCB Top View" style="width: 100%; max-width: 400px;"/>
    <p><em>Ascent R2 Flight Computer - Top View</em></p>
  </div>
  <div style="flex: 1; text-align: center;">
    <img src="docs/images/Ascent_R2_Bottom.jpg" alt="Ascent R2 PCB Bottom View" style="width: 100%; max-width: 400px;"/>
    <p><em>Ascent R2 Flight Computer - Bottom View</em></p>
  </div>
</div>

## Purpose

The validation suite serves four primary purposes:

1. **Hardware Verification**
   - Validates all components on a freshly soldered Ascent R2 PCB
   - Tests communication interfaces (I2C, SPI)
   - Verifies sensor initialization and basic functionality
   - Checks pyrotechnic channels and safety systems
   - Tests power management and voltage regulation

2. **Software Library Validation**
   - Verifies the functionality of all custom driver libraries
   - Tests sensor data acquisition and processing
   - Validates communication protocols and data handling
   - Ensures proper integration between different components

3. **Sensor Calibration**
   - Performs comprehensive sensor calibration procedures
   - Corrects for:
     * Bias offsets
     * Scale factor errors
     * Non-orthogonality in multi-axis sensors
   - Generates calibration parameters for flight software

4. **Hardware Serialization**
   - Generates unique UUID for each Ascent R2 PCB
   - Records detailed hardware manifest including:
     * Individual sensor serial numbers and characteristics
     * Radio transmitter identifiers
     * Active IC specifications and versions
   - Stores serialization data in write-protected flash memory block
   - Provides permanent hardware reference for flight/ground station firmware
   - Enables hardware-specific configuration and calibration loading

## Components Validated

- **Sensors**
  * BNO055 9-DOF IMU
  * BMP390L Barometric Pressure Sensor
  * H3LIS331DL High-G Accelerometer
  * SAM-M10Q GNSS Module

- **Storage**
  * W25Q512JV Flash Memory

- **Communication**
  * RFM95W LoRa Radio Module

- **Safety Systems**
  * Pyrotechnic channels
  * Continuity verification
  * Safety interlocks

<div align="center">
  <img src="docs/images/Ascent R2 Render.PNG" alt="Ascent R2 PCB 3D Render" width="800"/>
  <p><em>Ascent R2 Flight Computer - 3D Render</em></p>
</div>

<div align="center">
  <img src="docs/images/Ascent R2 Labeled.png" alt="Ascent R2 PCB Labeled Components" width="800"/>
  <p><em>Ascent R2 Flight Computer - Component Layout</em></p>
</div>

## Directory Structure

- `/lib` - Driver libraries for all hardware components
- `/src` - Main validation and test procedures
- `/datasheets` - Component documentation and specifications
- `/include` - Header files and hardware definitions

## Usage

1. Connect the Ascent R2 flight computer to your development system
2. Build and flash the validation suite
3. Follow the on-screen prompts to perform validation tests
4. Review test results and calibration data
5. Save calibration parameters for use in flight software
6. Record generated UUID and hardware serialization data

## Development

This project is built using:
- ESP-IDF framework
- PlatformIO development environment
- Custom sensor drivers and calibration routines

For detailed information about the components and their documentation, see the README files in the respective directories.
