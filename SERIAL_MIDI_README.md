# Serial MIDI Dispatcher

This module adds USB/Serial MIDI output capability to the CYD MIDI Controller, allowing the device to send MIDI signals through the serial port in addition to BLE MIDI.

## Features

- **Dual Output**: Sends MIDI simultaneously via BLE and Serial (when enabled)
- **Standard MIDI Protocol**: Uses standard 3-byte MIDI format (status, data1, data2)
- **Configurable Channel**: Supports MIDI channels 1-16
- **Full MIDI Support**: 
  - Note On/Off
  - Control Change (CC)
  - Program Change
  - Pitch Bend (14-bit)
  - Aftertouch (Channel & Polyphonic)
  - All Notes Off / All Sound Off

## Usage

### Basic Setup

The Serial MIDI dispatcher is automatically initialized in `setup()`:

```cpp
#include "serial_midi_dispatcher.h"

void setup() {
  Serial.begin(115200);
  initSerialMidi();  // Initialize serial MIDI
  // ... rest of setup
}
```

### Sending MIDI Messages

The dispatcher integrates with the existing `sendMIDI()` function in `midi_utils.h`. When `ENABLE_SERIAL_MIDI` is defined, all MIDI messages are sent via both BLE and Serial:

```cpp
// This will send via both BLE and Serial
sendMIDI(0x90, 60, 127);  // Note On, Middle C, Max Velocity
sendMIDI(0x80, 60, 0);    // Note Off
```

### Direct Serial MIDI Functions

You can also use the direct serial functions:

```cpp
// Note On/Off
sendSerialNoteOn(60, 127);
sendSerialNoteOff(60);

// Control Change
sendSerialCC(1, 64);  // Modulation wheel

// Program Change
sendSerialProgramChange(1);  // Piano

// Pitch Bend (0-16383, 8192 = center)
sendSerialPitchBend(8192);

// Aftertouch
sendSerialAftertouch(100);
```

### Configuration

```cpp
// Set MIDI channel (1-16)
setSerialMidiChannel(2);

// Enable/disable serial MIDI
setSerialMidiEnabled(true);
toggleSerialMidi();

// Print status to Serial
printSerialMidiStatus();
```

## Connection Methods

### USB-CDC (Recommended for ESP32)

The ESP32's built-in USB-CDC allows the Serial port to act as a virtual COM port. When connected to a computer:

1. Connect the CYD via USB-C
2. The device appears as a serial port
3. Use a DAW or MIDI software that supports serial MIDI
4. On Windows/Mac/Linux, use a MIDI bridge software to route serial MIDI to virtual MIDI ports

### Hardware UART (Optional)

For true 5-pin DIN MIDI output, you can use the hardware UART:

```cpp
// In serial_midi_dispatcher.h, modify initSerialMidi():
void initSerialMidi() {
  Serial2.begin(31250, SERIAL_8N1, RX_PIN, TX_PIN);
  // Use Serial2 instead of Serial for MIDI output
}
```

Then connect a MIDI shield or opto-isolator circuit to the specified pins.

## Integration with Existing Code

The Serial MIDI dispatcher is fully integrated with the existing MIDI system:

1. All mode files use `sendMIDI()` which now routes to both BLE and Serial
2. The `stopAllModes()` function sends all-notes-off via both channels
3. No changes required to existing mode code

## Troubleshooting

### No MIDI Output on Serial

1. Check that `ENABLE_SERIAL_MIDI` is defined in `midi_utils.h`
2. Verify `serialMidiEnabled` is true (use `printSerialMidiStatus()`)
3. Ensure correct baud rate (default 115200 for USB-CDC, 31250 for hardware UART)

### MIDI Messages Not Recognized

1. Verify the receiving software expects standard MIDI format
2. Check MIDI channel settings match
3. Use `printSerialMidiStatus()` to verify configuration

## API Reference

### Initialization
- `void initSerialMidi()` - Initialize the serial MIDI system

### Note Messages
- `void sendSerialNoteOn(byte note, byte velocity)`
- `void sendSerialNoteOff(byte note, byte velocity)`

### Control Messages
- `void sendSerialCC(byte cc, byte value)`
- `void sendSerialProgramChange(byte program)`
- `void sendSerialPitchBend(int value)`
- `void sendSerialAftertouch(byte pressure)`
- `void sendSerialPolyAftertouch(byte note, byte pressure)`

### System Messages
- `void sendSerialAllNotesOff()`
- `void sendSerialAllSoundOff()`
- `void sendSerialResetControllers()`

### Configuration
- `void setSerialMidiChannel(int channel)`
- `void setSerialMidiEnabled(bool enabled)`
- `void toggleSerialMidi()`
- `void printSerialMidiStatus()`
