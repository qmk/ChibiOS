# Changelog

All notable changes to ChibiOS are documented in this file. Entries reference
the GitHub pull request implementing the change where available; fixes also
applied to a maintenance branch are marked *(backported to 21.11.6)*.

## [Unreleased]

### Added

- [RT] `chSysGetCoreIdX()` returns the identifier of the calling core in
  every configuration and from any context; without `CH_CFG_SMP_MODE` it is
  always zero. The port function `port_get_core_id()` exists in SMP builds
  only
  ([#851](https://github.com/chibios-upstream/chibios/pull/851)).
- [NIL] `chSysGetCoreIdX()` and the `core_id_t` type, as in RT; the
  identifier is always zero
  ([#852](https://github.com/chibios-upstream/chibios/pull/852)).
- [STM32] I2Cv4: optional `STM32_I2C_WAIT_STOP` setting (default `FALSE`).
  With it, master transfers return only after the STOP condition has
  completed on the bus, so the peripheral, its pins or its clock can be
  changed right after a transfer
  ([#805](https://github.com/chibios-upstream/chibios/pull/805)).
- [RISCV] RT and NIL port for the WCH QingKe V3B (CH32V205) and V4C
  (CH32X035, CH32X033, CH592) RISC-V cores, `RISCV-QINGKE`: a compact mode,
  where the kernel lock is the global interrupt enable, and on the V3B an
  advanced mode with hardware stacking, interrupt nesting and a fast
  interrupt class above the kernel lock. Start-up code, linker rules and
  kernel test applications for the devices are included
  ([#785](https://github.com/chibios-upstream/chibios/pull/785),
  [#848](https://github.com/chibios-upstream/chibios/pull/848)).
- [HAL] Buffered SIO: optional receive readiness watermarks,
  `BSIO_USE_RX_FLOW_CONTROL` (default `FALSE`). An application callback
  is asked to stop the sender before the software receive queue fills,
  while the driver keeps draining the hardware into reserved headroom,
  and to resume it once the consumer has freed space; automatic RTS only
  reflects the hardware receive capacity
  ([#676](https://github.com/chibios-upstream/chibios/pull/676)).
- [STM32] RT-STM32-LWIP-FATFS-USB-HTTPS: NUCLEO-H755ZI target, SDMMC1 on
  the Zio connector CN8
  ([#704](https://github.com/chibios-upstream/chibios/pull/704)).
- [STM32] RT-STM32-LWIP: NUCLEO-H755ZI targets, classic HAL and XHAL, with
  the Ethernet buffers in SRAM3 under the nocache MPU region
  ([#703](https://github.com/chibios-upstream/chibios/pull/703)).
- [STM32] UART driver on the GPDMA devices (STM32H5, U5, U3 and C5), where
  `HAL_USE_UART` did not build: the USARTv3 driver gets a GPDMA path, with
  the `STM32_UART_<port>_RX_DMA3_CHANNEL` and `_TX_DMA3_CHANNEL` settings
  in `mcuconf.h`
  ([#672](https://github.com/chibios-upstream/chibios/pull/672)).
- [STM32] STM32H7xx embedded flash (EFL) driver for the single-bank
  H72x/H73x, H750 and H7B0 and the dual-bank H74x/H75x and H7A3/H7B3; the
  geometry comes from the flash-size register, reduced-density dual-bank
  devices are exposed as one contiguous flash
  ([#675](https://github.com/chibios-upstream/chibios/pull/675)).
- [VFS] `vfsFileSync()` and `vfsFileTruncate()` file node methods,
  implemented by the FatFS and LittleFS drivers, `vfsIOSync()` and
  `vfsIOTruncate()` for descriptors, and `fsync()` and `ftruncate()` in the
  Newlib bindings
  ([#656](https://github.com/chibios-upstream/chibios/pull/656)).
- [VFS] `vfsNodeClose()`, closes a node by releasing the caller reference
  ([#642](https://github.com/chibios-upstream/chibios/pull/642)).
- [VFS] Newlib bindings: `unlink()`, `rename()` and `mkdir()` through the
  VFS root, and `newlibVfsGetIO()` for the operations without a Newlib
  system call
  ([#632](https://github.com/chibios-upstream/chibios/pull/632)).
- [VFS] `VO_DIRECTORY` and `VO_CLOEXEC` open flags; open arguments are
  validated before any allocation or driver call, and a trailing separator
  or `VO_DIRECTORY` selects the directory lookup first
  ([#631](https://github.com/chibios-upstream/chibios/pull/631)).
- [VFS] `vfs_io_c` I/O context: a caller-provided descriptor table owning
  node references, with `dup`/`dup2`, the `VFD_CLOEXEC` descriptor flag and
  an optional borrowed root for the path operations; open reserves its
  descriptor before calling the file system
  ([#631](https://github.com/chibios-upstream/chibios/pull/631)).
- [VFS] Optional local mutual exclusion, `VFS_CFG_USE_MUTUAL_EXCLUSION`,
  disabled by default: a mutex in each overlay and root protects its mount
  table and current directory without serializing the operations, the FatFS
  driver serializes its native calls with one module mutex and the LittleFS
  driver with one mutex per instance, so `FF_FS_REENTRANT` and the LittleFS
  thread-safe build are no longer required for concurrent use
  ([#613](https://github.com/chibios-upstream/chibios/pull/613)).
- [HAL] AVR ATmega: `ATMEGA8_MINIMAL` and `ATMEGA162_MINIMAL` boards for the
  older devices, the `RT-ATMEGA8-MINIMAL` and `NIL-ATMEGA8-MINIMAL` demos,
  and the `RT-ATMEGA162-XMEM` demo, which uses a 32 KiB SRAM on the external
  memory interface as the kernel core memory
  ([#667](https://github.com/chibios-upstream/chibios/pull/667)).
- [HAL] AVR ATmega SIO driver on the USARTv1: `SIOD0`–`SIOD3` on
  USART0–USART3, allocated with the `AVR_SIO_USE_USARTx` switches, and a
  `testhal/AVR/multi/SIO` echo test on every port of the Arduino Uno,
  Arduino Mega, ATmega8 and ATmega162 targets
  ([#584](https://github.com/chibios-upstream/chibios/pull/584),
  [#668](https://github.com/chibios-upstream/chibios/pull/668)).
- [HAL] Quadrature encoder abstract interface, `BaseEncoder` in
  `hal_encoder.h`, and a GPIO quadrature encoder complex driver
  implementing it in software on PAL pad events, usable on any port with
  `PAL_USE_CALLBACKS` (`os/hal/lib/complex/gpio_qencoder`). Self-checking
  test for the Arduino Uno in `testhal/AVR/MEGA/ENCODER`
  ([#582](https://github.com/chibios-upstream/chibios/pull/582)).
- [RP] RP2350 boot flash options in the classic HAL and XHAL ports, both off
  by default: `RP_QMI_USE_CONTINUOUS_READ` puts the flash in continuous
  read, so an XIP cache miss skips the read command (28 flash clocks
  instead of 36 for a quad EBh read), and falls back to normal reads if
  the check fails; `RP_QMI_MIN_DESELECT_NS` sets the chip select high
  time between reads, also across `RP_CLOCK_DYNAMIC` clock switches
  ([#581](https://github.com/chibios-upstream/chibios/pull/581)).
- [STM32] STM32H5F5 support in the classic HAL and XHAL STM32H5xx ports:
  registry, `STM32H5F5xJ.ld` linker script, mcuconf/xmcuconf templates and
  updater scripts, the `ST_STM32H5F5J_DK` board and RT-STM32-MULTI and
  RT-XHAL-STM32-MULTI configurations
  ([#578](https://github.com/chibios-upstream/chibios/pull/578)).
- [ARMV7R] Recursive locks in the ARMv7-R port, single core:
  `port_get_lock_status()` and `port_is_locked()`, so the X-class functions
  using them, such as `i2cGetAndClearErrorsX()`, link on ARMv7-R targets
  ([#543](https://github.com/chibios-upstream/chibios/pull/543)).
- [RT] Dynamic threads of the spawn kind, `chThdSpawnFromHeap()` and
  `chThdSpawnFromMemoryPool()`: the `thread_t` comes from a pool and the
  stack from a heap or a pool, described by the new
  `thread_heap_descriptor_t` and `thread_pool_descriptor_t` types and their
  `THD_HEAP_DECL()` and `THD_POOL_DECL()` initializers. No change to
  `thread_t`. The threads and dynamic threads documentation cover SMP
  systems with non-coherent caches, where the `thread_t` must be coherent
  and the stack can be in the core cacheable memory
  ([#567](https://github.com/chibios-upstream/chibios/pull/567)).
- [RT] DATA variants of the memory classes, from `CH_MEM_GLOBAL_DATA` to
  `CH_MEM_PRIVATE_COHERENT_DATA()`, for initialized variables such as the
  objects declared with `SEMAPHORE_DECL()`: the BSS classes discard the
  initializer without a warning. Without a port definition they fall back
  to the normal `.data`
  ([#565](https://github.com/chibios-upstream/chibios/pull/565)).
  The memory classes documentation lists what must be in coherent memory
  on SMP systems with non-coherent caches: all the `thread_t` structures,
  the synchronization objects used by more than one core, the data passed
  through pointers to another core, and the cache line rule
  ([#571](https://github.com/chibios-upstream/chibios/pull/571)).
- [XHAL] Stub platform in `os/xhal/ports/stub`, without drivers:
  XHAL-based code such as the test suites builds on targets that have no
  XHAL platform yet. The application provides the board files and an
  `xmcuconf.h` defining `__STUB_XMCUCONF__`; the system tick, periodic mode
  only, comes from the OS port or the application
  ([#564](https://github.com/chibios-upstream/chibios/pull/564)).
- [BUILD] `ASMXSRC_EXCLUDE` variable in the ARMCMx GCC and LLVM build rules:
  makefiles included before the rules can now leave files listed by other
  makefiles out of the build, such as the standard vector table replaced by
  a port; `ASMXSRC` itself is not modified
  ([#558](https://github.com/chibios-upstream/chibios/pull/558)).
- [TEST] `TEST_CFG_ASSERT_MESSAGES` option in the test framework: set to
  `FALSE`, the assertion messages are not stored and a failure reports only
  the test case and the step. The AVR RT and OSLIB test suite demos use it:
  AVR keeps the constant data in RAM, and with the messages they no longer
  fitted in the 8K of their devices
  ([#552](https://github.com/chibios-upstream/chibios/pull/552)).
- [SB] Sandbox PIDs: each start of a sandbox gets a new positive PID, valid
  until `sbFinalize()`, returned by `sbGetPidX()` on the host so that objects
  referring to one execution can detect a restart; guests get it with
  `sbGetPid()` and POSIX `getpid()`, and the `SB-CLIENT-RT-XHAL-XSHELL` demo
  has an `sbpid` command
  ([#537](https://github.com/chibios-upstream/chibios/pull/537)).
- [SB] Application-defined sandbox fastcalls and syscalls: the host table
  entries are weak aliases of the not implemented handler and
  `SB_SVC_HANDLER()` binds a handler to a code, for the host modules and for
  the application; the codes 64 to 95 and 192 to 223 are never used by
  ChibiOS, guests invoke them with `sbFastcallN()` and `sbSyscallN()`, and
  two handlers bound to the same code are a link error
  ([#533](https://github.com/chibios-upstream/chibios/pull/533)).
- [SB] FPU support in the FreeRTOS, ThreadX and Zephyr sandbox guests: the
  context switch also preserves FPSCR, the Zephyr guest is built for the FPU
  with `CONFIG_FPU`, the self-test clients check the FPU registers and
  `make USE_FPU=hard` builds the multi-target host demos and their sandbox
  images for the FPU
  ([#525](https://github.com/chibios-upstream/chibios/pull/525)).
- [SB] Eclipse ThreadX as a sandbox guest: ThreadX bindings in
  `os/various/threadx_bindings` with the `ARMvx-M-SB` port, the ThreadX
  kernel in `ext/threadx-6.5.2.202603.7z`, the `SB-CLIENT-THREADX` self-test
  client and the `RT-SB-SWITCHED-XSHELL-THREADX-MULTI` host demo
  ([#524](https://github.com/chibios-upstream/chibios/pull/524)).
- [SB] Zephyr kernel as a sandbox guest: Zephyr module in
  `os/various/zephyr_bindings` providing the `chibios_sb` architecture, SoC,
  board and tickless system timer, plus the `SB-CLIENT-ZEPHYR` self-test
  client and the `RT-SB-SWITCHED-XSHELL-ZEPHYR-MULTI` host demo; the Zephyr
  tree is fetched into `ext/zephyr` as described in `ext/zephyr_readme.md`,
  and it requires a Zephyr external architecture patch, provided in the
  module until an equivalent change is available upstream
  ([#521](https://github.com/chibios-upstream/chibios/pull/521),
  [#522](https://github.com/chibios-upstream/chibios/pull/522),
  [#523](https://github.com/chibios-upstream/chibios/pull/523)).
- [SB] ChibiOS/NIL as a sandbox guest over the `ARMvx-M-SB` port, with XHAL
  VIO drivers: the `SB-CLIENT-NIL-XHAL` guest demo and the
  `RT-SB-SWITCHED-XSHELL-NIL-MULTI` host demo. `sbuser.h` provides the host
  interval conventions as `SB_TIME_xxx` and leaves `TIME_xxx` to a ChibiOS
  guest kernel, and the sandbox port requires a 32-bit system time
  ([#519](https://github.com/chibios-upstream/chibios/pull/519)).
- [SB] Sandbox test suite in `test/sb`, executed by the RT XSHELL sandbox
  client when `XSHELL_CMD_TEST_SB_ENABLED` is `TRUE`: sandbox environment,
  host services, VRQ delivery and boundary benchmarks. The null fastcall
  `SB_FASTC_NOP` and the null syscall `SB_SYSC_NOP` (`sbNopFastcall()`,
  `sbNopSyscall()`) are added as round-trip references
  ([#517](https://github.com/chibios-upstream/chibios/pull/517)).
- [RT] New RFCU fault `CH_RFCU_THD_MISSED_DEADLINE`, collected when
  `chThdSleepUntilWindowed()` is called outside its `[prev, next)` window;
  the function still returns immediately without sleeping
  ([#276](https://github.com/chibios-upstream/chibios/pull/276)).
- [NIL] `chMsgPoll()` and `chMsgPollS()` in NIL, matching the RT polling
  interface. `chMsgWaitTimeout(TIME_IMMEDIATE)` with no sender now returns
  immediately as documented, instead of entering a maximum-length timed wait
  ([#312](https://github.com/chibios-upstream/chibios/pull/312)).
- [HAL] Safety counter API (classic HAL and XHAL): `halSftGetCounterX()`,
  `halSftGetCounterFrequencyX()`, `halSftIsCounterWithinX()`,
  `HAL_SFT_US2CNT()`/`HAL_SFT_NS2CNT()`, `halSftDelayX()`/`halSftDelayFromX()`.
  The register waits now use it, so on STM32C0, G0 and U0 a wait crossing the
  16-bit counter wrap no longer times out right away; the STM32 OTGv1 driver and
  STM32U5 OTG HS PHY startup delays use it instead of the OS realtime counter
  ([#435](https://github.com/chibios-upstream/chibios/pull/435),
  [#438](https://github.com/chibios-upstream/chibios/pull/438),
  [#440](https://github.com/chibios-upstream/chibios/pull/440))
  *(backported to 21.11.6, except #438 and #440)*.
- [HAL] USB Mass Storage class driver (Bulk-Only Transport, SCSI) exporting a
  `BaseBlockDevice` as a single logical unit, in `os/hal/lib/complex/usb_msd`:
  an application thread loops on `msdServe()`, `msdMediumChangedI()` reports a
  medium change, and `USB_USE_EP0_THREAD == FALSE` is required
  ([#428](https://github.com/chibios-upstream/chibios/pull/428)).
- [HAL] Serial over USB per-instance CDC line settings, optional with
  `SERIAL_USB_USE_LINE_CONTROL` (default `FALSE`): each SDU keeps its own
  line coding and DTR/RTS state, CDC requests are routed by the new
  `control_if` configuration field, `sduGetLineState()` and
  `sduGetLineStateI()` return a snapshot, and changes are reported with
  `SDU_*` channel flags and an optional callback.
  `USB_USE_EP0_THREAD == FALSE` is required
  ([#730](https://github.com/chibios-upstream/chibios/pull/730)).
- [HAL] WSPI status polling (classic and XHAL): `wspiPollStatusTimeout()`
  reads a status register until `(status & mask) == match` or a timeout
  expires, in hardware on STM32 OCTOSPIv2/v3 and through a generic fallback
  elsewhere. WSPI LLDs must now define `WSPI_LLD_SUPPORTS_STATUS_POLL`
  ([#279](https://github.com/chibios-upstream/chibios/pull/279)).
- [XHAL] STM32 XHAL platform integration of existing drivers: DAC, Ethernet,
  SDMMC and RNG on STM32H7; ADC, DAC, I2C, SPI and RNG on STM32L4+, plus RTC
  and SDMMC2 on STM32L4P5/Q5; RTC on STM32G0, U0 and U3; ADCv5, SPIv2 and
  xWDGv1 on STM32U0; RTC, OCTOSPI (two instances) and OTG USB on STM32U5. The
  STM32H7 and STM32L4+ ports now export the DWT-based safety timeout counter,
  so positive register-wait timeouts expire on them
  ([#338](https://github.com/chibios-upstream/chibios/pull/338),
  [#340](https://github.com/chibios-upstream/chibios/pull/340),
  [#401](https://github.com/chibios-upstream/chibios/pull/401),
  [#406](https://github.com/chibios-upstream/chibios/pull/406)).
- [XHAL] Crypto driver (`hal_crypto`) in XHAL: begin/update/final streams for
  hash, MAC, cipher and AEAD, single calls for signature, asymmetric
  encryption, key agreement and HKDF, caller-owned stream contexts and a key
  model that also fits HSM backends. STM32 CRYPv1 LLD for STM32H7 with
  AES-ECB/CBC, AES-GCM (96-bit nonces, not on STM32H74x/75x revision Y) and
  SHA-256 streams, and the `test/xcrypto` test suite
  ([#373](https://github.com/chibios-upstream/chibios/pull/373),
  [#374](https://github.com/chibios-upstream/chibios/pull/374)).
- [XHAL] STM32H755 dual-core demos `RT-XHAL-STM32H755ZIQ-DUAL-M7` and
  `RT-XHAL-STM32H755ZIQ-DUAL-M4` for the NUCLEO-H755ZI-Q: one RT instance per
  core in separate flash banks and RAM regions, the M7 initializing the shared
  clocks and GPIOs and signaling readiness to the M4 through HSEM 31
  ([#363](https://github.com/chibios-upstream/chibios/pull/363)).
- [XHAL] New STM32 XHAL low level drivers: SPIv4 (STM32H5/U3/U5), SPIv3
  (STM32H7), USBv2 (STM32C0/G0/H5/U0/U3), OTGv1 (STM32H7/L4+), ADCv4, FDCANv2
  and QUADSPIv2 (STM32H7), ADCv7 (STM32U3, with dual mode), CANv1 (bxCAN, CAN1
  on STM32L4+, with a three-argument `canSTM32SetFilters()` usable while the
  driver is ready) and the STM32U0 embedded flash (EFL) driver
  ([#336](https://github.com/chibios-upstream/chibios/pull/336),
  [#342](https://github.com/chibios-upstream/chibios/pull/342),
  [#343](https://github.com/chibios-upstream/chibios/pull/343),
  [#344](https://github.com/chibios-upstream/chibios/pull/344),
  [#347](https://github.com/chibios-upstream/chibios/pull/347)).
- [XHAL] XHAL port for the TI AM67/J722S MCU-domain Cortex-R5F, the first TI
  port in XHAL: `AM67R5F` startup device, ARMv7-R AM67 sub-port handling the
  VIM interrupt manager, platform in `os/xhal/ports/TI/AM67`, DMTIMERv1 ST,
  UARTv1 SIO, MCSPIv1 SPI and I2Cv1 I2C drivers, the `T3_GEM_O1` board
  (T3 Gemstone O1) and the `RT-XHAL-T3-GEM-O1` demo
  ([#287](https://github.com/chibios-upstream/chibios/pull/287),
  [#289](https://github.com/chibios-upstream/chibios/pull/289),
  [#320](https://github.com/chibios-upstream/chibios/pull/320),
  [#541](https://github.com/chibios-upstream/chibios/pull/541)).
- [XHAL] Plain non-blocking byte queue (`plain_queue_t`, `qObjectInit()`,
  `qResetI()`, `qPutI()`, `qGetI()`, `qReadI()`, `qWriteI()`) in the XHAL
  queues module, now aggregated by the input and output queues; `qSpaceI()`
  is removed
  ([#266](https://github.com/chibios-upstream/chibios/pull/266)).
- [STM32] Double-buffered bulk endpoints in the STM32 USBv1 and USBv2 USB
  drivers (classic and XHAL), enabled by `STM32_USB_USE_DOUBLE_BUFFERING`
  (default `FALSE`) and `ep_buffers = 2` on a unidirectional bulk endpoint, for
  transfers of two or more packets (12-20% more IN throughput)
  ([#431](https://github.com/chibios-upstream/chibios/pull/431)).
- [STM32] USB audio test applications `testhal/STM32/multi/USB_AUDIO` (classic
  HAL) and `testxhal/USB_AUDIO` (XHAL): a full-speed UAC1 device with a
  microphone streaming a 440 Hz tone and a 48 kHz stereo speaker on an adaptive
  isochronous OUT endpoint, played by DAC1 on PA4/PA5. Targets: NUCLEO-H723ZG
  (OTGv1), NUCLEO-G474RE (USBv1) and NUCLEO-H563ZI (USBv2); `testxhal/USB_CDC`
  also gains a NUCLEO-H723ZG target
  ([#402](https://github.com/chibios-upstream/chibios/pull/402),
  [#409](https://github.com/chibios-upstream/chibios/pull/409),
  [#411](https://github.com/chibios-upstream/chibios/pull/411)).
- [STM32] STM32U5F7 embedded flash (EFL) driver in the classic HAL, for the
  4 MiB and the 2 MiB (dual-bank mode required) devices, with bank-swap aware
  page mapping and ICACHE handling around program and erase; other STM32U5
  devices and secure builds are rejected
  ([#405](https://github.com/chibios-upstream/chibios/pull/405)).
- [STM32] STM32U0 ADC support in the classic HAL through the ADCv5 driver. The
  ADC section of the STM32U0 mcuconf template, which carried STM32U5 settings
  and IRQ priorities invalid on the Cortex-M0+, is corrected
  ([#403](https://github.com/chibios-upstream/chibios/pull/403)).
- [STM32] STM32U5 Stop-mode clock retention (classic and XHAL):
  `STM32_CFG_HSI16_STOP_ENABLE` (default `TRUE`, the previous behavior) and
  `STM32_CFG_MSIK_STOP_ENABLE` (default `FALSE`) select whether HSI16 and
  MSIK stay available to autonomous peripherals in Stop 0, 1 and 2
  ([#272](https://github.com/chibios-upstream/chibios/pull/272)).
  With `STM32_CFG_CLOCK_DYNAMIC`, the new `halClockResume()` restores the
  clock configuration after Stop, checking (not rewriting) the retained state
  ([#321](https://github.com/chibios-upstream/chibios/pull/321)).
- [STM32] STM32H533xx support (classic and XHAL): registry, mcuconf and
  xmcuconf templates, linker script and the `ST_NUCLEO64_H533RE` board. The
  STM32H5xx CMSIS device headers are updated to ST version 1.7.0
  ([#299](https://github.com/chibios-upstream/chibios/pull/299)).
- [STM32] STM32U5F7 and STM32U5F9 support (classic and XHAL): clock-tree
  variants, registry entries without the crypto blocks these devices lack,
  STM32U595 mcuconf/xmcuconf template support and the `STM32U5FxxI.ld` and
  `STM32U5FxxJ.ld` linker scripts for the 2 MiB and 4 MiB devices
  ([#267](https://github.com/chibios-upstream/chibios/pull/267)).
- [STM32] SYSTICKv3, an STM32U5 system timer on a Smart Run Domain LPTIM
  (LPTIM1, LPTIM3 or LPTIM4, chosen with `STM32_ST_USE_TIMER`) in the classic
  HAL, selected with `USE_ST_LPTIM=yes` in the makefile; SYSTICKv1 remains the
  default. It supports the tickless mode only, with a 16-bit counter
  ([#233](https://github.com/chibios-upstream/chibios/pull/233)).
- [RP] GPT driver for the RP2350 on TIMER1: `GPTD1` to `GPTD4` on the four
  alarms (`RP_GPT_USE_GPT1` to `RP_GPT_USE_GPT4`), counting at 1 MHz or an
  exact divider of it, with continuous mode kept on the period grid and
  missed periods merged into one event; the system timer stays on TIMER0
  ([#447](https://github.com/chibios-upstream/chibios/pull/447)).
- [SB] FreeRTOS as a sandbox guest: bindings in `os/various/freertos_bindings`
  with the `ARMvx-M-SB` port and a VRQ API, FreeRTOS-Kernel V11.3.1 in
  `ext/FreeRTOS-Kernel-11.3.1.7z`, the `SB-CLIENT-FREERTOS` client and the
  `RT-SB-SWITCHED-XSHELL-FREERTOS-MULTI` host demo. Guests not using the XHAL
  VIO port can use the `os/sb/user/sbuservio.h` VIO wrappers. FreeRTOS and RT
  guests recover the tick periods elapsed while not running from host time
  ([#501](https://github.com/chibios-upstream/chibios/pull/501),
  [#505](https://github.com/chibios-upstream/chibios/pull/505),
  [#508](https://github.com/chibios-upstream/chibios/pull/508),
  [#514](https://github.com/chibios-upstream/chibios/pull/514),
  [#515](https://github.com/chibios-upstream/chibios/pull/515)).
- [SB] SIO-backed POSIX TTY for sandboxes: the `tty_i` terminal interface
  (`os/xhal/include/hal_tty.h`) and its XHAL implementation over SIO in
  `os/xhal/lib/complex/posix_tty-sio` (canonical/noncanonical input, echo,
  flow control), exposed as a VFS character device, with `tcgetattr()`,
  `tcsetattr()`, `sys/termios.h` and `sys/ioctl.h` for sandboxed apps. The
  `RT-SB-DYNAMIC-RAMBOX-MULTI` demo loads `msh` from a ROMFS (`make mkfs`)
  ([#308](https://github.com/chibios-upstream/chibios/pull/308),
  [#309](https://github.com/chibios-upstream/chibios/pull/309),
  [#319](https://github.com/chibios-upstream/chibios/pull/319)).
- [ARMV7R] Cortex-R5 support in the ARMv7-R port (`ARM_CORE_CORTEX_R5`) with
  a generic `ARMCR5` ARMCRx startup device. ARMCRx devices now declare fixed
  `CORTEX_HAS_xxx` core capabilities in `crparams.h`, no longer overridable
  from the build, and `CRT0_VBAR_INIT` is rejected on devices without VBAR
  ([#273](https://github.com/chibios-upstream/chibios/pull/273),
  [#285](https://github.com/chibios-upstream/chibios/pull/285)).
- [STM32] OCTOSPIv3 WSPI driver for STM32U5, built on GPDMA (DMA3v1) rather
  than the OCTOSPIv2 MDMA path: the driver and its OCTOSPI IRQ handlers, the
  OCTOSPIM clock wiring, and the STM32U575/U595 mcuconf templates, with the
  transfer-complete ISR waiting for GPDMA idle before the portable ISR code;
  CR-register options and the U5 OCTOSPI IRQ vectors followed, and a
  duplicate OCTOSPI IRQ registration that broke the U5 build with WSPI
  enabled was removed
  ([#228](https://github.com/chibios-upstream/chibios/pull/228),
  [#253](https://github.com/chibios-upstream/chibios/pull/253),
  [#268](https://github.com/chibios-upstream/chibios/pull/268)).
- [STM32] STM32G0xx embedded flash (EFL) support for 256K and 512K devices
  ([#191](https://github.com/chibios-upstream/chibios/pull/191)), with dual
  bank mode and the STM32G0C1 and STM32G0B0 devices
  ([#516](https://github.com/chibios-upstream/chibios/pull/516)).
- [STM32] FDCAN timestamp counter (`TSCC`) configuration, exposed and
  programmed in configuration mode across classic FDCANv1/FDCANv2 and XHAL
  FDCANv1 ([#237](https://github.com/chibios-upstream/chibios/pull/237)).
- [STM32] FDCANv2 (STM32H7) configurable Message RAM layout: the element
  counts of each area are set for all the instances with
  `STM32_CAN_FDCAN_<area>_NBR` or for one instance with
  `STM32_CAN_FDCAN<n>_<area>_NBR` in `mcuconf.h`; the enabled instances are
  packed in the shared 10 KB Message RAM, the layout is checked at build
  time and the defaults keep the previous allocation
  ([#700](https://github.com/chibios-upstream/chibios/pull/700)).
- [STM32] Configurable oscillator startup timeouts:
  `STM32_CFG_OSCILLATORS_STARTUP_TIME` is the deadline of the oscillators
  started together on STM32C0, G0, G4, H5, U3 and U5 (classic and XHAL),
  defaulting to the previous family value, so a board with a slow HSE can
  raise it ([#271](https://github.com/chibios-upstream/chibios/pull/271)),
  and STM32U5 gained a configurable LSE startup time, independent of the
  shared oscillator startup timeout
  ([#240](https://github.com/chibios-upstream/chibios/pull/240)).
- [STM32] Promoted the generated STM32G4 and STM32U3 clock-tree ports into XHAL
  (previous implementations retained as `_OLD`) and added STM32U5G support
  ([#261](https://github.com/chibios-upstream/chibios/pull/261)).
- [XHAL] XHAL port for the RP2040 and RP2350: ST/PAL, SIO, WDG and DMA services,
  SPI, PWM and ADC drivers, an EFL driver with XIP flash safety, RTC drivers
  with absolute-time alarms, a USB device driver and an I2C driver with
  asynchronous abort, plus RP2350 Hazard3 RISC-V support and a multi-target
  SMP demo console
  ([#199](https://github.com/chibios-upstream/chibios/pull/199),
  [#201](https://github.com/chibios-upstream/chibios/pull/201),
  [#207](https://github.com/chibios-upstream/chibios/pull/207),
  [#208](https://github.com/chibios-upstream/chibios/pull/208),
  [#209](https://github.com/chibios-upstream/chibios/pull/209),
  [#210](https://github.com/chibios-upstream/chibios/pull/210),
  [#211](https://github.com/chibios-upstream/chibios/pull/211),
  [#212](https://github.com/chibios-upstream/chibios/pull/212),
  [#213](https://github.com/chibios-upstream/chibios/pull/213)).
- [RP] RTCv2 driver for the RP2350, built on the POWMAN Always-On timer: a
  millisecond time base, absolute-time alarms with field masking, and a
  hardware validation target
  ([#140](https://github.com/chibios-upstream/chibios/pull/140)).
- [STM32] STM32U0xx embedded flash (EFL) driver
  ([#164](https://github.com/chibios-upstream/chibios/pull/164)).
- [STM32] STM32U5 I2C5 and I2C6 support
  ([#196](https://github.com/chibios-upstream/chibios/pull/196)).
- [RP] RP PIOv1 and DMAv1 API extensions: a state-machine configuration builder
  with pin routing and DMA glue, allocation masks and SM handle access, PIO
  IRQ flag get/clear/force, RP2350 FIFO join modes, a TX-FIFO drain helper,
  `dmaChannelGetCounterX()`, block-level interrupt/callback and GPIO routing,
  runtime state-machine setters and readback, in-place instruction patching
  with synchronized multi-SM enable, and instruction encoders
  ([#138](https://github.com/chibios-upstream/chibios/pull/138),
  [#152](https://github.com/chibios-upstream/chibios/pull/152),
  [#167](https://github.com/chibios-upstream/chibios/pull/167),
  [#168](https://github.com/chibios-upstream/chibios/pull/168),
  [#169](https://github.com/chibios-upstream/chibios/pull/169),
  [#170](https://github.com/chibios-upstream/chibios/pull/170),
  [#222](https://github.com/chibios-upstream/chibios/pull/222),
  [#223](https://github.com/chibios-upstream/chibios/pull/223),
  [#224](https://github.com/chibios-upstream/chibios/pull/224),
  [#225](https://github.com/chibios-upstream/chibios/pull/225)).
- [ARMV6M] Alternate common IRQ dispatcher port for ARMv6-M
  ([#171](https://github.com/chibios-upstream/chibios/pull/171)).
  Every vector the port does not own reaches its conventional handler as
  with `vectors.S`
  ([#563](https://github.com/chibios-upstream/chibios/pull/563)),
  the standard vector table is left out through `ASMXSRC_EXCLUDE`, so the
  startup and port makefiles can be included in any order
  ([#558](https://github.com/chibios-upstream/chibios/pull/558)),
  the dispatcher is assembled in unified syntax and builds with Clang
  ([#559](https://github.com/chibios-upstream/chibios/pull/559)),
  and IAR and RVCT are rejected
  ([#560](https://github.com/chibios-upstream/chibios/pull/560)).
- [RP] RP2350 POWMAN register map added to the CMSIS device header
  ([#147](https://github.com/chibios-upstream/chibios/pull/147)).
- [RT] RT non-releasing thread synchronization
  ([#143](https://github.com/chibios-upstream/chibios/pull/143)) and an
  arbitrary-thread-priority helper
  ([#162](https://github.com/chibios-upstream/chibios/pull/162)).
- [SB] SB explicit sandbox lifecycle
  ([#144](https://github.com/chibios-upstream/chibios/pull/144)), an expanded
  userspace application suite
  ([#153](https://github.com/chibios-upstream/chibios/pull/153)) and shell
  ([#154](https://github.com/chibios-upstream/chibios/pull/154)), and a
  sandbox configuration schema with hardened failed starts
  ([#155](https://github.com/chibios-upstream/chibios/pull/155)).
- [VFS] VFS extended stat metadata support
  ([#151](https://github.com/chibios-upstream/chibios/pull/151)).
- [RP] RP2350 runtime clock switching (`RP_CLOCK_DYNAMIC`, default `FALSE`): real
  `halClockSwitchMode()` support with runtime-validated PLL_SYS
  configurations, flash-timing-safe reclocking with both cores kept executing
  from XIP, dynamic clock point queries and a hardware validation target.
  Optional overclocking behind a second opt-in (`RP_ALLOW_OVERCLOCK`, default
  `FALSE`) with a mandatory explicit flash divider above the rated frequency
  and POWMAN core voltage control up to 1.30 V
  ([#109](https://github.com/chibios-upstream/chibios/pull/109));
  the regulator is unlocked before each voltage change
  ([#357](https://github.com/chibios-upstream/chibios/pull/357)) and
  `RP_CLOCK_DYNAMIC` is rejected at build time on the Hazard3 cores
  ([#361](https://github.com/chibios-upstream/chibios/pull/361)).
- [RP] Hazard3 RISC-V support for RP2350: RT/NIL ports, dual-core SMP, Xh3irq
  interrupt handling, periodic and tickless MTIME support, PMP stack guards,
  startup/HAL integration, demo, and hardware validation target
  ([#90](https://github.com/chibios-upstream/chibios/pull/90)); the
  RP2 port also builds with `CH_CFG_SMP_MODE` disabled
  ([#355](https://github.com/chibios-upstream/chibios/pull/355)).
- [STM32] STM32U5 support extended: EPOD booster clock handling and a generated clock
  tree, the STM32U575ZI-Nucleo144 board and RT-STM32-MULTI demo configuration,
  and the STM32U575xx mcuconf template and updater
  ([#56](https://github.com/chibios-upstream/chibios/pull/56)).
- [STM32] SYSTICKv1 free running mode gained `STM32_ST_FREQUENCY_TOLERANCE`, the
  allowed ST tick deviation in per-mille (default 0 = exact divisor required,
  unchanged behavior), letting devices whose clock tree cannot produce an
  exact multiple (e.g. STM32U0/U3 with MSI feeding the PLL) run without a
  clock-rounding system halt
  ([#17](https://github.com/chibios-upstream/chibios/pull/17)). The STM32U0
  and STM32U3 device configurations set the tolerance to 0.5%
  ([#18](https://github.com/chibios-upstream/chibios/pull/18))
  *(backported to 21.11.6)*.
- [STM32] STM32G4xx: added FSMC RCC macros, IRQ vector definitions and registry
  switch for the FMC-capable devices (G473/G483/G474/G484), in all four G4
  port copies ([#14](https://github.com/chibios-upstream/chibios/pull/14))
  *(backported to 21.11.6)*.
- [BUILD] `ADDITIONAL_OUTFILES` variable in the ARMCMx GCC build rules, included
  makefiles can now add extra generated files to the "all" target (forum bug
  report, [#10](https://github.com/chibios-upstream/chibios/pull/10)).
- [XHAL] Sensors subsystem in XHAL equivalent to EX for the old HAL.
- [HAL] Thread mode for EP0 handling in the USB HAL driver.
- [XHAL] ADC driver in XHAL.
- [XHAL] RTC driver in XHAL, with optional periodic wakeup APIs
  `rtcSetPeriodicWakeup()`/`rtcGetPeriodicWakeup()`, implemented by the
  STM32 RTCv2 (STM32H7 with the legacy RTC, STM32L4R/S) and RTCv3 drivers
  ([#341](https://github.com/chibios-upstream/chibios/pull/341)).
- [SIM] EFL driver for the simulator and a simulator MFS test application.
- [SIM] Simulator support for x86-64 on Posix/Linux.
- [RP] UART driver (LLD) for the RP2040 port.
- [XSHELL] `XSHELL_EXIT_HOOK` in xshell.
- [RT] Dedicated functional safety module in RT.
- [RT] Multicore memory classes modifiers in RT in order to support NUMA
  architectures and non-coherent cache architectures.
- [ARMV7M] MPU initialization settings in the ARMv7-M, ARMv7-M-ALT and ARMv8-M-ML-ALT
  ports, allowing any region to be statically initialized.
- [ARMV7M] Missing context switch hook in the ARMv7-M-ALT and ARMv8-M-ML-ALT ports.
- [VFS] Integration demos for VFS+littlefs/FatFS+XSHELL, now also available on the
  STM32U0 Nucleo-64.
- [ARMV7M] Faster context switch modes in the ARMv7-M and ARMv8-M ports, allowing to
  avoid saving the FP context for threads that do not use the FPU.
- [ARMV8M] New ARMv8-M port aligned with the features of the ARMv7-M port for
  sandboxing, also usable with NIL; the shared `mpu_v8m.h` helpers now
  disable the MPU and encode regions 8 to 15 correctly, and
  `MPU_RBAR_AP_RW_NA` replaces the misnamed `MPU_RBAR_AP_RW_RO`
  ([#325](https://github.com/chibios-upstream/chibios/pull/325)).
- [XSHELL] XShell support for prompt change, multiple commands per line, line editing,
  user definable extra fields, init and execution hooks.
- [VFS] Improved littlefs support: a file system can now be created at arbitrary
  positions in flash.
- [XSHELL] New XShell specific to the new RT, leveraging the thread dispose feature.
- [RT] New RT thread spawning API decoupling the thread stack from the `thread_t`
  structure, as required on NUMA multicore devices. The old "create" API is
  still present and supported.
- [RT] Capability to associate a "dispose" function to threads; the dynamic API
  was modified to use this mechanism.
- [RT] New API `chVTGetCurrentDelta()`; RT virtual timers can now recalculate the
  value of `CH_CFG_ST_TIMEDELTA` at runtime and continue using the
  recalculated value.
- [RT] `waend` field in the RT thread structure for debug convenience.
- [XHAL] Para-virtualized XHAL port for use in sandboxes.
- [SB] VIO subsystem in sandboxes supporting driver para-virtualization, PAL and
  SIO supported so far.
- [RT] RT port for use in virtualized sandboxes.
- [SB] Full virtualization support in sandboxes with a virtual IRQ mechanism.
- [RT] `__CH_OWNEROF()` macro in RT.
- [SB] Posix-flavored shell named "msh" (Mini Shell), able to run sub-apps inside
  the same sandbox, placed statically in flash or loaded dynamically in RAM.
- [SB] Runnable "apps" capability in sandboxes; apps available so far: msh, ls.
- [SB] Ability to load ELF files in sandboxes.
- [SB] Enhanced Posix API for sandboxes leveraging the VFS integration.
- [SB] Sandboxes and VFS integration: each sandbox can see its own VFS instance.
- [RT] `MEM_IS_VALID_FUNCTION()` macro in RT and NIL.
- [RT] `CH_CFG_HARDENING_LEVEL` option in RT, with cumulative levels: object
  integrity checks and clearing on disposal (1), link pair consistency
  checks (2) and validation of fetched pointers before use (3); list and
  virtual timer links are accessed through checked accessors
  ([#297](https://github.com/chibios-upstream/chibios/pull/297),
  [#298](https://github.com/chibios-upstream/chibios/pull/298)).
- [RT] `chXXXDispose()` functions for all objects in RT and NIL.
- [RT] `MEM_NATURAL_ALIGN` macro in RT and NIL.
- [RT] Static initializer for virtual timers in RT.
- [OSLIB] New function `chHeapIntegrityCheck()`.
- [OSLIB] Memory areas/pointers checker functions in OSLIB; the intersection
  checks are symmetric and handle whole-address-space and address-zero
  ranges, and the generic functions stay available with
  `CH_CFG_USE_MEMCHECKS` disabled
  ([#316](https://github.com/chibios-upstream/chibios/pull/316)).
- [STM32] STM32C5xx support, an initial compile-tested port: CMSIS and startup
  integration, the `ST_NUCLEO64_C562RE` board, a demo target, the clock model
  and the configuration generators. STM32U5 clock variants for U595, U599,
  U5A5 and U5A9 and the `ST_NUCLEO144_U5A5ZJ_Q` board
  ([#79](https://github.com/chibios-upstream/chibios/pull/79)), with the
  STM32U5A5 target in `RT-STM32-MULTI` on a type-2 U5 platform using OTGv1
  ([#80](https://github.com/chibios-upstream/chibios/pull/80)).
- [STM32] STM32U5 integrated OTG_HS PHY: power, clock, tuning and shutdown
  sequencing ([#81](https://github.com/chibios-upstream/chibios/pull/81)). The
  OTG2 PHY is selected through registry capabilities, embedded full speed,
  external ULPI or integrated high speed, falling back to
  `BOARD_OTG2_USES_ULPI` when the settings are absent
  ([#83](https://github.com/chibios-upstream/chibios/pull/83)).
- [STM32] STM32U5 dynamic clock switching, `STM32_CFG_CLOCK_DYNAMIC`, with
  the clock tree checked at run time by the generated clock tree code
  ([#57](https://github.com/chibios-upstream/chibios/pull/57)).
- [STM32] STM32U5 ADCv8 driver for ADC1 and ADC2, classic HAL and XHAL
  ([#131](https://github.com/chibios-upstream/chibios/pull/131)).
- [RP] Classic HAL RP2350 platform, and the ADCv1, PWMv1, USBv1 (device),
  EFLv1 and PIOv1 drivers for the RP2040 and RP2350.
- [RP] SMP flash lockout in the RP2040 EFL driver, as on the RP2350:
  `RP_EFL_XIP_SAFETY` selects the strategy and SMP builds require one
  ([#115](https://github.com/chibios-upstream/chibios/pull/115)).
- [RP] The RP2040 and RP2350 demos build their `.uf2` image in the "all"
  target when `picotool` is available
  ([#74](https://github.com/chibios-upstream/chibios/pull/74)).

### Changed

- [RP] GPIOv1, classic HAL and XHAL: level-sensitive PAL events are now
  one-shot. A level cannot be acknowledged, so a level still present
  re-entered the handler before any thread could run; the handler now
  clears the level enables of the lines it serves before dispatching, and
  enabling the event again arms it again. Edge events are unchanged
  ([#777](https://github.com/chibios-upstream/chibios/pull/777)).
- [RP] The ST driver moved from `os/hal/ports/RP/LLD/TIMERv1` to
  `os/hal/ports/RP/LLD/SYSTICKv1`, `TIMERv1` keeps the GPT driver. The
  platform makefiles include both; a makefile that lists the RP drivers
  itself needs `SYSTICKv1/driver.mk` added
  ([#746](https://github.com/chibios-upstream/chibios/pull/746)).
- [EXT] wolfSSL updated from 4.0.0 to 5.9.4, now licensed under the GPLv3.
  The bindings enable TLS 1.3 and the TLS 1.2 extensions current clients
  require, and the `sslconn_*` API moves from `wolfssl_chibios.h` to the new
  `wolfssl_sslconn.h`. The HTTPS demo gets a new certificate, the previous
  one expired in 2019
  ([#704](https://github.com/chibios-upstream/chibios/pull/704)).
- [EXT] lwIP updated from 2.1.2 to 2.2.1. The httpd FatFS, POSIX and VFS
  bindings need `LWIP_HTTPD_FILE_EXTENSION` enabled in `lwipopts.h`, the
  `pextension` field they use is optional in 2.2. With DHCP the offered
  address now goes through address conflict detection, the interface gets
  its address some seconds later; `LWIP_DHCP_DOES_ACD_CHECK` set to 0
  skips the check
  ([#702](https://github.com/chibios-upstream/chibios/pull/702)).
- [EXT] LittleFS updated from 2.10.1 to 2.11.3, same on-disk version and
  API; the `lfs_config.h` bindings get the upstream fix of the byte order
  helpers
  ([#698](https://github.com/chibios-upstream/chibios/pull/698)).
- [EXT] FatFs updated from R0.14b to R0.16 with ChaN's patch-1 and patch-2,
  which fix CVE-2026-6682, CVE-2026-6683 and CVE-2026-6687; the ChibiOS
  extensions are carried over unchanged. The project `ffconf.h` files must
  be updated: `FFCONF_DEF` is 80386, `FF_PATH_DEPTH` and `FF_FS_CRTIME` are
  new and `FF_SYNC_t` is removed. With `FF_FS_REENTRANT` the bindings
  implement `ff_mutex_create()`, `ff_mutex_delete()`, `ff_mutex_take()` and
  `ff_mutex_give()`
  ([#697](https://github.com/chibios-upstream/chibios/pull/697))
  *(backported to 21.11.6, CVE fixes only)*.
- [VFS] LittleFS driver: removing, renaming or replacing by a rename an
  open file, and removing or replacing an open directory, return `EBUSY`
  instead of detaching the open handles and losing their writes
  ([#660](https://github.com/chibios-upstream/chibios/pull/660))
  *(backported to 21.11.6)*.
- [VFS] Newlib and sandbox `stat()`/`fstat()` report the permission bits, a
  link count of 1 and, when the file system provides them, the block size,
  the allocated blocks and the modification time; opened FatFS files report
  the modification time read at open until changed through the node
  ([#658](https://github.com/chibios-upstream/chibios/pull/658)).
- [VFS] `vfsIOClose()` and the Newlib `close()` synchronize a regular file
  before releasing it and return the flush error, the descriptor is closed
  anyway
  ([#656](https://github.com/chibios-upstream/chibios/pull/656)).
- [VFS] FatFS driver: files of 2 GiB or more are rejected by open and
  stat with `EOVERFLOW` instead of reporting negative sizes, directory
  entries saturate the size to `INT32_MAX`, writes stop at `INT32_MAX`
  with `EFBIG`
  ([#655](https://github.com/chibios-upstream/chibios/pull/655)).
- [OOP] `random_stream_i`: `rstmSeek()` takes a signed offset and returns
  the new position or a negative error code, leaving the position unchanged
  on error; new `rstmGetSize()` returns the stream size
  ([#654](https://github.com/chibios-upstream/chibios/pull/654)).
- [VFS] Streams driver: backend seek errors are returned instead of a
  guessed `ENOTSUP`, stat and directory entries report the size of regular
  elements
  ([#654](https://github.com/chibios-upstream/chibios/pull/654)).
- [VFS] FatFS and ROMFS: positions past the end of file are accepted without
  changing the file, reads there return end of file and the next FatFS
  write fills the gap with zeros; a seek past the end no longer extends a
  writable FatFS file or returns `ENOTSUP`
  ([#653](https://github.com/chibios-upstream/chibios/pull/653)).
- [VFS] FatFS driver: opens, removals and renames rejected by `FF_FS_LOCK`
  return `EBUSY` instead of `EACCES`
  ([#648](https://github.com/chibios-upstream/chibios/pull/648)).
- [VFS] Newlib bindings: with `SYSCALL_USE_VFS` the bindings use their own
  VFS I/O context, `newlibVfsInit()` must be called with the root before
  any C library I/O, and the standard descriptors are installed by the
  application; the bindings no longer use `vfs_root`
  ([#632](https://github.com/chibios-upstream/chibios/pull/632)).
- [VFS] Removed the default root `vfs_root` and the functions using it or
  aliasing node methods: `vfsOpen()`, `vfsOpenFile()`,
  `vfsOpenDirectory()`, `vfsStat()`, `vfsUnlink()`, `vfsRename()`,
  `vfsMkdir()`, `vfsRmdir()`, `vfsChangeCurrentDirectory()`,
  `vfsGetCurrentDirectory()`, `vfsClose()`, `vfsGetNodeStat()`,
  `vfsReadDirectoryFirst()`, `vfsReadDirectoryNext()`, `vfsReadFile()`,
  `vfsWriteFile()`, `vfsSetFilePosition()`, `vfsGetFilePosition()` and
  `vfsControlFile()`; use the root, file system and node methods
  (`vfsRootOpen()`, `vfsFSOpenFile()`, `vfsFSStat()`, `vfsNodeClose()`,
  `vfsFileRead()`...) or an I/O context
  ([#632](https://github.com/chibios-upstream/chibios/pull/632)).
- [VFS] Removed the xshell `XSHELL_CMD_FILES_USE_VFS` option, the file
  commands always use the VFS directly
  ([#632](https://github.com/chibios-upstream/chibios/pull/632)).
- [VFS] xshell file commands use the root set in the new `root` field of
  `xshell_manager_config_t`; the old shell file commands use the root set
  with `shellSetFileSystemRoot()`
  ([#632](https://github.com/chibios-upstream/chibios/pull/632)).
- [VFS] File nodes enforce the access mode of their open: writing to a node
  opened read-only, or reading from one opened write-only, returns
  `EBADF`; the file node constructor takes the open flags
  ([#631](https://github.com/chibios-upstream/chibios/pull/631)).
- [VFS] Root and overlay operations take their path buffers from the shared
  pool: each root operation takes a buffer pair for its whole duration and
  roots and overlays no longer contain path buffers. `VFS_CFG_PATHBUFS_NUM`
  now counts buffer pairs. The path prefix moved from the overlay to the
  root: `ovldrvObjectInit()` only takes the overlaid file system,
  `vfsrootObjectInit()` keeps its prefix argument. The current directory of
  a root is allocated from core memory on the first directory change. New
  `vfsRootOpen()` opens a file or a directory through a root, relative paths
  included
  ([#611](https://github.com/chibios-upstream/chibios/pull/611)).
- [BUILD] All the build rules stop with an error listing the clashing files
  when two source files have the same name in different directories, such
  as `imu/driver.c` and `baro/driver.c`. The object files share a flat
  directory: make compiled only one of the two and linked it twice, so the
  link failed far from the cause. Names are compared without the extension,
  so `foo.c` and `foo.S` clash too
  ([#585](https://github.com/chibios-upstream/chibios/pull/585)).
- [TEST] The RT and OSLIB test suites keep all their data in the global
  coherent memory class: the storage of the test threads, which contains
  their `thread_t`, the static objects and buffers of the test sequences
  and the test framework context. On SMP systems with non-coherent caches
  the suites run on a core after the other without cache maintenance in the
  application. `chlib.h` defines `CH_MEM_GLOBAL_COHERENT_DATA` as normal
  DATA for NIL. No change on the current ports
  ([#571](https://github.com/chibios-upstream/chibios/pull/571),
  [#573](https://github.com/chibios-upstream/chibios/pull/573)).
- [ARMV7R] Stacks and working areas are aligned to the cache line and their
  sizes are multiples of it, so they never share a line with other data:
  `PORT_STACK_ALIGN` and `PORT_WORKING_AREA_ALIGN` are the new
  `PORT_CACHE_LINE_SIZE` setting, by default the L1 data cache line of the
  core, 32 bytes on Cortex-R5 and Cortex-R8, and it can be raised for an
  outer cache with larger lines
  ([#570](https://github.com/chibios-upstream/chibios/pull/570)).
  The ARMCRx linker rules align both ends of the banked mode stacks areas
  to `__stacks_align__`, 64 bytes by default and overridable in the linker
  script
  ([#571](https://github.com/chibios-upstream/chibios/pull/571)).
  Working areas can be slightly larger, no code change, and no change with
  stack sizes multiple of 64 bytes, as in the current demos.
- [ARMV7R] The simulator platform is renamed after the simulated core:
  `platforms/simulator` becomes `platforms/sim-r8` and `port_simulator.mk`
  becomes `port_sim-r8.mk`, makefiles including the old file must be
  updated. No code change
  ([#568](https://github.com/chibios-upstream/chibios/pull/568)).
- [OSLIB] For SMP systems with non-coherent caches, the memory core,
  default heap and objects factory descriptors are in the global coherent
  memory class, all cores use them, and the RT idle thread stacks move to
  the private class, their `thread_t` is in the OS instance
  ([#565](https://github.com/chibios-upstream/chibios/pull/565)).
  The core allocator static area, used when `CH_CFG_MEMCORE_SIZE` is not
  zero, is in the global coherent class too, and the core allocator,
  delegates, mailboxes, objects FIFOs, pipes, jobs queues and objects
  caches documentation cover these systems
  ([#566](https://github.com/chibios-upstream/chibios/pull/566),
  [#571](https://github.com/chibios-upstream/chibios/pull/571)).
  No change on the current ports.
- [RP] The RP2040 and RP2350 demo and test configurations set
  `CH_CFG_ST_TIMEDELTA` to 50 instead of 20, 50 microseconds at their 1 MHz
  system tick, except `testrt/VT_STORM`. Their tickless wakeup executes from
  flash through the XIP cache, so whether RT test 6.1 met the 20 microsecond
  window depended on the code layout. Tickless timeouts shorter than 50
  microseconds are now rounded up to 50
  ([#555](https://github.com/chibios-upstream/chibios/pull/555)).
- [STM32] STM32WB and STM32WL use the I2Cv4 driver instead of I2Cv2, with
  one DMA channel per I2C through DMAMUX and the I2C interrupts served by the
  platform. In `mcuconf.h`, `STM32_I2C_I2Cx_RX_DMA_STREAM` and
  `STM32_I2C_I2Cx_TX_DMA_STREAM` are replaced by `STM32_I2C_I2Cx_DMA_CHANNEL`,
  and `STM32_I2C_I2Cx_IRQ_PRIORITY` by `STM32_IRQ_I2Cx_PRIORITY`; the
  `update_mcuconf_stm32wb55xx.sh` and `update_mcuconf_stm32wlxx.sh` updaters
  convert existing files
  ([#550](https://github.com/chibios-upstream/chibios/pull/550)).
- [SB] Sandbox ABI revision, hosts and guests must be rebuilt together, the
  image header carries the ABI version (`hdr_abi`, `SB_ABI_VERSION`) and
  hosts reject images built for another version: the host keeps the VRQ
  status and masks in a 32-byte system block at the top of the sandbox data
  region, guests use it for userspace VRQ critical zones
  (`SB_USER_CFG_FAST_VRQ`, enabled by default, a lock/unlock pair from ~122
  to ~32 cycles on G474, ~24 with the enable inlined by
  `SB_USER_CFG_FAST_VRQ_INLINE`), and VRQ handlers receive the VRQ flags as
  an argument; the `SB_FASTC_VRQ_GCSTS` fastcall and its guest wrappers are
  removed, the Zephyr guest slot overlays exclude the block
  ([#529](https://github.com/chibios-upstream/chibios/pull/529)).
- [NIL] `CH_CFG_USE_MUTEXES`, `CH_CFG_SMP_MODE` and `CH_DBG_STATISTICS`,
  not available in NIL, are checked after `chconf.h` instead of being forced
  to `FALSE` before it, where the assembler modules could still see the
  `chconf.h` value: undefined means `FALSE` and enabling one is now a build
  error. `CH_CFG_SMP_MODE` is added to the NIL configuration template
  ([#519](https://github.com/chibios-upstream/chibios/pull/519)).
- [SB] The guest-side sandbox files (`os/sb/common`, `os/sb/user`, the
  ARMvx-M-SB VRQ entry code and `errcodes.h`) and the FreeRTOS ARMvx-M-SB port
  are relicensed from GPLv3 to the Apache License 2.0, so guests running on
  bare metal or on non-ChibiOS kernels such as FreeRTOS are no longer bound by
  the GPL; license notices only, no code change
  ([#520](https://github.com/chibios-upstream/chibios/pull/520)).
- [RT] The RT8 registry debugger descriptor (`ch_debug`) is redesigned after
  its eight-byte header: 16-bit sizes and offsets, port identification, SMP
  registries, saved core/FPU/MPU contexts and port extensions. Debuggers
  select the layout from the kernel version, RT7 layouts are unchanged
  ([#404](https://github.com/chibios-upstream/chibios/pull/404)).
- [RT] `CH_CFG_IRQ_PROLOGUE_HOOK()` now runs after the ISR statistics, trace
  and state-checker entry code and `CH_CFG_IRQ_EPILOGUE_HOOK()` before the
  matching exit code, so balanced ISR locking inside the hooks agrees with
  the state checker
  ([#293](https://github.com/chibios-upstream/chibios/pull/293)).
- [RT] The Runtime Faults Collection Unit (RFCU) is optional:
  `CH_CFG_USE_RFCU` (default `TRUE`) must be defined in `chconf.h`. When
  `FALSE`, the RFCU API, `CH_CFG_RUNTIME_FAULTS_HOOK` and `chrfcu.c` are left
  out and the virtual timers fall back to debug assertions
  ([#275](https://github.com/chibios-upstream/chibios/pull/275)).
- [XHAL] XHAL drivers no longer serve interrupt events after `drvStop()` has
  started or while no operation is running, so a late event can no longer
  invoke the callback during a stop or overwrite `HAL_DRV_STATE_STOPPING`
  with `READY`. SDC callbacks no longer run with the system lock held, as in
  the other XHAL drivers, and the RP SIO, I2C and USB drivers assert that
  `drvStop()` is called from the core that started them
  ([#461](https://github.com/chibios-upstream/chibios/pull/461),
  [#491](https://github.com/chibios-upstream/chibios/pull/491),
  [#492](https://github.com/chibios-upstream/chibios/pull/492),
  [#493](https://github.com/chibios-upstream/chibios/pull/493),
  [#494](https://github.com/chibios-upstream/chibios/pull/494),
  [#495](https://github.com/chibios-upstream/chibios/pull/495),
  [#496](https://github.com/chibios-upstream/chibios/pull/496),
  [#497](https://github.com/chibios-upstream/chibios/pull/497),
  [#498](https://github.com/chibios-upstream/chibios/pull/498),
  [#499](https://github.com/chibios-upstream/chibios/pull/499),
  [#500](https://github.com/chibios-upstream/chibios/pull/500),
  [#513](https://github.com/chibios-upstream/chibios/pull/513)).
- [XHAL] `drvStop()` on an ADC or SPI driver now aborts a running conversion or
  transfer and releases the waiting thread with `MSG_RESET`, which most low
  level drivers left blocked. The `stop` virtual method of `hal_base_driver`
  is now `stop(void *ip, driver_state_t prevstate)`; overriding driver
  classes must add the parameter
  ([#460](https://github.com/chibios-upstream/chibios/pull/460)).
- [XHAL] STM32 XHAL interrupt priorities are set only by the platform-owned
  `STM32_IRQ_<vector>_PRIORITY` settings; legacy per-driver ones such as
  `STM32_SPI_SPI1_IRQ_PRIORITY` are no longer accepted, so custom `xmcuconf.h`
  files must be regenerated and non-default priorities moved. ADC and WSPI DMA
  interrupts take the priority of their peripheral vector, the STM32H7 WSPI
  vectors that of `STM32_IRQ_MDMA_PRIORITY`
  ([#337](https://github.com/chibios-upstream/chibios/pull/337)).
- [STM32] The Ethernet PHY reset delay `BOARD_PHY_RESET_DELAY`, in core clock
  dependent realtime counter cycles, is replaced by `BOARD_PHY_RESET_DELAY_US`,
  in microseconds, in the classic MACv1/MACv2 and XHAL ETHv2 drivers; defining
  the old name is now a build error. The classic STM32F1, F4, F7 and H7 ports
  start the DWT cycle counter in `hal_lld_init()`, so polled delays in
  `halInit()` no longer hang without a debugger
  ([#443](https://github.com/chibios-upstream/chibios/pull/443)).
- [STM32] STM32 OTGv1 isochronous endpoint support is now compiled only when
  `STM32_USB_USE_ISOCHRONOUS` is `TRUE` (default `FALSE`), as in the USBv1/USBv2
  drivers (classic and XHAL): applications using isochronous endpoints on an OTG
  controller must enable it, otherwise such an endpoint is left inactive
  ([#425](https://github.com/chibios-upstream/chibios/pull/425)).
- [STM32] The bit rate switch field of the STM32 FDCAN `CANTxFrame` is renamed
  from `BPS` to `BRS` (classic FDCANv1 and FDCANv2, XHAL FDCANv1); the frame
  layout is unchanged, applications using `.BPS` must be updated
  ([#300](https://github.com/chibios-upstream/chibios/pull/300)).
- [SB] The sandbox ABI is defined in `os/sb/common/sbsysc.h`, usable from C
  and assembler: guests use its `SB_FASTC_xxx`/`SB_SYSC_xxx` codes and the
  host fastcall and syscall tables are built from them, replacing the
  per-number `SB_SVCnnn_HANDLER` definitions. It also exports the VIO return
  codes, VRQ flags, I2C errors and UART events. The XHAL VIO port uses the
  `sbuservio.h` wrappers, whose prefixes do not collide with the XHAL API
  ([#504](https://github.com/chibios-upstream/chibios/pull/504),
  [#510](https://github.com/chibios-upstream/chibios/pull/510)).
- [VFS] VFS file nodes no longer implement `random_stream_i`:
  `vfsGetFileStream()` and the `getstream` method are replaced by file control
  operations, `vfsControlFile()` and the `vfsFileControl()` method. Streams
  driver tables are written with the `DRV_STREAMS_ELEMENT_xxx()` initializers
  ([#308](https://github.com/chibios-upstream/chibios/pull/308)).
- [ARM] The generic ARM port (`os/common/ports/ARM`) is limited to ARM7 and
  ARM9: the Cortex-A5/A7/A8/A9 core selectors are removed, and
  `PORT_SUPPORTS_RT` is now `FALSE`, the realtime counter always read zero on
  ARM7/ARM9
  ([#280](https://github.com/chibios-upstream/chibios/pull/280)).
- [RT] Removed the optional `PORT_SYSTEM_STATE_ACQUIRE()`/`_RELEASE()` startup
  hooks (the only merged implementation was Hazard3's)
  ([#244](https://github.com/chibios-upstream/chibios/pull/244)).
- [XHAL] XHAL no longer depends on OSAL
  ([#156](https://github.com/chibios-upstream/chibios/pull/156)); a redundant
  MMC SPI module switch was removed
  ([#157](https://github.com/chibios-upstream/chibios/pull/157)).
- [STM32] STM32 RTC clock validation hardened
  ([#197](https://github.com/chibios-upstream/chibios/pull/197)).
- [RP] RP2350 EFL interrupt masking made architecture-neutral (Arm and RISC-V)
  ([#139](https://github.com/chibios-upstream/chibios/pull/139)); on RISC-V,
  `RP_EFL_XIP_SAFETY_LOCKOUT` is rejected at build time instead of linking
  no-op hooks ([#356](https://github.com/chibios-upstream/chibios/pull/356)).
- [SB] SB sandbox VFS root is now optional and explicitly externally owned.
  `sbSetFileSystem()` is renamed `sbSetRoot()` and a matching `sbGetRoot()`
  accessor is added. A `NULL` root is allowed, leaving the sandbox without a
  path namespace while operations on registered file descriptors remain
  available. Enabling the SB VFS support now requires
  `VFS_CFG_ENABLE_DRV_ROOT == TRUE`
  ([#91](https://github.com/chibios-upstream/chibios/pull/91)).
- [SB] Coding-style cleanup (whitespace, spacing and comment formatting), no
  functional change: HAL sources
  ([#20](https://github.com/chibios-upstream/chibios/pull/20)), XHAL
  hand-written sources
  ([#22](https://github.com/chibios-upstream/chibios/pull/22)), VFS sources
  ([#23](https://github.com/chibios-upstream/chibios/pull/23)), XHAL OOP
  driver code generator and regenerated sources
  ([#24](https://github.com/chibios-upstream/chibios/pull/24)), SB sources
  ([#26](https://github.com/chibios-upstream/chibios/pull/26)), os/common
  sources ([#27](https://github.com/chibios-upstream/chibios/pull/27)),
  os/various sources
  ([#29](https://github.com/chibios-upstream/chibios/pull/29)) and os/hal/lib
  sources ([#30](https://github.com/chibios-upstream/chibios/pull/30))
  *(backported to 21.11.6, #20, #27, #29 and #30 only)*.
- [BUILD] `tools/style/stylecheck.py` no longer reports two false positives:
  `#endif /* defined(X) */` guard comments and operators/commas inside string
  literals; strictly more permissive
  ([#28](https://github.com/chibios-upstream/chibios/pull/28))
  *(backported to 21.11.6)*.
- [OSLIB] Memory areas functions in OSLIB addressed for portability.
- [NIL] Implemented a better `chThdSleepUntil()` in NIL using the same logic used
  in the RT implementation.
- [RT] Function `chSftIntegrityCheckI()` rewritten to be much more efficient in
  performing lists integrity checks.
- [RT] Function `chSysIntegrityCheckI()` moved into the new RT functional safety
  module and renamed to `chSftIntegrityCheckI()`.
- [ARMV7M] Improved interrupts processing in the ARMv7-M-ALT and ARMv8-M-ML-ALT ports,
  saving a few cycles on the context switch code path.
- [RT] Recursive locks in RT and NIL made optional, only enabled if the underlying
  port supports the capability.
- [OSLIB] OSLIB release methods now return the value of the reference counter.
- [SB] SB configuration option names changed to be prefixed with `SB_CFG_`.
- [RT] Function `chCoreGetStatusX()` changed to return a memory region object
  instead of a simple size.
- [OSLIB] RT and NIL upgraded to support the enhanced OSLIB.
- [VFS] The VFS abstraction is split into the `vfs_fs_c` file system interface
  and the `vfs_root_c` process context: file systems and non-root overlays
  accept normalized absolute paths only, the current directory and relative
  paths are handled by the root. Roots are optional,
  `VFS_CFG_ENABLE_DRV_ROOT`, and require the overlay driver
  ([#89](https://github.com/chibios-upstream/chibios/pull/89)).
- [RT] Port interface: the `PORT_SETUP_CONTEXT()` macro is replaced in all
  ports by the inline function `port_setup_context()`, taking a pointer to the
  port context instead of the thread, and `port_setup_context_base()` is a new
  mandatory port function for already running execution flows such as the boot
  threads. Out-of-tree ports must provide both
  ([#33](https://github.com/chibios-upstream/chibios/pull/33)).
- [RP] The RP2040, RP2350 and RP2350 RISC-V startup makefiles default to 0x400
  bytes for both the exceptions and the process stacks, previously 0x800 and
  0x800 on ARM, 0x400 and 0x800 on Hazard3. Projects relying on the larger
  defaults must set `USE_EXCEPTIONS_STACKSIZE` and `USE_PROCESS_STACKSIZE`
  ([#95](https://github.com/chibios-upstream/chibios/pull/95)).

### Fixed

- [STM32] TIMv1 on the C5, H5, U3 and U5: the timer register structure used
  the older layout, while these timers have `CCR5`, `CCR6` and `CCMR3` at
  0x48 to 0x50 and `DCR` and `DMAR` at 0x3DC and 0x3E0, as on the G4. PWM
  channels 5 and 6 did not work, their setup wrote `ECR`, `TISEL` and
  `DTR2` instead, and an application write to `DCR` or `DMAR`, as for burst
  DMA, went to `CCR5` or `CCR6`. These families now use the G4 layout
  ([#904](https://github.com/chibios-upstream/chibios/pull/904))
  *(backported to 21.11.6)*.
- [STM32] STM32H5: the TIM12, TIM13 and TIM14 handlers and the I2C4 event
  and error handlers were bound to vectors six entries below their
  interrupts. The first interrupt of these peripherals ended in the
  unhandled exception handler, or, for TIM12 with I2C4 also enabled, in the
  I2C4 error handler. This affects the H562, H563, H573 and H5F5, and the
  H533 for TIM12
  ([#905](https://github.com/chibios-upstream/chibios/pull/905))
  *(backported to 21.11.6)*.
- [RT] Test suite: the time checks of cases 9.3, 9.4, 10.4, 10.5, 10.6 and
  10.8 took their start time before the sleeping thread armed its sleep, or
  read the end time only after other operations, and could fail on slow
  debug builds although the event arrived in time. The times are now taken
  next to the events they measure. A failed assertion in cases 9.2, 9.4, 9.5,
  10.3 to 10.6 or 10.8 left a sender queued, listeners registered or a
  thread unjoined, so the suite hung or halted in the next teardown or
  case. The teardowns now release, unregister and join them
  ([#888](https://github.com/chibios-upstream/chibios/pull/888)).
- [STM32] USARTv1, USARTv2 and USARTv3 UART drivers: the 16-bit DMA transfer
  size used for 9 data bits without parity was set only when the driver
  started from `UART_STOP` and never cleared. After a start with 9 data
  bits, a stop and a start with 8 data bits, a receive of n frames wrote 2n
  bytes into an n-byte buffer and a send transmitted every other byte; a
  restart of a ready driver with a new configuration kept the old size. The
  size is now set from the configuration on every start
  ([#885](https://github.com/chibios-upstream/chibios/pull/885))
  *(backported to 21.11.6)*.
- [HAL] Serial over USB: without `SERIAL_USB_RX_PACKET_MODE`, the data
  received before a USB suspend into a buffer not yet full was lost, the
  receive restarted by `sduWakeupHookI()` since
  [#180](https://github.com/chibios-upstream/chibios/pull/180) overwrote it.
  `sduSuspendHookI()` now posts the data already received
  ([#871](https://github.com/chibios-upstream/chibios/pull/871)).
  `usbStop()` released the endpoints but left their transmitting and
  receiving masks set, so `sduSuspendHookI()` called after a stop, or on a
  suspend after a restart before the first bus reset, read the state of a
  released endpoint through a NULL pointer. The masks are now cleared with
  the endpoints
  ([#878](https://github.com/chibios-upstream/chibios/pull/878))
  *(backported to 21.11.6)*.
- [RP] DMAv1 (classic and XHAL): under SMP, a channel stopped and restarted
  from one core while the other core was serving its previous event could be
  disabled right after the restart, the new transfer then never completed
  ("still busy" assertion in checked builds). The event is now acknowledged
  and the channel disabled in a single critical section
  ([#860](https://github.com/chibios-upstream/chibios/pull/860)).
- [STM32] USBv1 and USBv2 (classic and XHAL): on a bus suspend the
  single-buffered endpoints stayed armed, so after the resume a packet could
  be written into a buffer already returned to the application, or a packet
  of an aborted transfer could be sent. The endpoints are now put in NAK
  state before the suspend is notified
  ([#856](https://github.com/chibios-upstream/chibios/pull/856))
  *(backported to 21.11.6)*.
- [HAL] DAC: a conversion started from the error callback lost its
  conversion group, the output kept running without further callbacks.
  Without an error callback the driver stayed in the `DAC_ACTIVE` state
  after an error: `dacSynchronize()` never returned and a new conversion
  could not be started
  ([#854](https://github.com/chibios-upstream/chibios/pull/854))
  *(backported to 21.11.6)*.
- [HAL] USB: calling `usbStart()` on a driver already started cleared the
  endpoint table without initializing endpoint zero again, the next endpoint
  zero transfer then used a `NULL` configuration. A restart now only
  replaces the driver configuration
  ([#843](https://github.com/chibios-upstream/chibios/pull/843))
  *(backported to 21.11.6)*.
- [HAL] Serial over USB output could stop after a USB suspend/wakeup cycle
  if full buffers were queued, and with the queue full the writing threads
  stayed blocked. `sduWakeupHookI()` now restarts the transmission too, see
  the input fix in [#180](https://github.com/chibios-upstream/chibios/pull/180)
  ([#836](https://github.com/chibios-upstream/chibios/pull/836))
  *(backported to 21.11.6)*.
- [HAL] MMC over SPI: the result of `spiStart()` was ignored, so after a
  failed start the driver used a stopped SPI (state assertion in checked
  builds). The operations now return `HAL_FAILED`, and `mmcErase()` starts
  the SPI as the other operations do
  ([#835](https://github.com/chibios-upstream/chibios/pull/835))
  *(backported to 21.11.6)*.
- [RT] With SMP and assertions enabled, a core could halt on "priority order
  violation" when it left a critical section after the other core had readied
  one of its threads and before serving the reschedule notification. The
  check now accepts a pending notification
  ([#831](https://github.com/chibios-upstream/chibios/pull/831)).
- [RP] UARTv1 SIO driver: `sioSynchronizeTXEnd()` could wait forever, the
  UART has no interrupt for the end of the transmission. With the RT kernel
  it is now detected by the TX interrupt and by a virtual timer. Some baud
  rates were programmed with an out-of-range fractional divider, and a zero
  or out-of-range rate was not refused
  ([#100](https://github.com/chibios-upstream/chibios/pull/100)).
  The FIFO thresholds and the DMA settings of the configuration, `UARTIFLS`
  and `UARTDMACR`, were not written to the UART, and the RP2040 definitions
  of the `UARTIFLS` fields were wrong
  ([#38](https://github.com/chibios-upstream/chibios/pull/38)).
  The driver belongs to the core that started it: under SMP, stopping or
  reconfiguring it from the other core, or writing with the timer in use, is
  now caught by an assertion
  ([#827](https://github.com/chibios-upstream/chibios/pull/827)).
- [RP] GPIOv1: under RT SMP, disabling a PAL line event from one core while
  the other core's handler was serving it could call the old callback with a
  NULL parameter, or call a NULL callback. The handler now reads a line's
  callback and parameter together, under the system lock
  ([#818](https://github.com/chibios-upstream/chibios/pull/818)).
- [STM32] I2Cv4: `i2cStop()` right after a master transfer could cut short
  the STOP condition still being generated on the bus. The driver now waits,
  with a bound, for the bus to go idle before disabling the peripheral
  ([#805](https://github.com/chibios-upstream/chibios/pull/805))
  *(backported to 21.11.6)*.
- [STM32] STM32 FDCANv1 (G4, H5, U3, U5, C5): stopping one controller
  stopped the FDCAN clock shared with the running ones, which then neither
  sent nor received. The clock is now reference-counted, and `canStart()`
  returns configuration errors and handshake timeouts instead of reporting
  a start that did not happen
  ([#807](https://github.com/chibios-upstream/chibios/pull/807))
  *(backported to 21.11.6)*.
- [OOP] The headers of generated classes did not compile as C++: their
  inline constructors assigned the `void *` returned by the object
  initializer without a cast. This affected the OOP memory and null
  streams, the classic HAL xSNOR devices and the VFS drivers
  ([#789](https://github.com/chibios-upstream/chibios/pull/789)).
- [RP] RTCv1: an alarm interrupt still pending when the alarm was changed
  acted on the new settings and disabled a newly set one-shot alarm, and
  on the RP2040 the interrupt line, still asserted after the match, called
  the callback several times for one alarm. The pending interrupt is now
  cleared before an alarm is enabled, disabling an alarm waits for the
  line to clear, and the handler tests the alarm flag under the system lock,
  which also covers an alarm changed from the other core. An out-of-range
  date or time passed to `rtcSetTime()` is caught by a debug check
  ([#772](https://github.com/chibios-upstream/chibios/pull/772),
  [#833](https://github.com/chibios-upstream/chibios/pull/833)).
- [RP] SPIv1: a transfer started from the end callback could be hit by
  the still pending TX DMA completion of the previous transfer, and then
  never completed ("still busy" assertion in checked builds). The pending
  TX completion is now discarded before the transfer ends and before the
  channels are armed again
  ([#771](https://github.com/chibios-upstream/chibios/pull/771)).
  Under SMP, stopping the driver from the other core could run the end
  callback on a stopped driver, or hang the core serving the DMA interrupts
  when the stop released the last DMA channel. The driver belongs to the
  core that started it, stopping or reconfiguring it from the other core is
  now caught by an assertion
  ([#868](https://github.com/chibios-upstream/chibios/pull/868)).
- [RP] UARTv1 SIO driver: interrupt sources were enabled by an unlocked
  read-modify-write of `UARTIMSC` and the handler wrote back a copy taken
  at its entry, so an enable made in between, by a preempting thread or
  by the other core, was lost and a thread waiting on that event with an
  infinite timeout was never woken. The register is now updated through
  its atomic SET and CLR aliases
  ([#769](https://github.com/chibios-upstream/chibios/pull/769)).
- [RP] The interrupt priority settings of the PAL, RTC, ST, USB and PWM
  drivers were not checked: a value that is not a valid kernel priority
  built without errors, although the handlers call the kernel. They are
  now checked at compile time, as in the other RP drivers
  ([#767](https://github.com/chibios-upstream/chibios/pull/767)).
- [RP] With a periodic system tick (`CH_CFG_ST_TIMEDELTA` set to 0) the
  system timer was never started and the kernel had no tick: the classic
  HAL bound it in free-running mode only. The RP2 SMP ports now also start
  the timer of core 1 in periodic mode
  ([#765](https://github.com/chibios-upstream/chibios/pull/765)).
- [HAL] Crypto: `cryEncryptAES_ECB()`, `cryDecryptAES_ECB()`,
  `cryEncryptAES_CBC()`, `cryDecryptAES_CBC()` and the DES ECB and CBC
  functions checked that the size is a whole number of blocks only with
  the debug checks; with the checks off the STM32 CRYPv1 driver waited
  forever for the incomplete last block. Such a size now returns
  `CRY_ERR_OP_FAILURE` in every build
  ([#759](https://github.com/chibios-upstream/chibios/pull/759)).
- [STM32] CRYPv1: a second AES operation in the same direction hung, the
  driver skipped the key and unit set-up when the cached key type matched.
  The unit is now set up for every operation, and `cryStop()` clears the
  key registers and the driver's copy of the key
  ([#759](https://github.com/chibios-upstream/chibios/pull/759)).
- [HAL] UART: `uartSendTimeout()`, `uartSendFullTimeout()` and
  `uartReceiveTimeout()` could report one frame more than requested when
  the operation completed after the timeout or a receive error had woken
  the thread
  ([#759](https://github.com/chibios-upstream/chibios/pull/759)).
- [OSLIB] `chFactoryCreateObjectsFIFO()` with a zero object size was
  rejected only by the debug checks; with the checks off, loading the pool
  wrote past the allocated block. It now returns `NULL`
  ([#759](https://github.com/chibios-upstream/chibios/pull/759)).
- [STM32] RNGv1: `trngGenerate()` with a zero size kept writing past the
  buffer, a zero size now generates nothing
  ([#757](https://github.com/chibios-upstream/chibios/pull/757)).
- [EXT] wolfSSL bindings: received data was kept in a buffer shared by all
  connections, and the netconn leaked when a handshake failed
  ([#704](https://github.com/chibios-upstream/chibios/pull/704)).
- [HAL] STM32 MACv2 and FDCANv2: the units are no longer reset before
  their clocks are enabled; on the dual-core STM32H7 devices the system
  halted in `halInit()` with "peripherals not allocated" when the debug
  asserts were enabled
  ([#701](https://github.com/chibios-upstream/chibios/pull/701))
  *(backported to 21.11.6)*.
- [HAL] `chscanf()`: plain `char` arguments of the `<ctype.h>` functions are
  cast to `unsigned char`, and `STM_RESET` is no longer passed to `isspace()`
  and `tolower()`: on signed-char targets these read outside the
  classification table, and a whitespace skipping loop could spin. The OOP
  `oop_chscanf.c` float parsing also compiles again
  ([#690](https://github.com/chibios-upstream/chibios/pull/690))
  *(backported to 21.11.6)*.
- [BUILD] The build rules searched every prerequisite in the source paths: a
  project compiling a file from a directory holding another build, like the
  NIL alternate port fixtures, resolved its `.dep` and `build` directories to
  the other ones and failed. Only source files are searched now
  ([#689](https://github.com/chibios-upstream/chibios/pull/689)).
- [HAL] Ten legacy board files called `chSysLockFromIsr()` and
  `chSysUnlockFromIsr()`, which no longer exist; `OLIMEX_LPC_P2148/buzzer.c`
  is updated to the current kernel API
  ([#677](https://github.com/chibios-upstream/chibios/pull/677)).
- [STM32] STM32H5: the TIM1 update vector number is named
  `STM32_TIM1_UP_NUMBER`, as expected by the TIM drivers, so PWM, ICU and GPT
  on TIM1 build ([#664](https://github.com/chibios-upstream/chibios/pull/664))
  *(backported to 21.11.6)*.
- [VFS] The ChibiFS skeleton methods returned success without setting the
  returned node, they now return `ENOSYS`; the `vfsconf.h` overlay setting
  tested `DRV_CFG_OVERLAY_NODES_NUM` but defined
  `DRV_CFG_OVERLAY_DIR_NODES_NUM`, so overriding it caused a redefinition
  ([#604](https://github.com/chibios-upstream/chibios/pull/604)).
- [VFS] LittleFS driver: independent writable opens of the same file were
  accepted and the data of one writer was lost; an open conflicting with a
  writer, or a writable open of an open file, now returns `EBUSY`
  ([#648](https://github.com/chibios-upstream/chibios/pull/648))
  *(backported to 21.11.6)*.
- [VFS] Root: renaming the current directory or one of its ancestors, or
  removing the current directory, left a stale current directory; through
  the root these operations now return `EBUSY`
  ([#646](https://github.com/chibios-upstream/chibios/pull/646))
  *(backported to 21.11.6)*.
- [VFS] FatFS driver: a write on a full volume returned 0 instead of
  `ENOSPC`, `mkdir()` on a full volume and `rmdir()` of a non-empty
  directory returned `EACCES` instead of `ENOSPC` and `ENOTEMPTY`
  ([#643](https://github.com/chibios-upstream/chibios/pull/643))
  *(backported to 21.11.6)*.
- [VFS] Newlib bindings: `lseek()` did nothing and returned 0, `isatty()`
  reported every descriptor as a terminal, `fstat()` rejected directories
  and reported no size, and a full descriptor table was detected only
  after opening the file
  ([#632](https://github.com/chibios-upstream/chibios/pull/632)).
- [VFS] Old shell `cat` read `sizeof (int)` bytes per call
  ([#632](https://github.com/chibios-upstream/chibios/pull/632)).
- [VFS] POSIX open and file semantics across drivers: FatFS append without
  `O_CREAT` was rejected and append writes after a seek did not go to the
  end of file, invalid flag combinations were accepted or ignored, seeks
  could produce negative or overflowing positions, unlink and rmdir did not
  check the node type, LittleFS reported `EBADF` as `ENOENT` and its
  not-empty, invalid, no-space, too-big and corruption errors as a generic
  inner error
  ([#631](https://github.com/chibios-upstream/chibios/pull/631)).
- [HAL] STM32 USARTv1, USARTv2 and USARTv3 serial drivers: data written
  from an interrupt with a higher priority than the USART's while the USART
  interrupt was being served could stay in the output queue until a later
  write, the `CR1` bits set by its notification were overwritten
  ([#626](https://github.com/chibios-upstream/chibios/pull/626))
  *(backported to 21.11.6)*.
- [HAL] STM32 USARTv2 and USARTv3 serial drivers: when a byte was received
  in the same interrupt in which the transmission completed, the end of
  transmission was missed, `CHN_TRANSMISSION_END` was not raised and
  `TCIE` stayed set with no further interrupt to clear it
  ([#622](https://github.com/chibios-upstream/chibios/pull/622))
  *(backported to 21.11.6)*.
- [VFS] Newlib bindings: closing a descriptor while another thread was using
  it could release the node during that operation, and descriptor numbers
  were looked up without protection; descriptors now own their node
  reference, the table is updated in critical sections and operations keep
  their node referenced
  ([#613](https://github.com/chibios-upstream/chibios/pull/613)).
- [VFS] Two threads using the same root or overlay, or roots sharing an
  overlay, could overwrite each other's paths: roots and overlays kept their
  path buffers in the object (issue #597)
  ([#611](https://github.com/chibios-upstream/chibios/pull/611)).
- [VFS] With a `VFS_CFG_PATHLEN_MAX` value giving buffers that are not a
  multiple of the pointer size, 128 for example, the shared path buffers were
  misaligned: with checks enabled the system halted in `vfsInit()`, without
  checks the pool used misaligned pointers
  ([#609](https://github.com/chibios-upstream/chibios/pull/609))
  *(backported to 21.11.6)*.
- [BUILD] The ARM build rules, also used by ARMCRx, built the ARM mode C++
  objects from the Thumb source list and listed the Thumb C objects twice:
  in ARM mode C++ sources were silently left out of the build, and with
  `USE_THUMB=yes` the link failed with multiple definitions. No change for
  the current projects, which build in ARM mode without C++
  ([#587](https://github.com/chibios-upstream/chibios/pull/587)).
- [HAL] AVR ATmega SYSTICKv1: the driver did not build on the ATmega8, 16,
  32, 64, 162 and 8515, periodic mode now uses Timer 2 on the ATmega8. The
  ATmega64 Timer 0 ticked 2, 4 or 8 times too fast at CLK/64, CLK/256 and
  CLK/1024, and on the devices sharing `TIMSK` between the timers, such as
  the ATmega128, both tick modes cleared the interrupt enables of the other
  timers
  ([#615](https://github.com/chibios-upstream/chibios/pull/615))
  *(backported to 21.11.6)*.
- [HAL] AVR ATmega GPIOv2: a stray character in the PCINT4 pin-state
  declaration broke the build of configurations with `AVR_GPIO_USE_PCINT4`
  enabled (ATmega324PB)
  ([#579](https://github.com/chibios-upstream/chibios/pull/579)).
- [AVR] RT and NIL did not assemble on the devices without `CALL` (avr2,
  avr25 and avr4 cores, such as the ATmega8, ATmega88 and ATmega8515): the
  thread start now calls `chThdExit()` with `RCALL` there
  ([#614](https://github.com/chibios-upstream/chibios/pull/614))
  *(backported to 21.11.6)*.
- [ARM] THUMB mode (`USE_THUMB = yes`) of the ARM7 port did not link since
  18.2.0: the port lost its THUMB entry points and, since 19.1.1, the
  startup its pure THUMB calls, while `chcore.h` still used them. Both are
  restored from 17.6.4; pure ARM builds are unchanged. THUMB builds also
  need [#587](https://github.com/chibios-upstream/chibios/pull/587)
  ([#588](https://github.com/chibios-upstream/chibios/pull/588)).
- [ARMV7R] The IRQ return did not clear the local exclusive monitor, which
  ARMv7-R requires after a context switch. Code using LDREX/STREX with
  IRQs enabled, such as the C11 and GCC atomics, could see a Store-Exclusive
  succeed after an interrupt although the monitor had been armed by other
  code, or the location written by a plain store, in between. Both IRQ
  returns now execute CLREX
  ([#575](https://github.com/chibios-upstream/chibios/pull/575)).
- [BUILD] The ARMCRx, ARMCMx (GCC and LLVM) and RISC-V Hazard3 build rules
  passed the makefile `--defsym` options after the linker script, so a
  script assignment with a `DEFINED()` default ignored them: the layout
  used the default while the symbol took the makefile value. The ARMCRx
  `USE_*_STACKSIZE` settings and the RP2350 RISC-V core 1 stack sizes were
  affected. The makefile options now come before the script and take
  precedence. No change in the current demos, which pass the script
  defaults or nothing
  ([#574](https://github.com/chibios-upstream/chibios/pull/574)).
- [ARMV7M] On the Cortex-M7 the ARMv7-M and ARMv7-M-ALT ports enabled the
  MPU, for `PORT_MPU_INITIALIZE`, the guard pages or the switched regions,
  with the data cache already enabled by the startup code and without
  cache maintenance: memory made non-cacheable by a region after the
  startup used it through the cache could keep dirty lines, which
  overwrote it when evicted. The data cache is now cleaned and invalidated
  after the MPU is enabled. No change on cores without data cache
  ([#572](https://github.com/chibios-upstream/chibios/pull/572)).
- [ARMV7R] With `CORTEX_USE_FPU` enabled, the IRQ entry saved only the
  integer registers, so an interrupt handler using the FPU, or compiled
  code using the FPU registers for integer data, corrupted the FPU state
  of the interrupted thread. The IRQ entry now saves d0-d7 and FPSCR, also
  in the thread frame when the interrupt exits through a context switch,
  and the context switch saves only d8-d15 and FPSCR. The IRQ stack usage
  grows by 72 bytes. RT-ARMCR8-GENERIC runs a test of the FPU registers
  across interrupts in FPU builds. No change without the FPU
  ([#569](https://github.com/chibios-upstream/chibios/pull/569)).
- [ARMV7R] The simulator platform IRQ dispatcher did not declare the ISR to
  the kernel, so with `CH_DBG_SYSTEM_STATE_CHECK` enabled the first system
  tick halted with "SV#6" in RT-ARMCR8-GENERIC. The dispatch is now
  bracketed by `CH_IRQ_PROLOGUE()` and `CH_IRQ_EPILOGUE()` like on the AM67
  platform. No change in the default configuration
  ([#568](https://github.com/chibios-upstream/chibios/pull/568)).
- [STM32] STM32H7A3/H7B3/H7B0 (classic and XHAL): the APB3 and APB4 clocks
  were named `STM32_CDPCLK` and `STM32_SRDPCLK` while the clock tree used
  `STM32_PCLK4` for LPTIM2-5, LPUART1, SPI6, I2C4 and DFSDM2, so builds using
  one of those peripherals on its default bus clock failed to compile, the
  `RT-STM32-MULTI` H7A3 demo among them. The clocks are now `STM32_PCLK3` and
  `STM32_PCLK4`, as on the other STM32H7 devices, and the APB3 frequency
  check is enabled
  ([#553](https://github.com/chibios-upstream/chibios/pull/553))
  *(backported to 21.11.6)*.
- [STM32] STM32H7 (classic and XHAL): with LSE selected as the USART2-8 clock
  source, UART5 had no clock defined and its baud rate was computed from
  PCLK1
  ([#553](https://github.com/chibios-upstream/chibios/pull/553))
  *(backported to 21.11.6)*.
- [SB] A sandbox executing an SVC with an invalid stack pointer was not
  terminated: the SVC left pending by the failed exception stacking was taken
  on the fault exit frame and resumed the sandbox with the kernel lock held,
  debug hosts halted with `SV#4`; the pending SVC is now discarded
  ([#535](https://github.com/chibios-upstream/chibios/pull/535))
  *(backported to 21.11.6)*.
- [SB] The sandbox cleanup stopped the VIO UART units while data accepted by
  the TX FIFO was still being transmitted, the last characters written by a
  sandbox before exiting were lost or truncated; the cleanup now waits for
  the end of the transmission, for at most 100 ms per unit
  ([#534](https://github.com/chibios-upstream/chibios/pull/534)).
- [RP] Test 6 of the RP2040 and RP2350 `PIO-VALIDATION` tests (the RP2350 one
  also built as `PIO-VALIDATION-RISCV`) waited for the end of its DMA stream on
  the sticky `TXSTALL` flag, already set by the stall before the DMA started,
  and stopped the state machine while the last word was still being shifted
  out (63 of 64 words on the pin) while still reporting a pass; the flag is
  now cleared once the FIFO is being fed
  ([#531](https://github.com/chibios-upstream/chibios/pull/531)).
- [RT] The tickless timer boundary test cases 3.4 and 3.5 of the RT test
  suite failed on applications with other armed virtual timers, such as the
  `RT-STM32-XSHELL` LED blinker; the cases now use the list coordinate of
  their timers and skip the head saturation step when other timers are
  armed ([#530](https://github.com/chibios-upstream/chibios/pull/530)).
- [STM32] The instruction cache was never enabled on STM32H5 (classic and
  XHAL), STM32U5 (classic and XHAL, a regression from the previous U5 port,
  which enabled it) and STM32C5: the ports did not call `icache_init()`, so
  the code executed from flash with the full wait states; the cache is now
  enabled at clock initialization, and the XHAL H5 xmcuconf templates default
  to the 2-way mode instead of the direct-mapped one
  ([#527](https://github.com/chibios-upstream/chibios/pull/527))
  *(backported to 21.11.6)*.
- [SB] The RT/NIL `ARMvx-M-SB` sandbox port did not save FPSCR in the thread
  context of FPU builds, threads switched voluntarily could see the FPU
  rounding modes and flags of other threads; FPSCR is now saved as in the
  `ARMv7-M` port
  ([#526](https://github.com/chibios-upstream/chibios/pull/526)).
- [RT] RT tracing: a halt on a secondary SMP core could write a halt record
  through the trace buffer pointer of a not yet initialized instance; trace
  readiness is now tracked per instance. `CH_DBG_TRACE_BUFFER_SIZE` must be
  in the 1..65535 range when tracing is enabled, and `chTraceWrite()` and
  `chTraceWriteI()` become empty, overridable macros when tracing is off
  ([#296](https://github.com/chibios-upstream/chibios/pull/296)).
- [RT] RT virtual timers and RFCU: with RFCU enabled, a skipped periodic
  timer deadline still triggered the "skipped deadline" debug assertion
  before the fault could be collected, the assertion is now only the
  fallback when RFCU is disabled. A tickless first-alarm retry programmed
  the alarm from a stale time base
  ([#294](https://github.com/chibios-upstream/chibios/pull/294)).
- [RT] RT and NIL events: `chEvtGetEventsX()` could return a stale value when
  polled, it now reloads the field, and `chEvtUnregister()` no longer
  accesses the event source through an incompatible listener pointer. Zero
  wait masks are now rejected in both kernels
  ([#286](https://github.com/chibios-upstream/chibios/pull/286)).
- [RT] RT time measurement: an interval shorter than the calibrated overhead
  wrapped around to a huge value, it is now recorded as zero. Calibration
  ran once before the port initialization, possibly with a stopped counter,
  it is now done per OS instance after it. `S2RTC()`, `MS2RTC()`, `US2RTC()`,
  `RTC2S()`, `RTC2MS()` and `RTC2US()` rounded before scaling and returned
  non-zero for zero cycles, they now compute over the whole value
  ([#277](https://github.com/chibios-upstream/chibios/pull/277),
  [#278](https://github.com/chibios-upstream/chibios/pull/278),
  [#283](https://github.com/chibios-upstream/chibios/pull/283),
  [#284](https://github.com/chibios-upstream/chibios/pull/284)).
- [NIL] NIL tickless mode encoded finite timeouts incorrectly after a long
  inactive interval and when a new full-range wait could not be represented
  relative to the existing time origin; existing waits are now rebased when
  needed. `chTimeAddX()` returns a wrapped `systime_t`, and non-smart builds
  (`USE_SMART_BUILD=no`) no longer stop with a "missing separator" error in
  `os/nil/nil.mk`
  ([#323](https://github.com/chibios-upstream/chibios/pull/323))
  *(backported to 21.11.6)*.
- [OSLIB] OSLIB factory: object reference counters could overflow without
  any diagnostic; `FACTORY_MAX_REFERENCES` is added and every reference
  increment asserts room for another reference
  ([#322](https://github.com/chibios-upstream/chibios/pull/322)).
- [OSLIB] `chDelegateDispatchTimeout(TIME_IMMEDIATE)` passed `TIME_IMMEDIATE`
  to `chMsgWaitTimeout()`, which the RT message API does not accept; an
  immediate dispatch now polls with `chMsgPoll()` and returns `MSG_TIMEOUT`
  on an empty queue, in RT and NIL. `chJobObjectInit()` limits the capacity
  to 1..`SEMAPHORE_MAX_COUNT`
  ([#313](https://github.com/chibios-upstream/chibios/pull/313),
  [#314](https://github.com/chibios-upstream/chibios/pull/314)).
- [OSLIB] OSLIB pipes: a reader or writer could miss the wakeup of a
  concurrent transfer between its check and suspending, and a caller queued
  on a direction lock could wait on, or refill, a pipe reset in the meantime;
  counts and the reset state are now rechecked under the system lock.
  `chPipeResume()` is now an out-of-line, thread-context function
  ([#311](https://github.com/chibios-upstream/chibios/pull/311)).
- [OSLIB] OSLIB mailboxes and objects FIFOs: `chMBPostAheadTimeoutS()` and
  `chMBPostAheadI()` formed a pointer before the mailbox buffer when wrapping
  the read pointer, and the objects FIFO receive functions stored the
  received pointer through an incompatible `msg_t` lvalue, it is now
  converted from a local `msg_t` on `MSG_OK` only
  ([#302](https://github.com/chibios-upstream/chibios/pull/302)).
- [OSLIB] OSLIB memory allocators: an oversized core memory request could
  pass the arena bounds check through address wraparound, it is now rejected
  before either arena boundary changes. `chHeapIntegrityCheck()` also
  bounds-checks free-block headers and rejects overlapping free blocks
  ([#301](https://github.com/chibios-upstream/chibios/pull/301)).
- [OOP] `roRelease()` read the object after unlocking and possibly disposing
  it, a use-after-free when the destructor frees the object; the decremented
  count is now saved under the lock and returned
  ([#327](https://github.com/chibios-upstream/chibios/pull/327)).
- [OOP] The OOP null stream (`null_stream_c`) reported reads as successful:
  `stmRead()` returned the requested size without writing the buffer and
  `stmGet()` returned 4. Reads now report end of file, `stmRead()` returns
  zero and `stmGet()` returns `STM_RESET`
  ([#308](https://github.com/chibios-upstream/chibios/pull/308)).
- [HAL] USB driver core fixes. Host GET_STATUS, SYNCH_FRAME and
  CLEAR_FEATURE/SET_FEATURE(ENDPOINT_HALT) requests for an invalid endpoint are
  now stalled instead of dereferencing NULL on RP or accessing past the STM32
  USBv1/USBv2 endpoint registers. Also fixed: a NULL dereference with
  `USB_USE_WAIT` when an endpoint callback disabled the endpoints, busy bits
  lost to higher priority handlers and empty IN control replies timing out
  ([#415](https://github.com/chibios-upstream/chibios/pull/415),
  [#423](https://github.com/chibios-upstream/chibios/pull/423),
  [#432](https://github.com/chibios-upstream/chibios/pull/432),
  [#450](https://github.com/chibios-upstream/chibios/pull/450))
  *(backported to 21.11.6)*.
- [HAL] USB driver: a control write whose data stage was shorter than the
  request's `wLength` was acknowledged and its handler completed with a
  partial buffer; endpoint zero is now stalled instead
  ([#730](https://github.com/chibios-upstream/chibios/pull/730)).
- [HAL] `sdcConnect()` asked MMC/eMMC cards for their relative card address
  (RCA) with CMD3 as it does with SD cards, but MMC/eMMC cards expect the
  host to assign it; MMC cards are now assigned RCA 2, SD cards are unchanged
  ([#290](https://github.com/chibios-upstream/chibios/pull/290))
  *(backported to 21.11.6)*.
- [STM32] STM32L0xx `stm32_isr.h` redefined the DMA IRQ-sharing masks
  `STM32_DMA1_CH4_CMASK` and `STM32_DMA1_CH5_CMASK`, already defined in the
  registry, causing redefinition warnings on STM32L011 builds; the duplicate
  is removed ([#509](https://github.com/chibios-upstream/chibios/pull/509))
  *(backported to 21.11.6)*.
- [STM32] The STM32F303, L07x, L422, L432 and WB55 mcuconf templates lacked the
  USB settings `STM32_USB_USE_ISOCHRONOUS` and `STM32_USB_USE_FAST_COPY`, and
  the G4x1/G4x4 templates `STM32_USB_USE_FAST_COPY`; they are added with the
  driver defaults (`FALSE`)
  ([#490](https://github.com/chibios-upstream/chibios/pull/490)).
- [STM32] After a remote wakeup, STM32 USBv1 and USBv2 devices affected by the
  ESOF timing erratum (STM32G4, L0, U0) could report a false suspend. Suspend
  detection is now held off until the host resumes the bus, for at most the new
  `STM32_USB_HOST_RESUME_TIMEOUT` (default 500 ms) (classic and XHAL)
  ([#487](https://github.com/chibios-upstream/chibios/pull/487))
  *(backported to 21.11.6)*.
- [STM32] The STM32 OTGv1 full speed turnaround time (`GUSBCFG.TRDT`) was fixed
  at 5, below the reference manual minimum, so below 32 MHz the core answered IN
  tokens too late (an STM32L4 at 23.986 MHz did not enumerate). It now follows
  `STM32_HCLK` (classic and XHAL), based on a patch by Bob Anderson
  ([#486](https://github.com/chibios-upstream/chibios/pull/486))
  *(backported to 21.11.6)*.
- [STM32] `DCTL_TCTL()` in the STM32 OTGv1 `stm32_otg.h` was missing its
  closing parenthesis, so any use of it failed to compile
  ([#734](https://github.com/chibios-upstream/chibios/pull/734))
  *(backported to 21.11.6)*.
- [STM32] On STM32C051, C071, C091 and C092 with `STM32_CLOCK_DYNAMIC`
  (classic and XHAL), `halClockSwitchMode()` ignored the `RCC_CR` `SYSDIV`
  divider, overstating the clock points used for baud rates, timers, timeouts,
  `SystemCoreClock` and flash wait states; the divider is now applied
  ([#481](https://github.com/chibios-upstream/chibios/pull/481))
  *(backported to 21.11.6)*.
- [STM32] The HAL timeout counter of STM32C0, G0 and U0 (TIM17 on C0 and G0,
  TIM7 on U0) was stopped by the blanket APB reset in `stm32_clock_init()`
  right after being started, so timeouts never expired and `halSftDelayX()`
  never returned, hanging drivers such as STM32 USBv2; its prescaler also
  kept the old rate across clock switches. The timer is now left out of the
  reset and its prescaler follows each clock change, the counter value is
  kept (classic and XHAL)
  ([#470](https://github.com/chibios-upstream/chibios/pull/470),
  [#478](https://github.com/chibios-upstream/chibios/pull/478),
  [#857](https://github.com/chibios-upstream/chibios/pull/857))
  *(backported to 21.11.6)*.
- [STM32] STM32C0 clock initialization and `halClockSwitchMode()` could run
  SYSCLK above 24 MHz with zero flash wait states, the HSISYS divider taking
  effect before the flash latency was set. The latency is now raised first and
  lowered only once the target clock is active (classic and XHAL)
  ([#476](https://github.com/chibios-upstream/chibios/pull/476))
  *(backported to 21.11.6)*.
- [STM32] TIM17, the HAL timeout counter on STM32G0, was not marked as used
  (`STM32_TIM17_IS_USED`), so GPT, PWM or the ST could take it over, after
  which timeouts never expired and `halSftDelayX()` never returned; such
  configurations now fail at compile time (classic and XHAL)
  ([#474](https://github.com/chibios-upstream/chibios/pull/474))
  *(backported to 21.11.6)*.
- [STM32] STM32 SPIv1 and SPIv2 on DMAv2 devices (STM32F4, F7) could invoke
  the completion callback after `spiStopTransfer()`, from a DMA event left
  pending during the stop; DMA events are now ignored unless the driver is
  `SPI_ACTIVE` ([#463](https://github.com/chibios-upstream/chibios/pull/463))
  *(backported to 21.11.6)*.
- [STM32] STM32 USBv1 and USBv2 USB drivers (classic and XHAL):
  CLEAR_FEATURE(ENDPOINT_HALT) did not reset the bulk and interrupt endpoint
  data toggle to DATA0, so the next packet could be dropped as a duplicate, and
  after clearing a halt set during a transfer, that transfer never completed.
  Clearing a halt now resets the toggle and resumes the transfer; USBv2 endpoint
  initialization restarts the toggles from DATA0
  ([#412](https://github.com/chibios-upstream/chibios/pull/412),
  [#448](https://github.com/chibios-upstream/chibios/pull/448))
  *(backported to 21.11.6)*.
- [STM32] Isochronous fixes in the STM32 OTGv1, USBv1 and USBv2 USB drivers
  (classic and XHAL). OTGv1 gave a callback every other frame on incomplete OUT
  transfers or rewrote an enabled endpoint; it now reports the missed frame
  once, with no data. USBv1/USBv2 copied OUT packets with no transfer active
  through a stale pointer and repeated IN packets instead of sending zero-length
  packets; on USBv1 both handlers could serve an endpoint
  ([#410](https://github.com/chibios-upstream/chibios/pull/410),
  [#445](https://github.com/chibios-upstream/chibios/pull/445))
  *(backported to 21.11.6)*.
- [STM32] STM32 ADCv4 (H7), ADCv6 (H5), ADCv7 (C5, U3) (classic and XHAL) and
  XHAL ADCv3 (G4, L4+): regulator startup and calibration delays were sized from
  the configured clock, too short after a run-time switch to a faster clock.
  They now use `halSftDelayX()`, requiring the platform counter hooks
  ([#439](https://github.com/chibios-upstream/chibios/pull/439)).
- [STM32] STM32 USBv1 and USBv2 USB driver packet memory and interrupt fixes
  (classic and XHAL): a final full OUT packet overflowing the receive buffer was
  copied past its end, receive buffers above 62 bytes were undersized in packet
  memory, overwriting the next buffer, unaligned SETUP packets faulted on
  STM32F0, and stale events followed a bus reset. USBv2 now waits 800 ns before
  reading OUT data from the packet memory (STM32H5, U0 errata)
  ([#378](https://github.com/chibios-upstream/chibios/pull/378),
  [#419](https://github.com/chibios-upstream/chibios/pull/419),
  [#436](https://github.com/chibios-upstream/chibios/pull/436))
  *(backported to 21.11.6)*.
- [STM32] STM32 USBv2 (C0, G0, H5, C5, U0, U3, U5) `usbStop()` left the
  peripheral drawing about 0.9 mA and requested resume signalling while powering
  it down; `usb_lld_stop()` now follows ST's stop sequence and resets the block
  through RCC before gating its clock, which also leaves the D+ pull-up off. The
  USBv1 and USBv2 `usb_lld_start()` now waits tSTARTUP before releasing the
  transceiver reset (classic and XHAL)
  ([#427](https://github.com/chibios-upstream/chibios/pull/427))
  *(backported to 21.11.6)*.
- [STM32] `adcSTM32SetCCR()` in STM32 ADCv5 (classic and XHAL; STM32C0, G0, U0
  and WL) and classic ADCv1 (STM32L0) cleared the `ADC_CCR` prescaler set by
  `adcStart()`, e.g. when enabling VREFINT, leaving the ADC clock undivided
  (out of specification on a 56 MHz STM32U0); `PRESC` is now preserved
  ([#426](https://github.com/chibios-upstream/chibios/pull/426))
  *(backported to 21.11.6)*.
- [STM32] The STM32 USBv1 and USBv2 USB drivers (classic and XHAL) enabled the
  unserved ERR interrupt, which the floating bus of an unplugged device with the
  D+ pull-up on (self-powered) raised continuously, starving every thread. ERR
  is no longer enabled; bus errors are still recovered by retransmission
  ([#421](https://github.com/chibios-upstream/chibios/pull/421))
  *(backported to 21.11.6)*.
- [STM32] STM32 OTGv1 USB driver hardened with the XHAL fixes: `usbConnectBus()`
  and `usbDisconnectBus()` work on stepping 1 devices (STM32F105/F107, F2,
  F401/F405/F407/F411/F427/F429) without VBUS sensing or with a ULPI PHY,
  `usbGetFrameNumberX()` works, and hardware timeouts make `usbStart()` fail
  with `HAL_RET_HW_FAILURE` or disconnect the device. The driver needs the
  safety counter hooks; preempted `halRegWait*X()` no longer time out falsely
  ([#408](https://github.com/chibios-upstream/chibios/pull/408),
  [#418](https://github.com/chibios-upstream/chibios/pull/418))
  *(backported to 21.11.6)*.
- [STM32] STM32 OTGv1 USB driver EP0, FIFO and PHY timing fixes. OTG1 and OTG2
  shared their EP0 state and SETUP buffer, so traffic on one could corrupt the
  control transfers of the other. A reconfiguration disturbed EP0 and could
  overlap the EP0 FIFO, IN FIFO depths were not rounded up, and the 4 Kbyte
  STM32H7 OTG1 FIFO was limited to 1.25 Kbytes. An STM32H723 could hang at
  start, and `STM32_USB_OTGFIFO_FILL_BASEPRI` dropped a stronger BASEPRI mask
  ([#333](https://github.com/chibios-upstream/chibios/pull/333),
  [#380](https://github.com/chibios-upstream/chibios/pull/380),
  [#417](https://github.com/chibios-upstream/chibios/pull/417))
  *(backported to 21.11.6)*.
- [STM32] STM32 DACv1 driver fixes ported from XHAL (F0, F1, F3, F37x, F4, F7,
  G0, G4, H7, L0, L1, L4, L4+, WL). Stopping a CH2 conversion in single mode
  turned CH1 on and left CH2 off; a DMA error released a NULL DMA stream; a
  half-buffer callback stopping or restarting the conversion could dereference
  the released group or get the old conversion's full-buffer event. DMA events
  are now ignored with no conversion active
  ([#414](https://github.com/chibios-upstream/chibios/pull/414))
  *(backported to 21.11.6)*.
- [STM32] STM32 DACv2 driver fixes ported from XHAL (H5, U5, U3, C5). Dual mode
  moved the wrong data in 12-bit (fixed with #410) and 8-bit modes. Double DMA,
  HFSEL and the CH1 settings restored on stop were set wrongly, depth-one
  conversions reported half-buffer events, and stopping or restarting from the
  half-buffer callback could dereference the released group. Underrun interrupts
  are now always enabled during conversions
  ([#413](https://github.com/chibios-upstream/chibios/pull/413))
  *(backported to 21.11.6)*.
- [STM32] STM32 ADCv3, ADCv5 and ADCv6 error handling: error interrupts were
  only enabled for groups with an error callback, so a failed conversion
  neither stopped nor woke a waiting thread, and errors were reported
  outside an active conversion. In ADCv3/ADCv6 dual mode, slave overruns were
  not detected; both ADCs are now captured and acknowledged before one
  combined error notification, and an ADCv6 dual-mode build error is fixed
  ([#395](https://github.com/chibios-upstream/chibios/pull/395),
  [#397](https://github.com/chibios-upstream/chibios/pull/397),
  [#399](https://github.com/chibios-upstream/chibios/pull/399))
  *(backported to 21.11.6)*.
- [STM32] STM32 ADC drivers (ADCv1 to ADCv7, STM32F1, F37x and L1) handled DMA
  events with no active conversion, so a late DMA error could enter the error
  handler after the group was cleared and an inactive driver could receive
  callbacks; DMA events are now ignored unless the driver is `ADC_ACTIVE`
  ([#393](https://github.com/chibios-upstream/chibios/pull/393))
  *(backported to 21.11.6)*.
- [STM32] STM32 ADCv3 in dual mode on STM32F3 halted on a debug assertion with
  a correctly initialized slave ADC: the slave regulator check used the wrong
  mask and now matches the master check
  ([#390](https://github.com/chibios-upstream/chibios/pull/390))
  *(backported to 21.11.6)*.
- [STM32] STM32 SPIv2 I2S: valid DMA stream assignments were rejected on
  devices without DMAMUX, the SPI3 RX/TX DMAMUX request sources were not
  programmed, and a DMA allocation failure in `i2sStart()` was not handled; on
  that failure the driver is now left stopped and safe to retry
  ([#388](https://github.com/chibios-upstream/chibios/pull/388))
  *(backported to 21.11.6)*.
- [STM32] STM32 SPIv2: stopping a transfer in slave mode waited indefinitely
  for BSY to clear, which needs the external clock, and read the remaining
  frame count before RX DMA had stopped. Slave stops now halt both DMA streams
  and reset the SPI; a new transfer can start without another `spiStart()`
  ([#386](https://github.com/chibios-upstream/chibios/pull/386))
  *(backported to 21.11.6)*.
- [STM32] STM32 SPIv3 (STM32H7) and SPIv4 (STM32H5, U3, U5, C5): DMA and
  overrun interrupts were served while the driver was inactive, an RX DMA
  error also dispatched a completion, and a circular full-buffer callback
  still ran after the half callback stopped or restarted the transfer. SPIv4
  reported the remaining count on stop in bytes instead of frames; SPIv3
  `SPID6` is now placed in `.ram4_clear` for BDMA (`SPI_SPID6_MEMORY` overrides)
  ([#382](https://github.com/chibios-upstream/chibios/pull/382),
  [#384](https://github.com/chibios-upstream/chibios/pull/384))
  *(backported to 21.11.6)*.
- [STM32] STM32 FDCANv2 (STM32H7): stopping one controller or a failed start
  could reset or gate the FDCAN clock shared with a running peer, and start
  failures did not reach `canStart()`; the clock is now reference-counted and
  `canStart()` returns configuration errors and timeouts. Classic-CAN frames
  with DLC 9..15 copied more than eight bytes, the extended-filter type mask
  was wrong, and stale filters stayed active after a table shrank or was cleared
  ([#376](https://github.com/chibios-upstream/chibios/pull/376))
  *(backported to 21.11.6)*.
- [STM32] The STM32 USARTv1/v2/v3 Serial and UART drivers and the USARTv2 SIO
  driver computed the baud rate from a kernel clock captured at init, stale
  after a clock change with dynamic clock management, and the USARTv2/v3 SIO
  drivers truncated the divider instead of rounding it. The rounded divider is
  now computed at start from the current clock and the Serial drivers disable
  the USART before writing it. The `clock` field of these structures is removed
  ([#375](https://github.com/chibios-upstream/chibios/pull/375)).
- [STM32] On dual-core STM32H7 devices (H745/H747/H755/H757) with assertions
  enabled, the first `sioStart()` (USARTv3), `i2cStart()` (I2Cv3), XHAL ETH
  initialization or DMA stream free (DMAv2) halted the system on a reset
  before clock enable, or on disabling a never-enabled DMA controller clock.
  Clocks are now enabled before resets and `dmaStreamFreeI()` disables only
  the controller owning the freed stream (classic and XHAL)
  ([#370](https://github.com/chibios-upstream/chibios/pull/370))
  *(backported to 21.11.6, classic DMAv2, USARTv3 SIO and I2Cv3 fixes only)*.
- [STM32] STM32H7A3/H7B3/H7B0 in the classic HAL: builds needing BDMA (e.g.
  SPI6 or I2C4) failed to compile because the BDMA RCC helpers used the `BDMA`
  bit names, which these devices call `BDMA2`, and the OCTOSPI interrupt
  handlers and their NVIC setup were missing; both are fixed
  ([#329](https://github.com/chibios-upstream/chibios/pull/329)).
- [STM32] The DWT-based safety timeout counter of STM32U3 and STM32U5 (classic
  and XHAL), STM32C5 and the XHAL STM32H5 took its frequency from HCLK values
  that can be zero, stale or not yet reached at boot, so timeouts were scaled
  wrongly during startup and clock switches; it now uses `SystemCoreClock`
  ([#270](https://github.com/chibios-upstream/chibios/pull/270)).
- [RP] RP UARTv1 SIO driver: `sioSynchronizeRXIdle()` could not return
  `MSG_OK` and `SIO_EV_RXIDLE` was hidden from the event getters and
  callbacks; the ISR now latches the idle state and the idle event
  ([#467](https://github.com/chibios-upstream/chibios/pull/467)).
  Reconfiguring a running driver with `sioStart()` wrote the baud rate and
  line control with the UART enabled, which the PL011 does not allow; the
  UART is now disabled first, and the line must be idle when reconfiguring
  ([#469](https://github.com/chibios-upstream/chibios/pull/469)).
- [RP] RP2040 RTCv1 driver: `rtcSetTime()` could leave the date at its reset
  value, a `NULL` alarm specification was dereferenced instead of disabling
  the alarm, and a disabled alarm could still be reported or fire
  ([#113](https://github.com/chibios-upstream/chibios/pull/113)). A read
  right after a set returned the previous date/time; the set now waits for
  the new values, and the XHAL driver reports a never-set RTC as not set
  ([#455](https://github.com/chibios-upstream/chibios/pull/455))
  *(backported to 21.11.6)*.
- [RP] RP DMAv1 interrupt service (classic and XHAL): a channel restarted
  from another channel's callback could get the cancelled event and be
  disabled (debug builds halted); pending bits are now re-read per channel
  ([#452](https://github.com/chibios-upstream/chibios/pull/452)).
  Releasing a channel from the other core could make the ISR call a `NULL`
  handler ([#360](https://github.com/chibios-upstream/chibios/pull/360)), and
  stopping an SPI driver there tripped a `dmaChannelFreeI()` assertion
  ([#358](https://github.com/chibios-upstream/chibios/pull/358)).
- [RP] RP TIMERv1 system timer (classic and XHAL): an alarm stopped or
  re-armed after it fired could cause a spurious callback or a debug halt
  (classic) or be lost (XHAL); the callback now runs only when the alarm is
  pending ([#442](https://github.com/chibios-upstream/chibios/pull/442)).
  A deadline already passed by less than `RP_ST_MISSED_WINDOW` (2^16) ticks
  is re-armed 2 ticks ahead instead of waiting about 71 minutes for the wrap
  ([#444](https://github.com/chibios-upstream/chibios/pull/444)).
- [RP] RP GPIOv1 line mode programming (classic and XHAL) could briefly drive
  a line in an unrequested state, because the output was enabled before the
  IO mux write and the pad output disable (`PAL_RP_PAD_OD`); it is now enabled
  after both, and re-applying an output mode keeps a driven line driven
  ([#353](https://github.com/chibios-upstream/chibios/pull/353)).
- [RP] RP DMAv1 (classic and XHAL) set the priority of a core's shared DMA
  vector only on the core's first channel allocation, so priorities requested
  later were dropped, depending on the driver start order. The vector now
  runs at the most urgent priority requested by the core's allocations, and
  `pioSmAllocI()` does the same for the PIO vectors. On Hazard3, debug builds
  assert if an ISR-context allocation raises a live vector's priority
  ([#351](https://github.com/chibios-upstream/chibios/pull/351),
  [#352](https://github.com/chibios-upstream/chibios/pull/352)).
- [RP] RP SPIv1 (classic and XHAL) read the dummy TX word of receive-only and
  ignore operations from XIP flash in flash-linked builds, so one overlapping
  a flash erase or program could fail its TX DMA (on the RP2350 the classic
  driver ended it short, silently); the word is now placed in RAM
  ([#350](https://github.com/chibios-upstream/chibios/pull/350)).
- [SB] Sandbox FP context: `sbexc.S` did not include the port configuration,
  silently excluding the FPU and ARMv8-M stack limit handling of its fault
  exit path; with lazy FP stacking, VRQ delivery, syscalls and fault exits
  switched frames without completing a pending FP save or restoring the new
  frame's FP state. Pending saves are now completed before a frame switch and
  sandboxes always start with an extended frame when the FPU is enabled
  ([#305](https://github.com/chibios-upstream/chibios/pull/305)).
- [VFS] The overlay driver called `roRelease()` on its file systems when a
  mapping was unregistered or the overlay disposed, but file systems are not
  reference counted; the calls are removed and the caller manages their
  lifetime. New `vfsNodeGetOwner()` returns the file system owning a node
  ([#328](https://github.com/chibios-upstream/chibios/pull/328)).
- [VFS] The LittleFS driver translated `LFS_ERR_NOENT` to `CH_RET_INNER_ERROR`,
  so a missing path could not be told apart from a file system or adapter
  failure; it now returns `CH_RET_ENOENT`
  ([#282](https://github.com/chibios-upstream/chibios/pull/282)).
- [SIM] The POSIX simulator ports (SIMIA32, SIMX86_64) used `gettimeofday()`
  for the realtime counter and the system tick, so host wall-clock
  corrections could produce huge time measurements, stall the system tick or
  trigger long catch-up bursts; they now use `CLOCK_MONOTONIC`, and
  arbitrary tick frequencies no longer drift
  ([#281](https://github.com/chibios-upstream/chibios/pull/281)).
- [BUILD] `tools/updater/update_chconf_rt.sh` dropped the `PORT_xxx`
  overrides of an application RT `chconf.h` when regenerating it and did
  not preserve the spaces inside single-line values; both are now preserved
  ([#308](https://github.com/chibios-upstream/chibios/pull/308)).
- [ARMV6M] The post-IRQ `chSchDoPreemption()` call chain, which runs on the
  stack of the preempted thread, could silently overflow thread working areas
  at `-O0`. The `PORT_INT_REQUIRED_STACK` default is raised from 64 to 80 in
  the ARMv6-M, ARMv6-M-ALT, ARMv7-M and ARMv8-M-ML ports (16 more bytes per
  thread, NIL included), and the ARMv6-M and ARMv6-M-ALT
  `PORT_IDLE_THREAD_STACK_SIZE` from 16 to 64
  ([#441](https://github.com/chibios-upstream/chibios/pull/441),
  [#459](https://github.com/chibios-upstream/chibios/pull/459))
  *(backported to 21.11.6, except #441)*.
- [ARMV7M] The ARMv7-M port did not preserve FPSCR across thread context
  switches, so a thread could resume from a kernel call with a different FPU
  rounding mode; FPSCR is now part of the thread context and new threads
  start from `FPDSCR`. The RVCT guard page code imported `_port_set_region`
  instead of `__port_set_region`
  ([#331](https://github.com/chibios-upstream/chibios/pull/331)).
- [ARMV7M] ARMv7-M-ALT could leave the MPU stack guard page on the previously
  running thread when a switch through SVC resumed a preempted thread; the
  incoming guard is now set before releasing the kernel lock. The static MPU
  region initializers lacked `MPU_RBAR_VALID` and did not select their
  intended regions, `PORT_MPU_INITIALIZE` defaults to `FALSE` on devices
  without an MPU, and NIL can be built on ARMv7-M-ALT
  ([#330](https://github.com/chibios-upstream/chibios/pull/330)).
- [ARMV8M] ARMv8-M-ML: in advanced (BASEPRI) mode the thread working area did
  not reserve the second exception frame needed when a fast interrupt
  arrives during a context switch. The startup PSPLIM stayed active with
  stack checking disabled and could raise STKOF faults. FPSCR was not
  preserved across context switches, it is now saved per thread and
  initialized from `FPDSCR`
  ([#332](https://github.com/chibios-upstream/chibios/pull/332)).
- [XHAL] SPI transfer-start failures now restore the driver to `READY` instead
  of leaving it `ACTIVE` with no transfer in progress, allowing immediate
  retries and avoiding waits for a nonexistent transfer
  ([#326](https://github.com/chibios-upstream/chibios/pull/326)).
- [STM32] ADCv4 (STM32H7) boost-level selection tested the ADC clock thresholds
  in ascending order, so any clock above 6.25 MHz selected BOOST level 1 and
  levels 2 and 3 were never reached (under-boosting the analog stage above
  12.5 MHz). The ADC12 and ADC3 thresholds are now tested in descending order
  ([#260](https://github.com/chibios-upstream/chibios/pull/260))
  *(backported to 21.11.6)*.
- [STM32] STM32 SPIv3 and SPIv4 did not fully deactivate the peripheral on
  `spiStop()`; the control, configuration and interrupt-enable registers are
  now cleared ([#231](https://github.com/chibios-upstream/chibios/pull/231))
  *(backported to 21.11.6)*.
- [STM32] Dynamic clock-tree register writes on STM32U5 and STM32U3 were
  safety-verified against complete register values even where the registers
  hold read-only or hardware-controlled fields; the readback now covers only
  the writable fields
  ([#232](https://github.com/chibios-upstream/chibios/pull/232),
  [#235](https://github.com/chibios-upstream/chibios/pull/235),
  [#236](https://github.com/chibios-upstream/chibios/pull/236)).
- [STM32] TIM channel 5 and 6 mode encoding took the OC5M/OC6M extension bit
  from mode bit 2 instead of bit 3, breaking PWM mode 1 on those channels; the
  encoding is corrected (HAL and XHAL TIMv1)
  ([#258](https://github.com/chibios-upstream/chibios/pull/258))
  *(backported to 21.11.6)*.
- [RP] SMP robustness: a durable per-target panic latch so panic propagation no
  longer depends on inter-core FIFO space
  ([#251](https://github.com/chibios-upstream/chibios/pull/251)), flash-lockout
  startup-readiness serialization
  ([#250](https://github.com/chibios-upstream/chibios/pull/250)),
  compile-time rejection of unsafe ARMv8-M spinlock overrides (RP2350-E2)
  ([#249](https://github.com/chibios-upstream/chibios/pull/249)), and a
  RAM-resident remote-panic halt that no longer calls into flash at `-O0`
  ([#556](https://github.com/chibios-upstream/chibios/pull/556)).
- [RP] RP2040 and RP2350 SMP (classic and XHAL): a debugger reset, which
  does not reset SIO, could leave the kernel spinlock claimed and hang the
  next boot in `__port_smp_init()`. `start_core1()` now releases all the
  SIO spinlocks while core 1 is held in reset
  ([#724](https://github.com/chibios-upstream/chibios/pull/724)).
- [RT] Initial SMP kernel-lock ownership is now established at startup
  ([#241](https://github.com/chibios-upstream/chibios/pull/241)), and explicit
  thread affinity is validated
  ([#243](https://github.com/chibios-upstream/chibios/pull/243)).
- [ARMV7R] Avoided an alignment-increasing cast in `port_setup_context()`
  ([#230](https://github.com/chibios-upstream/chibios/pull/230)).
- [SHELL] The legacy shell read `line[-1]` when Enter was pressed at an empty
  prompt with history enabled; the line length is now checked first
  ([#256](https://github.com/chibios-upstream/chibios/pull/256))
  *(backported to 21.11.6)*.
- [STM32] OCTOSPIv2 WSPI driver had three defects: the OCTOSPI2 initialization
  used the OCTOSPI1 DHQC option bit, a non-full-init start wrote an
  uninitialized DCR2 prescaler, and the transfer-complete ISR invoked the
  portable ISR code (whose callback may start a new transaction) before
  waiting for MDMA completion
  ([#227](https://github.com/chibios-upstream/chibios/pull/227)).
- [ARMV6M] ARMv6-M could fail to link with `-flto` (an "undefined reference" to the
  interrupt handler body) once an image grew large enough for the LTO
  partitioner to split it; the `PORT_IRQ_HANDLER` body now has external
  linkage and a reserved name so the trampoline's assembler reference
  resolves across partitions
  ([#216](https://github.com/chibios-upstream/chibios/pull/216)).
- [RT] Broad RT kernel correctness sweep: invariant and lifecycle hardening plus
  fixes across mutexes, condition variables, virtual timers, tickless
  operation, semaphores, thread lifecycle and SMP ownership — notably mutex
  priority-inheritance scheduling
  ([#158](https://github.com/chibios-upstream/chibios/pull/158)),
  mutex/condition-variable contracts
  ([#160](https://github.com/chibios-upstream/chibios/pull/160)), NASA OSAL
  mutex deletion lifecycle
  ([#161](https://github.com/chibios-upstream/chibios/pull/161)), deferred
  round-robin preemption
  ([#179](https://github.com/chibios-upstream/chibios/pull/179)), tickless
  continuous-reload safety
  ([#183](https://github.com/chibios-upstream/chibios/pull/183)),
  queue-retained messages
  ([#185](https://github.com/chibios-upstream/chibios/pull/185)) and semaphore
  reset ordering and counter bounds
  ([#194](https://github.com/chibios-upstream/chibios/pull/194),
  [#200](https://github.com/chibios-upstream/chibios/pull/200),
  [#206](https://github.com/chibios-upstream/chibios/pull/206)), with a
  supporting validation series (#159, #163, #174–#178, #182, #184, #186–#190,
  #193, #195, #202, #203).
- [RP] RP RTCv2 build failure from a wrong alarm-mask field name
  ([#146](https://github.com/chibios-upstream/chibios/pull/146)).
- [SB] SB: `sbDup2` syscall selector
  ([#149](https://github.com/chibios-upstream/chibios/pull/149)) and `r4`
  preservation in the ELF call trampoline
  ([#150](https://github.com/chibios-upstream/chibios/pull/150)).
- [XHAL] XHAL: stop-time waiter wakeups are now locked
  ([#145](https://github.com/chibios-upstream/chibios/pull/145)), invalid ETH
  handle operations are reported
  ([#148](https://github.com/chibios-upstream/chibios/pull/148)), and the
  requested alarm is checked in `stBindAlarmN()`
  ([#198](https://github.com/chibios-upstream/chibios/pull/198)).
- [STM32] STM32C5xx DMA3 request map corrected
  ([#142](https://github.com/chibios-upstream/chibios/pull/142)).
- [RP] RP USB driver fixes (classic and XHAL): buffer control is published
  before the buffer is handed to the controller, with a delay that is long
  enough on the RP2350 Cortex-M33; isochronous buffer sizes and the IN
  double-buffer offset are encoded correctly; `usb_lld_start()` keeps the
  controller registers at their reset values, preserving the RP2350 PHY
  trims and silicon fixes
  ([#214](https://github.com/chibios-upstream/chibios/pull/214),
  [#354](https://github.com/chibios-upstream/chibios/pull/354),
  [#359](https://github.com/chibios-upstream/chibios/pull/359),
  [#434](https://github.com/chibios-upstream/chibios/pull/434)).
- [RP] RP USBv1 (classic and XHAL): a SETUP packet pending together with a
  bus reset was served after the reset even when it had been received
  before it, so the request was executed on a freshly reset device and its
  reply was sent in the next control transfer. It is now discarded when it
  provably predates the reset: the device still has a non-zero address, or
  the bus is still in the reset condition
  ([#740](https://github.com/chibios-upstream/chibios/pull/740)).
- [HAL] Serial over USB input remained inactive after a USB suspend/wakeup cycle on
  STM32 OTG devices. The generic USB driver terminates all pending
  transactions on suspend and the OTG LLD also disables the endpoints in
  hardware, so the bulk OUT receive armed before suspend was lost. Now
  `sduWakeupHookI()` restarts the receive operation, as the XHAL driver
  already did ([#180](https://github.com/chibios-upstream/chibios/pull/180))
  *(backported to 21.11.6)*.
- [STM32] STM32 I2Cv4 did not build on devices without SMBus support (STM32U0xx),
  whose headers do not define the `I2C_ISR_PECERR`/`TIMEOUT`/`ALERT` flags
  referenced by the error mask. These flags now default to zero when
  undefined, compiling out the SMBus error paths
  ([#172](https://github.com/chibios-upstream/chibios/pull/172)).
- [STM32] STM32H7xx HAL initialization reset the SYSCFG block, clearing the overdrive
  enable (`SYSCFG_PWRCR` ODEN) set during clock initialization and dropping
  the core out of overdrive while the PLL kept running above the no-boost
  maximum. SYSCFG is no longer reset during `hal_lld_init()`
  ([#132](https://github.com/chibios-upstream/chibios/pull/132))
  *(backported to 21.11.6)*.
- [STM32] STM32 USBv1 and USBv2 packet memory could be double-allocated across a
  configuration rebuild. `usb_lld_disable_endpoints()` reset the PMA
  allocator to the descriptor-table boundary while endpoint zero remained
  active, so a subsequent SET_CONFIGURATION allocated endpoint 1 over the
  still-live EP0 buffers. The allocator now re-reserves the EP0 IN/OUT
  buffers immediately after the reset; the bus-reset path is unchanged
  ([#85](https://github.com/chibios-upstream/chibios/pull/85))
  *(backported to 21.11.6)*.
- [RT] RT thread registry reference accounting was inconsistent when dynamic
  threads are disabled (`CH_CFG_USE_DYNAMIC = FALSE`): `chRegFirstThread()`
  and `chRegNextThread()` did not count the reference they hand out while
  `chThdRelease()` still released it, risking a reference-count underflow.
  The registry lookups now reference threads unconditionally
  ([#51](https://github.com/chibios-upstream/chibios/pull/51))
  *(backported to 21.11.6)*.
- [OSAL] NASA OSAL `OS_TaskGetInfo()` computed the task working-area size before
  validating the task id, dereferencing a possibly-invalid thread pointer;
  the computation is now done after the validity check
  ([#51](https://github.com/chibios-upstream/chibios/pull/51))
  *(backported to 21.11.6)*.
- [HAL] `nvicSetSystemHandlerPriority()` programmed the wrong `SCB->SHPR` field on
  Cortex-M0, M0+ and M23: the positive ChibiOS handler index was passed to
  the CMSIS `_SHP_IDX()`/`_BIT_SHIFT()` macros, which expect the negative
  system exception number, so the priority write (e.g. SysTick from the ST
  driver) landed on the wrong register slot — SysTick was left at its reset
  priority and another handler's priority was corrupted. The handler index is
  now converted to the matching exception number (HAL and XHAL ports) (forum
  bug report, [#34](https://github.com/chibios-upstream/chibios/pull/34))
  *(backported to 21.11.6)*.
- [RP] RP2040 early (pre-XOSC) tick generator was configured with a divisor of 1
  instead of clk/1MHz, so the boot-time microsecond tick ran about six times
  too fast until clk_ref switched to the XOSC (the post-switch
  reconfiguration was already correct). The RP2350 path was already correct,
  a redundant semicolon was removed there
  ([#35](https://github.com/chibios-upstream/chibios/pull/35)).
- [STM32] STM32U3 RTC was completely non-functional — the driver hung at boot in
  `rtc_enter_init()` waiting for INITF. The RTC APB clock was never enabled:
  hal_lld guarded it on `defined(RCC_APB3ENR_RTCAPBEN)` (the STM32H5/U5
  register), but on STM32U3 the bit is `RCC_APB1ENR1_RTCAPBEN` (APB1ENR1
  bit 30), so the guard was always false and the RTC register interface was
  unclocked. Enabled via `rccEnableAPB1R1(RCC_APB1ENR1_RTCAPBEN)` on
  STM32U3xx (HAL + XHAL). HW-verified on NUCLEO-U385RG
  ([#31](https://github.com/chibios-upstream/chibios/pull/31))
  *(backported to 21.11.6)*.
- [STM32] STM32U3 and STM32U5 RTC drivers operated on the wrong EXTI lines. The ports
  defined `STM32_RTC_GLOBAL_EXTI=17` / `STM32_RTC_TAMP_EXTI=19` (copied from
  STM32H5) and enabled/cleared them, but on U3/U5 those lines are COMP1 and
  VDDUSB (RM0487 Table 131 / RM0456 Table 187) and the RTC has no EXTI line
  at all (RTC interrupts go directly to the NVIC). The RTC EXTI enable/clear
  are now no-ops on both families (HAL and XHAL ports)
  ([#31](https://github.com/chibios-upstream/chibios/pull/31))
  *(backported to 21.11.6, STM32U3 only)*.
- [STM32] The STM32F303 mcuconf template was missing its I2S driver settings section,
  so regenerating an F303 configuration silently dropped the I2S settings;
  the section was restored and all templated mcuconf/xmcuconf configurations
  were regenerated against their templates
  ([#19](https://github.com/chibios-upstream/chibios/pull/19))
  *(backported to 21.11.6)*.
- [STM32] STM32L4+/L4Rxx clock point name table (`CLK_POINT_NAMES`) had a comma
  misplaced inside the "PLLSAI2R" string literal, so adjacent string literals
  were concatenated and the table held one entry fewer than
  `CLK_ARRAY_SIZE`; clock point names from PLLSAI2R onward were shifted and
  the last was `NULL`. The comma is moved outside the string (HAL and XHAL
  ports) ([#21](https://github.com/chibios-upstream/chibios/pull/21))
  *(backported to 21.11.6)*.
- [STM32] STM32U0xx RTC alarm/tamper interrupt could halt the system on the first
  event (assertions enabled): `rtc_lld_serve_interrupt()` cleared the
  RTC/TAMP EXTI lines, which are direct event inputs on STM32U0 (no EXTI
  pending bit) and tripped the `extiClearGroup1()` fixed-lines assertion. The
  clear now masks out the direct lines (HAL and XHAL ports). Same defect as
  the STM32H5 fix in #15
  ([#16](https://github.com/chibios-upstream/chibios/pull/16))
  *(backported to 21.11.6)*.
- [STM32] STM32H5xx RTC alarm/tamper interrupt caused a system halt on the first
  event: `rtc_lld_serve_interrupt()` cleared the RTC/TAMP EXTI lines, which
  are direct event inputs on STM32H5 (no EXTI pending bit) and tripped the
  `extiClearGroup1()` fixed-lines assertion. The clear now masks out the
  direct lines (HAL and XHAL ports) (forum bug report,
  [#15](https://github.com/chibios-upstream/chibios/pull/15))
  *(backported to 21.11.6)*.
- [STM32] OTG1 on STM32H7 kept its ULPI clock gate at the reset-enabled state,
  preventing sleep mode entry/exit when the driver is active (forum bug
  report, [#13](https://github.com/chibios-upstream/chibios/pull/13)).
- [STM32] Missing SPI2 RCC macros and DMAMUX identifiers in the STM32C0xx HAL and
  XHAL ports, SPI2 was unusable on the devices that have it (forum bug
  report, [#12](https://github.com/chibios-upstream/chibios/pull/12))
  *(backported to 21.11.6)*.
- [STM32] Missing `STM32_ADC_ADC2_IRQ_HOOK` invocations in the STM32 ADCv6 and ADCv7
  drivers (forum bug report,
  [#11](https://github.com/chibios-upstream/chibios/pull/11))
  *(backported to 21.11.6)*.
- [RT] RT: `chThdCreateFromMemoryPool()` rejected valid fixed memory pools due to
  an overly strict alignment assertion
  ([#3](https://github.com/chibios-upstream/chibios/pull/3))
  *(backported to 21.11.6)*.
- [RT] RT: fixed alignment of heap-created thread working area size (bug #1307)
  *(backported to 21.11.6)*.
- [NIL] NIL: fixed wrong alignment check in `chThdCreateI()` (bug #1306)
  *(backported to 21.11.6)*.
- [HAL] DACv1 trigger mask sized for 3 or 4 bit trigger source identifiers
  *(backported to 21.11.6)*.
- [HAL] MFS: write verification when the source aliases the shared
  non-cacheable buffer, `MFS_CFG_STRONG_CHECKING` honoured during mount scans,
  and duplicate transaction erases no longer corrupt the used space accounting
  ([#58](https://github.com/chibios-upstream/chibios/pull/58)) *(backported to
  21.11.6)*.
- [VFS] ROMFS: chunked reads are guarded at the end of file, backends making
  no progress or reporting more than requested are rejected, and
  `SEEK_CUR`/`SEEK_END` bounds are checked before the offset addition
  ([#59](https://github.com/chibios-upstream/chibios/pull/59)) *(backported to
  21.11.6)*.
- [RT] C++ wrappers: `Scheduler::rescheduleS()` calls `chSchRescheduleS()`,
  message polling context and registry reference handoff, wrappers around
  embedded kernel objects are no longer copyable, typed mailbox fetch and peek
  for small types, `ObjectsPool` storage stride and `ThreadsPool` memory pool
  access ([#61](https://github.com/chibios-upstream/chibios/pull/61))
  *(backported to 21.11.6)*.
- [RT] RT: the thread working-area reuse checks were not atomic, they are now
  done in the locked creation paths before the registry insertion
  ([#63](https://github.com/chibios-upstream/chibios/pull/63)).
- [STM32] STM32 RTCv3: the month decoding used the time register field
  offsets, now the date register ones; no functional change, the positions
  coincide on all the RTCv3 parts
  ([#75](https://github.com/chibios-upstream/chibios/pull/75)).
- [STM32] STM32U5 and STM32U3 registries: a missing or unsupported device now
  stops the build with an error instead of leaving the capabilities undefined
  ([#76](https://github.com/chibios-upstream/chibios/pull/76),
  [#78](https://github.com/chibios-upstream/chibios/pull/78)).
- [STM32] STM32U5 clock and USB initialization: HSE bypass configured before
  enabling HSE, the OTG register address, the integrated HS PHY analog block
  released from power-down, and the USB supply enabled and monitored
  ([#82](https://github.com/chibios-upstream/chibios/pull/82)).
- [ARMV6M] ARMv6-M: the IRQ trampoline literal is kept in range
  ([#88](https://github.com/chibios-upstream/chibios/pull/88)); RP2 SMP: halt
  on a remote panic regardless of the receiving core
  ([#104](https://github.com/chibios-upstream/chibios/pull/104)), and the SMP
  support source is compiled out of non-SMP builds
  ([#112](https://github.com/chibios-upstream/chibios/pull/112)).
- [RP] RP2040 fixes from the RP2040 implementation review: register bitfield
  definitions ([#110](https://github.com/chibios-upstream/chibios/pull/110)),
  linker script memory regions and the boot2 size assertion
  ([#111](https://github.com/chibios-upstream/chibios/pull/111)), the boot ROM
  region size and core-local BSS
  ([#95](https://github.com/chibios-upstream/chibios/pull/95)), compile-time
  clock checks ([#119](https://github.com/chibios-upstream/chibios/pull/119),
  [#129](https://github.com/chibios-upstream/chibios/pull/129)), DMA
  cross-core channel free
  ([#105](https://github.com/chibios-upstream/chibios/pull/105)) and the
  RP2040-E13 abort workaround
  ([#121](https://github.com/chibios-upstream/chibios/pull/121)), PAL event
  affinity and the RP2040-E6 analogue pads
  ([#118](https://github.com/chibios-upstream/chibios/pull/118)), I2C repeated
  START, NACK reporting and whole-call timeouts
  ([#117](https://github.com/chibios-upstream/chibios/pull/117)), SPI DMA
  allocation failures and the unimplemented LLD select mode
  ([#96](https://github.com/chibios-upstream/chibios/pull/96),
  [#114](https://github.com/chibios-upstream/chibios/pull/114)), system tick
  alarms set in the past
  ([#106](https://github.com/chibios-upstream/chibios/pull/106)) and the
  watchdog `LOAD` overflow
  ([#99](https://github.com/chibios-upstream/chibios/pull/99)).
