# CYD-MIDI-Controller GitHub Actions CI/CD Setup

## Overview
This project now includes automated CI/CD using GitHub Actions to:
1. **Automatically compile** the firmware on every push/PR
2. **Build with both display drivers** (TFT_eSPI and Arduino_GFX)
3. **Generate versioned .bin files** for releases
4. **Publish firmware** automatically when tags are created

## Project Structure
```
CYD-MIDI-Controller/
├── .github/
│   └── workflows/
│       └── ci.yml              # GitHub Actions workflow
├── src/                        # Source files for Arduino CLI
│   ├── *.h                     # All header files
│   └── User_Setup.h            # TFT_eSPI configuration
├── CYD-MIDI-Controller.ino     # Main sketch file
├── platformio.ini              # PlatformIO build configuration
├── README.md                   # Project documentation
└── ...                         # Other documentation files
```

## Features

### Dual Display Driver Support
The CI builds the project with both display drivers:
- **TFT_eSPI** (default): Original high-performance driver
- **Arduino_GFX**: Alternative driver with broader display support

Switch drivers by defining:
- `-D USE_TFT_ESPI` (default)
- `-D USE_ARDUINO_GFX`

### Automatic Compilation
On every push to `main`, `master`, or `develop` branches:
- Installs ESP32 board support
- Installs required libraries
- Compiles with both drivers
- Uploads `.bin` files as artifacts (retained for 30 days)

### Automatic Release Publishing
When you create a tag (e.g., `v1.0.0`):
- Builds complete firmware for both drivers
- Creates a GitHub Release
- Attaches all `.bin` files to the release assets
- Generates release notes from commit history

## Usage

### For Developers

#### Local Development with PlatformIO
```bash
# Install PlatformIO
pip install platformio

# Build with default driver (TFT_eSPI)
pio run -e esp32-tft-espi

# Build with Arduino_GFX
pio run -e esp32-arduino-gfx

# Upload to device
pio run -e esp32-tft-espi --target upload
```

#### Local Development with Arduino CLI
```bash
# Install Arduino CLI
curl -fsSL https://raw.githubusercontent.com/arduino/arduino-cli/master/install.sh | sh

# Install ESP32 core
arduino-cli core update-index
arduino-cli core install esp32:esp32

# Install libraries
arduino-cli lib install "TFT_eSPI"
arduino-cli lib install "XPT2046_Touchscreen"
arduino-cli lib install "BLEDevice"

# Compile
arduino-cli compile --fqbn esp32:esp32:esp32 \
  --build-property "compiler.cpp.extra_defs=-D USE_TFT_ESPI" \
  CYD-MIDI-Controller.ino
```

### For Users

#### Downloading Firmware

**From Releases (Recommended):**
1. Go to the [Releases page](https://github.com/yourusername/CYD-MIDI-Controller/releases)
2. Download the latest version
3. Choose either:
   - `CYD-MIDI-Controller-TFT_eSPI-*.bin` (default, recommended)
   - `CYD-MIDI-Controller-Arduino_GFX-*.bin` (alternative)

**From Workflow Artifacts:**
1. Go to the [Actions tab](https://github.com/yourusername/CYD-MIDI-Controller/actions)
2. Click on the latest successful workflow run
3. Scroll to "Artifacts" section
4. Download the firmware for your preferred driver

#### Flashing Firmware

**Using Web Flasher (Easiest):**
1. Open [ESP32 Web Flasher](https://espressif.github.io/esptool-js/)
2. Connect your CYD via USB
3. Select the downloaded `.bin` file
4. Click "Program"

**Using esptool.py:**
```bash
# Install esptool
pip install esptool

# Flash firmware
esptool.py --port /dev/ttyUSB0 write_flash 0x1000 CYD-MIDI-Controller-TFT_eSPI-v1.0.0.bin
```

**Using PlatformIO:**
```bash
pio run -e esp32-tft-espi --target upload
```

## Configuration

### Changing Display Driver

In `platformio.ini`:
```ini
[platformio]
default_envs = esp32-tft-espi    ; or esp32-arduino-gfx
```

Or add build flags to your IDE:
- Arduino IDE: Add `-D USE_ARDUINO_GFX` to compilation flags
- PlatformIO: Use the appropriate environment

### Customizing TFT_eSPI

Edit `src/User_Setup.h` to configure:
- Display type (ILI9341, ST7789, etc.)
- Pin assignments
- Touch screen settings
- SPI frequency

### Adding New Features

1. Create/modify `.h` files in `src/`
2. Include them in `CYD-MIDI-Controller.ino`
3. Push to GitHub - CI will automatically test compilation

## Versioning

This project follows semantic versioning:
- **Major** (v1.0.0): Breaking changes
- **Minor** (v1.1.0): New features, backward compatible
- **Patch** (v1.1.1): Bug fixes

Create a release tag:
```bash
git tag -a v1.0.0 -m "Initial release"
git push origin v1.0.0
```

The CI will automatically:
1. Build firmware with both drivers
2. Create a GitHub release
3. Attach all `.bin` files

## Troubleshooting

### Build Fails
- Check that all dependencies are installed
- Verify `User_Setup.h` is correctly configured
- Review the Actions log for specific errors

### Display Not Working
- Try the alternative driver (Arduino_GFX vs TFT_eSPI)
- Verify pin configuration in `User_Setup.h`
- Check hardware connections

### Serial MIDI Not Working
- Ensure baud rate matches (31250 for hardware UART)
- Check USB connection for CDC mode
- Verify MIDI channel settings

## Advanced Topics

### Custom Build Configurations

Add new environments to `platformio.ini`:
```ini
[env:esp32-custom]
extends = env:esp32-tft-espi
build_flags = 
    ${env:esp32-tft-espi.build_flags}
    -D CUSTOM_FEATURE=1
```

### Pre-release Builds

Use pre-release tags:
```bash
git tag -a v1.0.0-beta.1 -m "Beta release 1"
git push origin v1.0.0-beta.1
```

### Manual Workflow Trigger

Go to Actions → "Arduino CI/CD" → "Run workflow" to manually trigger a build.

## License

This CI/CD setup is part of the CYD-MIDI-Controller project.
See LICENSE file for details.
