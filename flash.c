#include "flash.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// File handle for flash simulation
static FILE *flash_file = NULL;

int flash_open(void) {
  // Try to open existing file
  flash_file = fopen(FLASH_FILE, "r+b");

  if (flash_file == NULL) {
    // File doesn't exist, create it
    flash_file = fopen(FLASH_FILE, "w+b");
    if (flash_file == NULL) {
      return -1;
    }

    // Initialize flash to all 0xFF (erased state)
    uint8_t *buffer = (uint8_t *)malloc(FLASH_SIZE);
    if (buffer == NULL) {
      fclose(flash_file);
      flash_file = NULL;
      return -1;
    }

    memset(buffer, 0xFF, FLASH_SIZE);
    fwrite(buffer, 1, FLASH_SIZE, flash_file);
    free(buffer);
    fflush(flash_file);
  }

  return 0;
}

void flash_close(void) {
  if (flash_file != NULL) {
    fclose(flash_file);
    flash_file = NULL;
  }
}

int flash_read(uint32_t address, uint8_t *buffer, uint32_t size) {
  if (flash_file == NULL)
    return -1;
  fseek(flash_file, address, SEEK_SET);
  return fread(buffer, 1, size, flash_file) == size ? 0 : -1;
}

int flash_write(uint32_t address, const uint8_t *data, uint32_t size) {
  if (flash_file == NULL)
    return -1;
  fseek(flash_file, address, SEEK_SET);
  return fwrite(data, 1, size, flash_file) == size ? 0 : -1;
}
