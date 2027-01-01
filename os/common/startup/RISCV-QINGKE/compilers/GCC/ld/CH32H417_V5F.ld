/*
    ChibiOS - Copyright (C) 2006-2026 Giovanni Di Sirio

    Licensed under the Apache License, Version 2.0 (the "License");
    you may not use this file except in compliance with the License.
    You may obtain a copy of the License at

        http://www.apache.org/licenses/LICENSE-2.0

    Unless required by applicable law or agreed to in writing, software
    distributed under the License is distributed on an "AS IS" BASIS,
    WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
    See the License for the specific language governing permissions and
    limitations under the License.
*/

/*
 * CH32H417 RISC-V QingKe memory setup for the V5F core. The code flash is
 * mapped at address zero, the first 64k are left to the image of the V3F,
 * which is the core that starts after a reset and that wakes up this one.
 * The image is linked at 0x00010000 and programmed at 0x08010000.
 * The code runs from the flash, through the instruction cache.
 * The data is in the DTCM, whose first 512 bytes are the area of the
 * hardware stacking (CSR 0xBC4, reset value).
 * The functions in the section .itcm are copied to the ITCM by the startup
 * code.
 * The DMA controllers use the shared SRAM: the variables in the section
 * .shared, which are not initialized, go to its upper half.
 */

MEMORY
{
    flash0 (rx) : org = 0x00010000, len = 896k  /* Code flash           */
    flash1 (rx) : org = 0x00000000, len = 0
    flash2 (rx) : org = 0x00000000, len = 0
    flash3 (rx) : org = 0x00000000, len = 0
    flash4 (rx) : org = 0x00000000, len = 0
    flash5 (rx) : org = 0x00000000, len = 0
    flash6 (rx) : org = 0x00000000, len = 0
    flash7 (rx) : org = 0x00000000, len = 0
    ram0   (wx) : org = 0x200C0200, len = 0x3FE00  /* DTCM, less 512 bytes  */
    ram1   (wx) : org = 0x20140000, len = 256k  /* Shared SRAM, upper half */
    ram2   (wx) : org = 0x200A0000, len = 128k  /* ITCM                  */
    ram3   (wx) : org = 0x00000000, len = 0
    ram4   (wx) : org = 0x00000000, len = 0
    ram5   (wx) : org = 0x00000000, len = 0
    ram6   (wx) : org = 0x00000000, len = 0
    ram7   (wx) : org = 0x00000000, len = 0
}

/* Memory region aliases */
REGION_ALIAS("VECTORS_FLASH", flash0);
REGION_ALIAS("VECTORS_FLASH_LMA", flash0);
REGION_ALIAS("XTORS_FLASH", flash0);
REGION_ALIAS("XTORS_FLASH_LMA", flash0);
REGION_ALIAS("TEXT_FLASH", flash0);
REGION_ALIAS("TEXT_FLASH_LMA", flash0);
REGION_ALIAS("RODATA_FLASH", flash0);
REGION_ALIAS("RODATA_FLASH_LMA", flash0);
REGION_ALIAS("VARIOUS_FLASH", flash0);
REGION_ALIAS("VARIOUS_FLASH_LMA", flash0);
REGION_ALIAS("MAIN_STACK_RAM", ram0);
REGION_ALIAS("PROCESS_STACK_RAM", ram0);
REGION_ALIAS("DATA_RAM", ram0);
REGION_ALIAS("DATA_RAM_LMA", flash0);
REGION_ALIAS("BSS_RAM", ram0);
REGION_ALIAS("HEAP_RAM", ram0);

/* Before the generic rules, which take all the other variables.*/
SECTIONS
{
    .shared (NOLOAD) : ALIGN(32)
    {
        *(.shared .shared.*)
        . = ALIGN(4);
    } > ram1
}

/* Generic rules inclusion */
INCLUDE rules.ld

/* After the generic rules: the vector table is the first in the image.*/
SECTIONS
{
    .itcm : ALIGN(4)
    {
        __itcm_base__ = .;
        *(.itcm .itcm.*)
        . = ALIGN(4);
        __itcm_end__ = .;
    } > ram2 AT > flash0
    __textitcm_base__ = LOADADDR(.itcm);
}
