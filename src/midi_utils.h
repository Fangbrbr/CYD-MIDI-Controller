#ifndef MIDI_UTILS_H
#define MIDI_UTILS_H

#include "common_definitions.h"
#include "serial_midi_dispatcher.h"

// Enable Serial MIDI output (for USB/Serial connection to DAW or other MIDI devices)
#define ENABLE_SERIAL_MIDI 1

// Scale definitions
Scale scales[] = {
  {"Major", {0, 2, 4, 5, 7, 9, 11, 0}, 7},
  {"Minor", {0, 2, 3, 5, 7, 8, 10, 0}, 7},
  {"Dorian", {0, 2, 3, 5, 7, 9, 10, 0}, 7},
  {"Penta", {0, 2, 4, 7, 9, 0, 0, 0}, 5},
  {"Blues", {0, 3, 5, 6, 7, 10, 0, 0}, 6},
  {"Chrome", {0, 1, 2, 3, 4, 5, 6, 7}, 8}
};
const int NUM_SCALES = 6;

// MIDI utility functions
void sendMIDI(byte cmd, byte note, byte vel) {
  if (!deviceConnected && !serialMidiEnabled) return;
  
  midiPacket[2] = cmd;
  midiPacket[3] = note;
  midiPacket[4] = vel;
  
  // Send via BLE if connected
  if (deviceConnected) {
    pCharacteristic->setValue(midiPacket, 5);
    pCharacteristic->notify();
  }
  
  // Also send via Serial if enabled
  #if ENABLE_SERIAL_MIDI
    sendSerialMIDI(cmd, note, vel);
  #endif
}

// Send MIDI via Serial (USB or hardware UART)
// Format: Standard MIDI over Serial (3 bytes: status, data1, data2)
void sendSerialMIDI(byte cmd, byte note, byte vel) {
  // Extract command type and channel
  byte cmdType = cmd & 0xF0;
  byte channel = cmd & 0x0F;
  
  // Use the serial dispatcher with proper channel handling
  switch (cmdType) {
    case 0x90: // Note On
      sendSerialNoteOn(note, vel);
      break;
    case 0x80: // Note Off
      sendSerialNoteOff(note, vel);
      break;
    default:
      // For other commands, use raw send
      sendRawSerialMIDI(cmd, note, vel);
      break;
  }
}

// Send pitch bend via Serial (14-bit value)
void sendSerialPitchBend(int value) {
  // Delegate to serial dispatcher
  ::sendSerialPitchBend(value);
}

// Send CC via Serial
void sendSerialCC(byte cc, byte value) {
  // Delegate to serial dispatcher
  ::sendSerialCC(cc, value);
}

int getNoteInScale(int scaleIndex, int degree, int octave) {
  if (scaleIndex >= NUM_SCALES) return 60;
  
  // If degree exceeds scale notes, wrap to next octave
  int actualDegree = degree % scales[scaleIndex].numNotes;
  int octaveOffset = degree / scales[scaleIndex].numNotes;
  
  int rootNote = 60; // C4
  return rootNote + scales[scaleIndex].intervals[actualDegree] + ((octave - 4 + octaveOffset) * 12);
}

String getNoteNameFromMIDI(int midiNote) {
  String noteNames[] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
  int noteIndex = midiNote % 12;
  int octave = (midiNote / 12) - 1;
  return noteNames[noteIndex] + String(octave);
}

void stopAllModes() {
  // Stop all notes via BLE and Serial
  for (int i = 0; i < 128; i++) {
    sendMIDI(0x80, i, 0);
  }
  
  // Also send explicit all-notes-off via serial
  sendSerialAllNotesOff();
}

#endif