SECTIONS
{
    HIDDEN(__romPos = 0);
    _gp = cod_SDATA_START + 0x7FF0;
    cod_ROM_START = __romPos;
    cod_VRAM = ADDR(.cod);
    .cod 0x100000 : AT(cod_ROM_START)
    {
        FILL(0x00000000);
        cod_TEXT_START = .;
        build/asm/cod/000000.o(.text*);
        build/asm/cod/29FFE0.o(.text*);
        . = ALIGN(., 16);
        cod_TEXT_END = .;
        cod_TEXT_SIZE = ABSOLUTE(cod_TEXT_END - cod_TEXT_START);
        cod_DATA_START = .;
        build/asm/cod/000000.o(.data*);
        build/asm/cod/29FFE0.o(.data*);
        build/asm/data/cod/2A4D00.data.o(.data*);
        . = ALIGN(., 16);
        cod_DATA_END = .;
        cod_DATA_SIZE = ABSOLUTE(cod_DATA_END - cod_DATA_START);
        cod_RODATA_START = .;
        build/asm/cod/000000.o(.rodata*);
        build/asm/cod/29FFE0.o(.rodata*);
        build/asm/data/cod/2C8200.rodata.o(.rodata*);
        . = ALIGN(., 16);
        cod_RODATA_END = .;
        cod_RODATA_SIZE = ABSOLUTE(cod_RODATA_END - cod_RODATA_START);
        cod_GCC_EXCEPT_TABLE_START = .;
        build/asm/cod/000000.o(.gcc_except_table*);
        build/asm/cod/29FFE0.o(.gcc_except_table*);
        build/asm/data/cod/2F6C80.gcc_except_table.o(.gcc_except_table*);
        . = ALIGN(., 16);
        cod_GCC_EXCEPT_TABLE_END = .;
        cod_GCC_EXCEPT_TABLE_SIZE = ABSOLUTE(cod_GCC_EXCEPT_TABLE_END - cod_GCC_EXCEPT_TABLE_START);
        cod_SDATA_START = .;
        build/asm/cod/000000.o(.sdata*);
        build/asm/cod/29FFE0.o(.sdata*);
        build/asm/data/cod/2F6D00.sdata.o(.sdata*);
        . = ALIGN(., 16);
        cod_SDATA_END = .;
        cod_SDATA_SIZE = ABSOLUTE(cod_SDATA_END - cod_SDATA_START);
    }
    cod_bss_VRAM = ADDR(.cod_bss);
    .cod_bss (NOLOAD) :
    {
        FILL(0x00000000);
        cod_SBSS_START = .;
        build/asm/cod/000000.o(.sbss COMMON .scommon);
        build/asm/cod/29FFE0.o(.sbss COMMON .scommon);
        build/asm/data/cod/003FA880.sbss.o(.sbss COMMON .scommon);
        . = ALIGN(., 16);
        cod_SBSS_END = .;
        cod_SBSS_SIZE = ABSOLUTE(cod_SBSS_END - cod_SBSS_START);
        cod_BSS_START = .;
        build/asm/cod/000000.o(.bss COMMON .scommon);
        build/asm/cod/29FFE0.o(.bss COMMON .scommon);
        build/asm/data/cod/003FC300.bss.o(.bss COMMON .scommon);
        . = ALIGN(., 16);
        cod_BSS_END = .;
        cod_BSS_SIZE = ABSOLUTE(cod_BSS_END - cod_BSS_START);
    }
    __romPos += SIZEOF(.cod);
    __romPos = ALIGN(__romPos, 16);
    . = ALIGN(., 16);
    cod_ROM_END = __romPos;
    cod_VRAM_END = .;

    /DISCARD/ :
    {
        *(*);
    }
}
