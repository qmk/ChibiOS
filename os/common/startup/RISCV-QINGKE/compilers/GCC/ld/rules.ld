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
 * RISC-V QingKe generic sections setup, the memory regions and their
 * aliases are defined by the device-specific file including this one.
 */

/* Entry point */
ENTRY(_crt0_entry)

SECTIONS
{
    /* Main stack (used for interrupts/exceptions) */
    .mstack (NOLOAD) : ALIGN(16)
    {
        __main_stack_base__ = .;
        . += __main_stack_size__;
        . = ALIGN(16);
        __main_stack_end__ = .;
    } > MAIN_STACK_RAM

    /* Process stack (used by main thread) */
    .pstack (NOLOAD) : ALIGN(16)
    {
        __process_stack_base__ = .;
        __main_thread_stack_base__ = .;
        . += __process_stack_size__;
        . = ALIGN(16);
        __process_stack_end__ = .;
        __main_thread_stack_end__ = .;
    } > PROCESS_STACK_RAM

    /* Hardware vector table. The core resets to the first entry, which
       is a jump to _crt0_entry. */
    .vectors : ALIGN(1024)
    {
        __vectors_base__ = .;
        KEEP(*(.vectors))
        __vectors_end__ = .;
    } > VECTORS_FLASH AT > VECTORS_FLASH_LMA

    /* Init section - contains _crt0_entry */
    .init : ALIGN(4)
    {
        KEEP(*(.init))
    } > TEXT_FLASH AT > TEXT_FLASH_LMA

    /* Global constructors/destructors. Prioritized entries are sorted by
       ascending priority, entries without a priority come last. Pre-init
       sections with a suffix, which the compiler does not emit, are sorted
       by name. CRT0 walks the pre-init and init arrays forward and the fini
       array backward. */
    .xtors (READONLY) : ALIGN(4)
    {
        __preinit_array_base__ = .;
        KEEP(*(SORT(.preinit_array.*)))
        KEEP(*(.preinit_array))
        __preinit_array_end__ = .;
        __init_array_base__ = .;
        KEEP(*(SORT_BY_INIT_PRIORITY(.init_array.*)))
        KEEP(*(.init_array))
        __init_array_end__ = .;
        __fini_array_base__ = .;
        KEEP(*(SORT_BY_INIT_PRIORITY(.fini_array.*)))
        KEEP(*(.fini_array))
        __fini_array_end__ = .;
    } > XTORS_FLASH AT > XTORS_FLASH_LMA

    /* Code */
    .text : ALIGN(4)
    {
        __text_base__ = .;
        *(.text)
        *(.text.*)
        *(.gnu.linkonce.t.*)
        __text_end__ = .;
    } > TEXT_FLASH AT > TEXT_FLASH_LMA

    /* Read-only data */
    .rodata : ALIGN(4)
    {
        __rodata_base__ = .;
        *(.rodata)
        *(.rodata.*)
        *(.gnu.linkonce.r.*)
        *(.srodata)
        *(.srodata.*)
        . = ALIGN(4);
        __rodata_end__ = .;
    } > RODATA_FLASH AT > RODATA_FLASH_LMA

    /* RISC-V exception handling (C++ exceptions) */
    .eh_frame_hdr : ALIGN(4)
    {
        *(.eh_frame_hdr)
    } > VARIOUS_FLASH AT > VARIOUS_FLASH_LMA

    .eh_frame : ALIGN(4)
    {
        __eh_frame_base__ = .;
        *(.eh_frame)
        __eh_frame_end__ = .;
    } > VARIOUS_FLASH AT > VARIOUS_FLASH_LMA

    /* Small data section for linker relaxation.
       NOTE: Data copy symbols start here so CRT0 copies both .sdata
       and .data, including any following RAM code, from flash to RAM. */
    .sdata : ALIGN(4)
    {
        __global_pointer$ = . + 0x800;
        PROVIDE(_textdata = LOADADDR(.sdata));
        PROVIDE(_data = .);
        __textdata_base__ = LOADADDR(.sdata);
        __data_base__ = .;
        *(.sdata)
        *(.sdata.*)
        *(.gnu.linkonce.s.*)
        . = ALIGN(4);
    } > DATA_RAM AT > DATA_RAM_LMA

    /* Initialized data (contiguous with .sdata for CRT0 copy).
       NOTE: ALIGN_WITH_INPUT makes the load address follow the padding
       inserted in RAM when an input section is aligned to more than 4
       bytes, CRT0 copies .sdata and .data as a single block. */
    .data : ALIGN_WITH_INPUT
    {
        *(.data)
        *(.data.*)
        *(.gnu.linkonce.d.*)
        . = ALIGN(4);
        __data_end__ = SIZEOF(.ramtext) ? ADDR(.ramtext) + SIZEOF(.ramtext) : .;
        PROVIDE(_edata = __data_end__);
    } > DATA_RAM AT > DATA_RAM_LMA

    /* Executable RAM is copied in the same pass as initialized data. */
    .ramtext : ALIGN_WITH_INPUT
    {
        *(.ramtext)
        *(.ramtext.*)
        . = ALIGN(4);
    } > DATA_RAM AT > DATA_RAM_LMA

    /* CRT0 copies all three sections with one loop, their spacing must be the
       same in the load image and in RAM.*/
    ASSERT(!SIZEOF(.data) ||
           (LOADADDR(.data) - LOADADDR(.sdata)) == (ADDR(.data) - ADDR(.sdata)),
           "initialized data sections are not contiguous in the load image")

    ASSERT(!SIZEOF(.ramtext) ||
           (LOADADDR(.ramtext) - LOADADDR(.sdata)) == (ADDR(.ramtext) - ADDR(.sdata)),
           "RAM code is not contiguous with the initialized data")

    /* The linker places the initialized sections not listed in this script
       after .data. Without RAM code that is after __data_end__, where CRT0
       does not copy them. With RAM code they are inside the copied block.
       A NOLOAD section inserted after .data is refused as well, insert it
       after .ramtext.*/
    ASSERT(. == __data_end__,
           "initialized data in a section that is not listed in rules.ld")

    /* BSS has no flash image. Give it its own RAM load address so ld
       cannot merge it with preceding executable .ramtext in a RWX segment.
       Include .sbss so crt0 clears it too. */
    .bss (NOLOAD) : AT(ADDR(.bss)) ALIGN(4)
    {
        __bss_base__ = .;
        *(.sbss)
        *(.sbss.*)
        *(.gnu.linkonce.sb.*)
        *(.bss)
        *(.bss.*)
        *(.gnu.linkonce.b.*)
        *(COMMON)
        . = ALIGN(4);
        __bss_end__ = .;
        PROVIDE(end = .);
    } > BSS_RAM

    /* Uninitialized data preserved across resets, not cleared by crt0 */
    .noinit (NOLOAD) : ALIGN(4)
    {
        __noinit_base__ = .;
        *(.noinit)
        *(.noinit.*)
        . = ALIGN(4);
        __noinit_end__ = .;
    } > BSS_RAM

    /* Heap - uses remaining RAM after BSS */
    .heap (NOLOAD) : ALIGN(16)
    {
        __heap_base__ = .;
        . = ORIGIN(HEAP_RAM) + LENGTH(HEAP_RAM);
        __heap_end__ = .;
    } > HEAP_RAM

    /* Memory region symbols for runtime */
    __ram0_base__   = ORIGIN(ram0);
    __ram0_size__   = LENGTH(ram0);
    __ram0_end__    = __ram0_base__ + __ram0_size__;
    __flash0_base__ = ORIGIN(flash0);
    __flash0_size__ = LENGTH(flash0);
    __flash0_end__  = __flash0_base__ + __flash0_size__;

    /* Discard unwanted sections */
    /DISCARD/ :
    {
        *(.note.GNU-stack)
        *(.comment)
        *(.gnu.attributes)
    }

    ASSERT((_vectors & 1023) == 0,
           "QingKe vector table must be 1024-byte aligned")
    ASSERT(_vectors == __vectors_base__,
           "unexpected padding before the QingKe vector table")
    ASSERT((__main_stack_end__ & 15) == 0,
           "exception stack must be 16-byte aligned")
    ASSERT((__process_stack_end__ & 15) == 0,
           "process stack must be 16-byte aligned")
}
