#ifndef FLASH_H
#define FLASH_H

#include <stdint.h>
#include <stdio.h>

#define FLASH_FILE "flash.bin"
#define FLASH_SIZE (512 * 1024) // 512KB

// Bootloader size
#define BOOTLOADER_SIZE (32 * 1024) // 32KB

// Slot size
#define SLOT_SIZE (128 * 1024) // 128KB

// Metadata size
#define METADATA_SIZE (4 * 1024) // 4KB

// Flash file operations
int flash_open(void);
void flash_close(FILE *f);
int flash_read(FILE *f, uint32_t address, uint8_t *buffer, uint32_t size);
int flash_write(FILE *f, uint32_t address, const uint8_t *data, uint32_t size);

#endif