Goal:
- Simulated secure bootloader on macOS
- Dual-slot firmware update
- CRC integrity verification
- OTA update via HTTP
- Rollback protection

Constraints:
- No hardware
- Flash simulated as file
- Written in C


Flash Memory Layout:

0x00000 - 0x07FFF   Bootloader (32 KB)
0x08000 - 0x27FFF   Slot A (128 KB)
0x28000 - 0x47FFF   Slot B (128 KB)
0x48000 - 0x48FFF   Metadata (4 KB)

How it works:

1. Load metadata
2. Check active slot
3. Validate firmware:
   - Uniquenumber
   - size
   - CRC
4. If valid - boot
5. If invalid - try other slot
6. If both invalid - stay in bootloader