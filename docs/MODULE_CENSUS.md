# Static module census

This inventory is based on the local ISO manifest and extracted boot ELF. Extracted bytes remain under Git-ignored `local-data/`.

## Boot executable

| File | Format | Role in current scope |
|---|---|---|
| `SLUS_213.04` | ELF32 little-endian MIPS `ET_EXEC`; one `PT_LOAD` at `0x00100000` | First byte-matching/recompilation target (EE/R5900). |

## `GAME/0MOD` IOP payloads

All 12 `.IRX` files are ELF32 little-endian MIPS `ET_IRX` (`e_type=0xFF80`, `e_machine=8`) with `.iopmod` and relocation sections. They are IOP modules, a distinct CPU/toolchain class from the main EE executable.

| File | Size (bytes) | `.iopmod` name | Named by boot ELF strings? |
|---|---:|---|---|
| `CDVDSTM.IRX` | 33,521 | `cdvd_st_driver` | yes |
| `HELLO.IRX` | 11,872 | not readable as ASCII | yes |
| `LIBSD.IRX` | 30,085 | `Sound_Device_Library` | yes |
| `MCMAN.IRX` | 96,181 | `mcman` | yes |
| `MCSERV.IRX` | 7,385 | `mcserv` | yes |
| `MSIFRPC.IRX` | 8,105 | `IOP_MSIF_rpc_interface` | no matching boot-ELF string found |
| `NETCNFIF.IRX` | 15,333 | `Netcnf_Interface` | no matching boot-ELF string found |
| `PADMAN.IRX` | 45,925 | `padman` | yes |
| `SDRDRV.IRX` | 9,161 | `sdr_driver` | yes |
| `SIO2MAN.IRX` | 6,641 | `sio2man` | yes |
| `SPDUART.IRX` | 18,537 | `INET_SPEED_UART_driver` | no matching boot-ELF string found |
| `USBKB.IRX` | 12,853 | `USB_Keyboard_Driver` | no matching boot-ELF string found |

The boot ELF also names `DNAS300.IMG` (present in `GAME/0MOD`), `smap.irx` (not present as a disc file), and the eight listed IRXs marked `yes`. The disc contains two raw non-ELF images: `DNAS300.IMG` (278,641 bytes) and `IOPRP300.IMG` (275,345 bytes). A string reference is not proof of a specific runtime load address or that a module belongs in the first matching target.

## Matching scope decision

Start with `SLUS_213.04` as the main EE executable. Keep IOP IRXs and the raw IOP images in the census as runtime dependencies; onboard any of them as separate recompilation targets only after tracing their load/use and deciding that their bytes are part of the required proof.
