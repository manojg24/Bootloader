#include "flash.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
  if (flash_open() != 0) {
    printf("Flash file did not open successfully\n");
    return 1;
  }

  flash_close();
  return 0;
}