#ifndef SERIAL_MIDI_DISPATCHER_H
#define SERIAL_MIDI_DISPATCHER_H

#include "common_definitions.h"

// =====================================================
// SERIAL MIDI DISPATCHER
// Adds USB/Serial MIDI output capability to the device
// This allows connecting to computers or other MIDI devices
// via USB-CDC or hardware UART
// =====================================================

// Configuration
#define SERIAL_MIDI_BAUDRATE 31250  // Standard MIDI baud rate
#define SERIAL_MIDI_CHANNEL 1       // Default MIDI channel (1-16)

// Serial MIDI state
bool serialMidiEnabled = true;
int serialMidiChannel = SERIAL_MIDI_CHANNEL;

// Initialize Serial MIDI
void initSerialMidi() {
  // Serial is already initialized in setup() at 115200 for debugging
  // For actual MIDI over USB, we use the built-in USB CDC
  // For hardware UART MIDI, you would use Serial2.begin(SERIAL_MIDI_BAUDRATE);
  
  #ifdef ARDUINO_ARCH_ESP32
    // ESP32 has USB CDC built-in when using Serial
    // The Serial port can be used for both debug and MIDI
    Serial.println("[SerialMIDI] Initialized");
  #endif
  
  serialMidiEnabled = true;
}

// Send raw MIDI bytes via Serial
// Format: Standard MIDI (3 bytes: status, data1, data2)
void sendRawSerialMIDI(byte status, byte data1, byte data2) {
  if (!serialMidiEnabled) return;
  
  // Ensure proper channel bits in status byte
  byte channelStatus = (status & 0xF0) | ((serialMidiChannel - 1) & 0x0F);
  
  Serial.write(channelStatus);
  Serial.write(data1);
  Serial.write(data2);
}

// Send Note On via Serial
void sendSerialNoteOn(byte note, byte velocity) {
  sendRawSerialMIDI(0x90, note, velocity);
}

// Send Note Off via Serial
void sendSerialNoteOff(byte note, byte velocity = 0) {
  sendRawSerialMIDI(0x80, note, velocity);
}

// Send Control Change (CC) via Serial
void sendSerialCC(byte cc, byte value) {
  sendRawSerialMIDI(0xB0, cc, value);
}

// Send Program Change via Serial
void sendSerialProgramChange(byte program) {
  if (!serialMidiEnabled) return;
  byte channelStatus = 0xC0 | ((serialMidiChannel - 1) & 0x0F);
  Serial.write(channelStatus);
  Serial.write(program);
}

// Send Pitch Bend via Serial (14-bit value, 0-16383)
void sendSerialPitchBend(int value) {
  if (!serialMidiEnabled) return;
  
  // Clamp value to 14-bit range
  value = constrain(value, 0, 16383);
  
  // Split into 7-bit bytes
  byte lsb = value & 0x7F;
  byte msb = (value >> 7) & 0x7F;
  
  byte channelStatus = 0xE0 | ((serialMidiChannel - 1) & 0x0F);
  Serial.write(channelStatus);
  Serial.write(lsb);
  Serial.write(msb);
}

// Send Aftertouch via Serial
void sendSerialAftertouch(byte pressure) {
  if (!serialMidiEnabled) return;
  byte channelStatus = 0xD0 | ((serialMidiChannel - 1) & 0x0F);
  Serial.write(channelStatus);
  Serial.write(pressure);
}

// Send Polyphonic Aftertouch via Serial
void sendSerialPolyAftertouch(byte note, byte pressure) {
  if (!serialMidiEnabled) return;
  byte channelStatus = 0xA0 | ((serialMidiChannel - 1) & 0x0F);
  Serial.write(channelStatus);
  Serial.write(note);
  Serial.write(pressure);
}

// Send All Notes Off (CC 123)
void sendSerialAllNotesOff() {
  for (int i = 0; i < 128; i++) {
    sendSerialNoteOff(i, 0);
  }
}

// Send All Sound Off (CC 120)
void sendSerialAllSoundOff() {
  sendSerialCC(120, 0);
}

// Reset All Controllers (CC 121)
void sendSerialResetControllers() {
  sendSerialCC(121, 0);
}

// Set Serial MIDI channel (1-16)
void setSerialMidiChannel(int channel) {
  if (channel >= 1 && channel <= 16) {
    serialMidiChannel = channel;
    Serial.print("[SerialMIDI] Channel set to: ");
    Serial.println(serialMidiChannel);
  }
}

// Enable/disable Serial MIDI
void setSerialMidiEnabled(bool enabled) {
  serialMidiEnabled = enabled;
  Serial.print("[SerialMIDI] ");
  Serial.println(enabled ? "Enabled" : "Disabled");
}

// Toggle Serial MIDI
void toggleSerialMidi() {
  setSerialMidiEnabled(!serialMidiEnabled);
}

// Print Serial MIDI status
void printSerialMidiStatus() {
  Serial.println("=== Serial MIDI Status ===");
  Serial.print("Enabled: ");
  Serial.println(serialMidiEnabled ? "Yes" : "No");
  Serial.print("Channel: ");
  Serial.println(serialMidiChannel);
  Serial.print("Baud Rate: ");
  Serial.println(SERIAL_MIDI_BAUDRATE);
  Serial.println("==========================");
}

#endif // SERIAL_MIDI_DISPATCHER_H
