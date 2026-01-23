#include "firmware.h"
#include "flash.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
  if (flash_open() != 0) {
    printf("Flash file did not open successfully\n");
    return 1;
  }

  firmware_declaration spaceA;
  firmware_declaration spaceB;

  flash_read(BOOTLOADER_SIZE, (uint8_t *)&spaceA, sizeof(spaceA));
  flash_read(BOOTLOADER_SIZE + SLOT_SIZE, (uint8_t *)&spaceB, sizeof(spaceB));

  int slot1 = validate_firmware(&spaceA);
  int slot2 = validate_firmware(&spaceB);

  if (slot1 == 0) {
    printf("Slot 1 is valid\n");
    flash_write(BOOTLOADER_SIZE, (uint8_t *)&spaceA, sizeof(spaceA));
  } else if (slot2 == 0) {
    printf("Slot 2 is valid\n");
    flash_write(BOOTLOADER_SIZE + SLOT_SIZE, (uint8_t *)&spaceB,
                sizeof(spaceB));
  } else {
    printf("No valid firmware found\n");
    return 1;
  }

  flash_close();
  return 0;
}