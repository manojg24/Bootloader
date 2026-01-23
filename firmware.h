#ifndef FIRMWARE_H
#define FIRMWARE_H

#include <stdint.h>

#define UniqueNumber 0x1A2B3C4D

typedef struct {
  uint32_t uniqueNumber;
  uint32_t size;
  uint32_t crc;
} firmware_declaration;

// Validates firmware by checking the unique number
// Returns 0 if valid, -1 if invalid
int validate_firmware(firmware_declaration *fw);

uint32_t compute_crc32(const uint8_t *data, uint32_t length);

#endif