#include "firmware.h"
#include "flash.h"

// CRC32 computation helper function
uint32_t compute_crc32(const uint8_t *data, uint32_t length) {
  uint32_t crc = 0xFFFFFFFF;
  for (uint32_t i = 0; i < length; i++) {
    crc ^= data[i];
    for (uint8_t j = 0; j < 8; j++) {
      if (crc & 1)
        crc = (crc >> 1) ^ 0xEDB88320;
      else
        crc = crc >> 1;
    }
  }
  return ~crc;
}

int validate_firmware(firmware_declaration *fw) {
  if (fw == 0) {
    return -1;
  }

  // Check if the unique number matches the expected value
  if (fw->uniqueNumber != UniqueNumber) {
    return -1;
  }

  // Check if the size matches the expected value
  if (fw->size != SLOT_SIZE) {
    return -1;
  }

  // CRC match after reading firmware from flash
  if (fw->crc != compute_crc32((uint8_t *)fw, sizeof(firmware_declaration))) {
    return -1;
  }

  return 0;
}
