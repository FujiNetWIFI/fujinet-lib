# Changelog

## [Unreleased] (Place WIP changes in this section until a release is done)

- [zxspectrum] Add the ZX Spectrum target for the FujiNet ZX Spectrum card
- [msx] NewDisk is NewDiskTypedBlocks, so CONFIG can ask for a blank, MSX-DOS 1 or Nextor disk; needs the fujinet-firmware that creates MSX disks
- [trs80m1] Add the TRS-80 Model I target for the FujiNet Model I card
- [s100] Add the S-100 target (s100-cpm), 8080 code for the FujiNet S-100 card
- [coco] network_has_proceed() recognizes the FujiDOS 1.1 bit-banger ROMs, and network_proceed() works on the fujiversal cart (needs fujinet-firmware #2577 and fujinet-bus-controller-firmware #57)
- [pmd85] network_bus_read() returns 0 when the READ itself fails instead of the requested length of zeros
- [pmd85] bus_ready() discards unread Becker data first, so bytes left from an earlier reply aren't taken as the ready answer
- [pmd85] fuji_read_directory() with FUJI_DIR_FLAG_ADDITIONAL_DATA, and so fuji_file_stat(), return the right file size
- `PARSER_IMAGE` parser mode, converting an image to screen data (needs fujinet-firmware #2717)
- network_image_parse() converts the image on an open channel to the screen data an option string describes, e.g. `format=atari-gr9;fit=contain`
- [adam] fuji_get_device_enabled_status() reports whether a drive is on (needs fujinet-firmware #2852)
- [adam] fuji_enable_device(), fuji_disable_device() and fuji_get_device_enabled_status() take a FUJI_DEVICEID_*, not only an AdamNet ID
- [adam] A command FujiNet refuses no longer waits out the reply timeout before failing
- [coleco] A network call the cart answers after 91 s is no longer taken for the next call's reply
- network_proceed() and network_has_proceed() link on every platform; without a proceed signal, network_proceed() returns true
- [atari5200] Boot a loaded ROM image with fuji_user_rom_status() and fuji_enable_user_rom(), as on NES and ColecoVision
- [apple2] Network calls work on the IIc Plus again (needs firmware 1.6.1 or later to use more than N1:)
- fuji_return_to_config() on every platform; it goes back to CONFIG on the Atari 5200 and returns false elsewhere

## [5.1.1] 2026-11-11

- [nes] Add the NES target for the FujiNet NES cartridge
- [nes][coleco] Boot a loaded ROM image with fuji_user_rom_status() and fuji_enable_user_rom(), as on CoCo and MSX
- [msx] fuji_enable_user_rom() keeps UNAPI resident, reaching the cartridge's IO window through its subslot; added fuji_set_cart_mode()
- [msx] UNAPI discovery finds and initializes the FujiNet ROM itself if a ROM that ran first left EXTBIO unhooked
- fuji_get_device_slots(), fuji_put_device_slots() and the host slot pair take a count that is an expression; CONFIG's `8+2` on Apple II transferred 306 bytes instead of 380
- [c64] FujiDirEntry.size is 32 bits, so fuji_file_stat() reports files of 64 KiB and up correctly (needs fujinet-firmware #2251)
- [c64] Read the status byte that each IEC transaction now returns; without it every reply is misread (needs fujinet-firmware #2253)
- [adam] fuji_wait_jiffies() counts display frames instead of CPU cycles; a 1 s wait took 1.2 s on hardware
- wait_jiffies() is now fuji_wait_jiffies() and takes a 16-bit count; fuji_sleep_ms() wraps it in milliseconds
- [msx] fuji_read_appkey() and fuji_write_appkey() link
- [pmd85] A jiffy is 1/50 s, matching the display; waits ran about 18% long
- [h89][model2] Each bus call drains stale reply bytes first; [h89] the SLIP sync gives up after 4096 bytes with no END
- [coleco] Add the ColecoVision target for the FujiNet Coleco cartridge
- [atari5200] Add the Atari 5200 target for the FujiNet 5200 cartridge
- [c64] The clock calls go to the clock, IEC device 29, instead of the FujiNet device, which refuses them (needs fujinet-firmware #2342)

## [5.1.0] 2026-10-27

- [msx] UNAPI works from a subslot and under MSX-DOS
- [h89] Add Heathkit H89 targets (h89-cpm, h89-hdos) using FujiBus over the 8255 PPI, port routines from Jeff Tranter's bring-up
- [h89] Don't reboot the ESP32 when the card is already set up
- [msx] network_bus_read/write use NETCMD_READ/NETCMD_WRITE
- [h89] Set up the 8255 after a reset even when EN reads high
- fuji_open_directory_filter() no longer sends stale bytes after the path as the filter, and accepts a NULL filter
- [adam][lynx][c64] network_write() splits a write that does not fit one bus packet instead of overrunning the packet
- [apple2][adam][lynx][c64][pmd85] Setting the WiFi network with fuji_set_ssid() works; it used to send a garbled network name and password, leaving the FujiNet unable to connect
- [coco][msx] fuji_enable_user_rom() boots the FujiNet cartridge's user ROM
- [h89] Port B is an input (mode word C2H), and every program sets up the 8255
- [adam] Commands FujiNet refuses after accepting them, such as an open, close, seek or write, now report the failure (needs fujinet-firmware #2205)
- [adam] The reply to a command that waits on the network, such as the status that sends an HTTP request, no longer times out
- [h89] Port A runs straight to the ESP32 (the card's 74LVC245 is gone): the H89 no longer drives DIR and /OE (needs fujinet-firmware #2232)
- [adam] fuji_copy_file() waits for a slow copy instead of reporting it failed after about 4 s
- wait_jiffies() is part of the library

## [5.0.0] 2026-10-09

fujinet-lib-experimental is merged into fujinet-lib.

### Architecture

- [all] Core functions are written once in shared code on top of a small per-platform bus layer
  (`fuji_bus_call()`), instead of being reimplemented for each platform (Chris Osborn)
- [all] Build system switched to MekkoGX makefiles; `make release` builds per-platform release zips (Chris Osborn)
- [all] Added `fujinet-version.h` with `FNLIB_VERSION_*` macros (Chris Osborn)
- [all] Added an integration test suite under `testing/`, built as one test disk per platform with a
  menu on Adam, CoCo and MS-DOS (Chris Osborn, Rich Stephens, delysio, Thom Cherryhomes)
- [all] `fn_device_error` removed (Chris Osborn)

### New platforms

- [msx] MSX, using UNAPI (Chris Osborn)
- [model2] TRS-80 Model II over FujiNet RS232 (Chris Osborn)
- [lynx] Atari Lynx (Shawn Jefferson, Chris Osborn)
- [msdos] Reworked to use the FujiNet RS232 INT F5h interface (FEP-004) (Chris Osborn)

### New features

- [all] QR code functions (Noah Burney, Rich Stephens)
- [all] `network_set_eol()` and the NETWORK_SET_EOL command (Chris Osborn)
- [all] `network_proceed()` to check for data or errors without a status command (Chris Osborn)
- [all] Network filesystem functions and more `network_` functions (Rich Stephens, Chris Osborn)
- [all] `PARSER_XML` parser mode (Rich Stephens)
- [all] Clock time format with hundredths of a second (Rich Stephens)
- [all] File copy waits for the copy to finish (Chris Osborn, Rich Stephens)
- [adam] App key and clock support (Chris Osborn, Rich Stephens)

### Fixes

- [apple2] `sp_status` sometimes failing (robjustice)
- [apple2] Clock hundredths (Rich Stephens)
- [atari] `fuji_scan_for_networks()` reply length (Chris Osborn)
- [coco] App key write and `fuji_set_directory_position()` (Rich Stephens)
- [adam] A NAKed app key read is treated as an empty key, and network reads use an explicit length (Rich Stephens)
- [msdos] Network read/write return 0 on failure (Chris Osborn)
- [all] Endian handling, `fuji_set_ssid()` and `fuji_create_new()` (Chris Osborn, Rich Stephens)

### Not yet ported

- [vic20] [plus4] have no 5.0 build yet; use 4.11.2 for these
- [apple2gs] Not ported yet; its build tools need a paid license
- [dragon] Dragon support was added to the 4.x code after 4.11.2 but has not been ported yet (wdathing)

## [4.11.2] 2026-06-11

- [c64] Fix compilation of broken host_prefix code by using malloc
- [all] Add logic to build to use the tagged version number in release build directly or git hash

## [4.11.1] 2026-06-11

- Version bump to fix the released files having wrong version number in 4.11.0

## [4.11.0] 2026-06-08

- [vic20] Add vic20 target (Thom Cherryhomes)
- [plus4] Add plus4 target (Thom Cherryhomes)
- [Adam] Fix build error for Adam target (Geoff Oltmans)
- [all] Implement Host prefix commands (Thom Cherryhomes)
- [Adam] Add missing response.h include, fix memcpy args (Chris Osborn)
- [msdos] Add appkey support [Eric Carr]
- [apple2] Update Network Device Channel handling. Move back to use standard SP calls and add extra ctrl command to switch the 
           active channel. Needs updated fujinet-firmware that supports the new ctrl command. If error from ctrl command, then
           defaults to Channel 1 [robjustice]

## [4.10.0] 2026-02-20

- [coco] Fix to network_http_set_channel_mode to fix json parsing (Thom Cherryhomes)
- [msdos] Fix msdos network return vals (Thom Cherryhomes)
- [adam/apple/coco/commodore/msdos/pmd85] Added fuji_generate_guid() method (Rich Stephens)
- [coco] Add clock_get_time for coco (Only supports SIMPLE_BINARY format) (Rich Stephens)

## [4.9.0] 2025-11-23

- [coco] Implemented fuji_copy_file (Rich Stephens)

## [4.8.3] 2025-11-23

- [coco] Add isprint debug function
- [msdos] fix return value and zero memory in network calls
- [coco/msdos] ensure network_json_query returns C string by nulling last char
- [coco] fix some includes
- [workflows] compile against fujinet-config as test

## [4.8.2] 2025-11-16

- [pmd85] Add back to targets list to generate library on release
- [coco] Fix bug in fuji_set_appkey_details that overwrote the first byte of data of a project that includes fujinet-lib
- [coco] Remove unneccesary makefile block for mac - make runs fine on mac
- [coco] Removed legacy -D_CMOC_VERSION_=1 CFLAG, which floods output with "macro redefined" warnings. CMOC already defines this.
- [build] Guarded hex_dump.c with flag `FN_LIB_DEBUG` which can be enabled via `application.mk`.
          Added additional docs to `README.md` to explain this.
          Added comments to top of `build.mk` to explain a little bit about paths that are included.
          Cosolidated the CFLAGS/ASMFLAGS inclusion in `build.mk` into common pattern.
          The fix included putting a space after the args in `compiler-cc65.mk` so it was separated from the parameter correctly.

## [4.8.1] 2025-11-01

- [coco] rollback dragon changes for dwread/write that broke coco. Dragon will need testing and future fix potentially by Eric Carr
- [coco] some dodgy changes for xcode on a mac so it compiles by Andy Diller

## [4.8.0] - 2025-10-30

- [atari] Fix bug in return status being marked ok after extended error 144
- [fuji] Add field for default timeout (fn_default_timeout), only currently useful for atari. sets timlo (which still defaults to $0F). set before doing any network of fuji device command
- [tests] updated unit testing to create minimal setup tests, added tests for above changes

## [4.7.9] - 2025-09-23

- [coco] CoCo: Fix fuji_set_directory_position (#41) [Rich Stephens]
- [release] Add random name generator to releases (#39) [Mark Fisher]

## [4.7.8] - 2025-09-23

- [release] Added github workflow to create PR artifacts and release on tag [FoxxTexx]
- [msdos] Fix MS-DOS compiling. (#36) [FozzTexx]
- [coco] Fixes to coco wifi functions, and to fujinet-fuji.h (#33) [Rich Stephens]
- [adam] Add fn_network support for Adam, merge with Thom's changes (#32) [geoffdaddy]
- [msdos] implement network. (#31) [Thomas Cherryhomes]
- [adam] Implement fuji adam (#30) [Thomas Cherryhomes]


## [4.7.7] - 2025-06-18

- [atari] Fix return codes from clock_get_time, clock_get_time_tz

## [4.7.6] - 2025-06-17

- [atari] add block reading mode for directories with _fuji_read_directory_block [Mark Fisher]
- [apple2] fix/refactor clock device and align with latest firmware changes
- [atari] fix/refactor clock device and align with latest firmware changes
- [atari] align apetime functionality with original intent with optional alternate TZ for some applications

## [4.7.5] - 2025-04-18

- [apple2] fix sp_init.s not checking all SP devices (HEAD -> main) [Mark Fisher]
- [coco] fix network_json_parse and network_json_query (upstream/main) [Jan Krupa]
- [pmd85] fix network_json_parse and network_json_query [Jan Krupa]
- [pmd85] forgotten network_read_nb() [Jan Krupa]
- [pmd85] add fuji_ and network_ functions for pmd85 target [Jan Krupa]
- Const needed in function declaration for network_http_set_channel_mode [Brad Colbert]
- [msdos] match changes upstream in INT F5 (register changes) [Thomas Cherryhomes]
- [msdos] first pass of fuji part of fn-lib. [Thomas Cherryhomes]
- [msdos] fix build.mk for more of watcom's watcomisms. [Thomas Cherryhomes]
- [msdos] include. [Thomas Cherryhomes]
- [msdos][fuji] base64_decode_compute [Thomas Cherryhomes]
- [msdos] add bus methods that talk via INT F5 [Thomas Cherryhomes]
- [apple2gs] Fix sp_control param count issue [Eric Le Bras]
- [coco] update error processing [Jan Krupa]
- [coco] fix compile errors, add missing "const" [Jan Krupa]
- Added 'const' to input parameter pointers. [Oliver Schmidt]
- [coco] update *_get_response functions [Jan Krupa]
- introduce zcc and pmd85 into makefiles [Jan Krupa]
- [apple2gs] optimize all bus and fn_clock calls to asm [Eric Le Bras]

## [4.7.4] - 2024-11-13

- [coco] fix data size for host/device slots when pushing back to FN
- [coco] improve CMOC portability, and fix coco build
- [coco] fixed some issues found while creating election app for coco
- [apple2/gs] Fixed code linting

Thanks to the contributions from Thom, Eric C and Eric LB for improvements and fixes.

## [4.7.3] - 2024-09-26

- [orca] Adds sp_find_device_type.asm and sp_find_fuji.asm, ORCA/M refactoring, improved memory usage, plus small enhancements to build.mk for apple2gs target.

## [4.7.2] - 2024-09-22

- [apple2] fix finding device bug that was breaking network id and not setting correct device id
- [clock apple2gs] fix clock implementation

I moved the apple2gs C code into the apple2 path, and tested apps against it.
Adds 160 bytes to the application vs ASM version, but does produce runnable applications.
This should now work with apple2gs.

## [4.7.1] - 2024-09-21

- [clock] add apple2gs clock implementation (untested)

## [4.7.0] - 2024-09-20

- [clock] a simple clock library to interface with FujiNet clock device with atari/apple2 (cc65) implementations

## [4.6.2] - 2024-09-15

- [apple2 bus] refactor all sp_get_xxx functions, moving common code into sp_find_device

## [4.6.1] - 2024-09-14

- [network atari] Small tweak to ensure translation byte not lost when performing open, using stack instead of tmp variable which may get corrupt
- [fuji apple2] Use "THE_FUJI" for fujinet device lookup instead of old hack for FUJI_DISK_0
- [SP apple2] Improved and shortened SmartPort apple2 code by going back to assembler, but also looking for devices by TYPE instead of name
  which removes some quite expensive string functions. Saved 256 bytes on a simple "appkey" application.

## [4.6.0] - 2024-09-01

- [network] Add network_http_post_bin function to allow sending binary data instead of text, allowing for 00 char to be sent.

## [4.5.3] - 2024-08-30

- network_read and network_read_nb will exit if there is a general error.
  network_read will set fn_bytes_read to the bytes read into the buffer so far, for client to decide what to do.

## [4.5.2] - 2024-08-25

- [atari] fuji_read_appkey no longer uses malloc, but requires the data buffer passed in to be at least 2 bytes larger than the keysize to work.

## [4.5.1] - 2024-08-24

- [atari] set dtimlo to 1 for appkey read, 2 for appkey write to reduce timeouts when reading / writing a new appkey
- [adam] initial implementations of network, no release

## [4.5.0] - 2024-08-08

- [apple2] send the network unit number with the payloads for network calls to allow for multiple network sub-devices on a SP network device
- [apple2] convert apple2 asm files to C for almost all network functions and bus calls

## [4.4.0] - 2024-07-28

- [cbm] Network Library first release for C64!

## [4.3.1] - 2024-06-30

- [network] fix network_unit return value

## [4.3.0] - 2024-06-30

- [cbm] Implement hash functions in commodore.
- Remove fuji-hash-length implementations from all platforms, as it doesn't work. fuji-hash-size is its replacement.
- [atari] fix appkey arrays/pointers
- [make] Use new makefile structure
- [coco] Use same makefiles as other targets
- [apple2] change sp_init/sp_dispatch to use self modifying code to fix page boundary issue and replace _sp_dispatch_fn for _sp_dispatch_address

## [4.2.0] - 2024-06-19

- Implement commodore fujinet-lib functions
- Add fuji_open_directory2 prototype for applications to send path and
  filter separately rather than in fixed 256 byte buffer with \0 delimiter. Used by CBM.
- Rework Hash API, provide simpler interface
- Fill in some COCO parameters in FUJI calls

## [4.1.4] - 2024-06-05

- Fix sp_init again! Thanks again to @shunkita for noticing I'd broken their update.

## [4.1.3] - 2024-06-03

- Fix sp_init to find any SP device with network device, skipping past any higher cards if they don't have it

## [4.1.2] - 2024-05-20

Bugfix:

- [apple2] fix sp_find_device to not stop on error devices when finding names (thanks Eric Carr)

## [4.1.1] - 2024-05-14

- Enhance build to produce target specific versions of the library, e.g. apple2enh from apple2 src.
  The appkey application was failing in apple2enh without the specific version of the library.

- [apple2] convert network_open src from asm to c

Bugfix:

- [apple] sp_read was incorrectly calling sp_open :scream:

## [4.1.0] - 2024-05-12

### AppKeys Changes

Appkeys have been redesigned for simpler usecases.
Using appkeys now involves first calling `fuji_set_appkey_details` to define the creator, appid, and key size.

Then you call either "fuji_appkey_read" and "fuji_appkey_write".
The old "open" phase is done internally by the API and not exposed.

Clients must provide a pointer for the read/write data buffer to read from and write to.
All structs have been removed in preference of calling functions with parameters directly.

There is a paramter for the appkey size, which is a placeholder for future changes to support larger key sizes
than just 64 bytes.

### [apple2] Asm to C

I've replaced most of the SmartPort asm bus code with C versions.

This makes it way easier to support. The ASM was getting quite tricky to follow, and I wrote the bloody thing.
The only one that shouldn't change to C is sp_dispatch, as it uses self modifying code techniques.

## [4.0.0] - 2024-05-06

- [appkey] Update signature of appkey functions to return bool instead of uint8_t
- [appkey] Change return values of appkey to indicate SUCCESS status to be consistent with other functions
- [hashing] All hashing/base64 functions have been updated similarly to return bool status of success instead of error

## [3.0.4] - 2024-05-05

- [apple2] Add appkey support (thanks Eric Carr)
- [cbm] Start of commodore support in fujinet
- [coco] Start of coco support

## [3.0.3] - 2024-04-02

Bugfix release:

- [apple2] fix network_status on apple2enh by setting y specifically
- replaced BUILD_APPLE2 and BUILD_ATARI in favor of cc65 macros __APPLE2__ and __ATARI__

## [3.0.2] - 2024-03-24

This should be considered the BASE 3 release.

- network_read signature changed to indicate the bytes fetched instead of status, and errors returned as negative
- network_json_query signature similarly changed
- added network_read_nb for non-blocking reads that only fetch up to the amount available in the buffer.
  It is up to the client to loop to fetch the total required rather than the library.

## [3.0.1] - 2024-03-19

This release has been removed, as starting with 3.0.2 the network_read signature has changed and I didn't want to bump to 4.0
given noone has used 3 yet. Sorry purists!

Complete Apple2 fuji device support for CONFIG.

- [apple2] fixes for mount_host_slot and mount_disk_image
- [apple2] don't call FN for get_device_enabled_status, as it's broken
- [apple2] add fuji_disable_device and fuji_enable_device implementations
- [apple2] fix control commands that were not setting the payload parameters
- [apple2] fix fuji_set_device_filename payload length

## [3.0.0] - 2024-03-18

This release has been removed, as starting with 3.0.2 the network_read signature has changed and I didn't want to bump to 4.0
given noone has used 3 yet. Sorry purists!

- Contains signature breaking changes for:
  - network_read, fuji_scan_for_networks, fuji_get_hsio_index, fuji_get_wifi_status, fuji_get_directory_position,
  - fuji_get_device_slots, fuji_get_host_slots
- The great rename fn_io_ to fuji_ to reflect device in FN being used, version bump to 3.0.0 to reflect huge name changes
- Made most fuji_ functions return success status rather than void.
- fuji routines to Apple2 - all but hashing/base64 and appkey stuff
- Add find methods for clock, cpm, modem, printer
- Clean up atari error handling

## [2.2.1] - 2024-02-21

- Renamed libs and archives to reflect name change from "fujinet-network" to "fujinet-lib"
- Libs are now "fujinet-{target}-{version}.lib
- Zips is now fujinet-lib-{target}-{version}.zip
- Header and include files are still fujinet-io.{h,inc} and fujinet-network.{h,inc} to represent their sub-function within fujinet-lib

## [2.2.0] - 2024-02-20

- Change signature of fn_io_mount_disk_image, and fn_io_mount_host_slot to return an error code, so all fn_io_mount* functions are consistent (fixes #2).
- [atari] fn_io_mount_disk_image returns error code from BUS
- [atari] fn_io_mount_host_slot returns error code from BUS
- [atari] added test cases for BUS errors for fn_io_mount_disk_image, fn_io_mount_host_slot, fn_io_mount_all

## [2.1.5] - 2024-01-07

### Fixed

- [apple2] sp_init multiple SP device detection (thanks @ShunKita)

## [2.1.4] - 2024-01-06

### Fixed

- [apple2] network_json_query removes any trailing CR/LF/0x9b in results as last character

### Changed

- [apple2] reduced payload memory from 1024 to 512.

## [2.1.3] - 2024-01-03

### Changed

- [apple2] sp_init looks from slot 7 down to 1 instead of up from 1 to 7
- [apple2] sp_init now additionally looks for an SP card WITH the network adapter on it, which should skip other installed SP devices
- [apple2] sp_init only runs once and stores network id, close no longer resets it.
- lots of tests fixed (cycle count errors mostly)
- add network_init to detect network errors early. Implemented on APPLE2, nop on atari.
  Note: network_open still checks if appropriate init has happened on apple, but network_init will do same thing first, and then open will use the results from init.

## [2.1.2] - 2024-01-03

### Changed

- network_read handles chunked and delayed loading, and is common cross platform C file
- refactored subdirectories of apple code in preparation for fn_io for apple2

## [2.1.1] - 2023-12-07

### Changed

- Set `_sp_network` after calling `sp_find_network` in apple2 so ioctl can work after finding a network without calling open

### Added

- Tests for network_http_* functions

## [2.1.0] - 2023-11-15

### Added

- Added network_http_add_header
- Added network_http_start_add_headers
- Added network_http_end_add_headers
- Added network_http_post
- Added network_http_put
- Added network_http_delete

- Combined fn_io.lib with fn_network.lib for single library

### Changed

- apple2 - Check if there are any devices before issuing DIB command in sp_find_device

## [2.0.0] - 2023-09-24

### Added

- Moved BDD src to separate project as it shared over multiple projects
- Added apple-single testing feature
- Added Smart Port emulator for feature tests to be able to run apple2 fujinet code
- Added network_open for apple2
- Added network_close for apple2
- Added network_status for apple2
- Added network_read for apple2
- Added network_write for apple2
- Added network_ioctl for apple2
- Create set of standard error codes that device specific values get converted to for both apple2 and atari
- Added network_json_query for atari and apple2
- Added network_json_parse for atari and apple2

Test applications that run on hardware can be found at <https://github.com/markjfisher/fujinet-network-lib-tests>
Unit tests are still run from testing/bdd-testing directory.

### Breaking

- network_status: add bw, c, err parameters
- network_open signature change: add mode

## [1.0.0] - 2023-09-24

### Added

- This changelog to instil a process of clean version documentation for the library.
- Common Makefile
- Initial implementations of atari functions:
  - network_close, network_open, network_read, network_write, network_status, network_ioctl
- cross platform BDD testing framework, atari implementation done, c64 skeleton created

## Notes

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

Use Added, Removed, Changed in triple headings.

Keep entries to lists and simple statements.
