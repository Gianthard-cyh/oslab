# MyOS

MyOS is a RISC-V operating system project based on xv6-riscv architecture, designed for educational purposes.

## Features

MyOS implements core operating system functionalities on the RISC-V 64-bit architecture:

- **Kernel Architecture**: Monolithic kernel design running in Supervisor mode.
- **Bootloader**: Utilizes OpenSBI for hardware abstraction and booting.
- **Process Management**:
  - Preemptive multitasking.
  - Context switching and process scheduling.
  - Support for user-space processes.
- **Memory Management**:
  - Virtual memory support with SV39 paging.
  - Physical memory allocator.
  - Kernel and user address space separation.
- **Interrupts & Exceptions**:
  - Trap handling mechanism.
  - Timer interrupt support for process scheduling.
  - System call interface for user applications.
- **File System**:
  - **RAMFS**: A simple in-memory file system implementation.
  - Supports basic file operations without persistent storage.
- **User Space**:
  - ELF binary loading and execution.
  - Sample user applications:
    - init: The first user process.
    - hello_yield: Demonstrates process yielding.
    - hello_timer: Demonstrates timer interaction.

## Project Structure

The project is organized as follows:

- myos/src/kernel: Contains the kernel source code (process management, memory, traps, etc.).
- myos/src/user: Contains user-space applications and libraries.
- myos/src/common: Common utility functions.
- myos/include: Shared header files defining interfaces and data structures.
- opensbi: OpenSBI bootloader source code (used as a git submodule).

## Prerequisites

Before building and running the project, ensure you have the following tools installed:

- **XMake**: A modern C/C++ build utility.
- **RISC-V Toolchain**: iscv64-unknown-elf-gcc, iscv64-unknown-elf-ld, etc.
- **QEMU**: qemu-system-riscv64 for system emulation.

## Building

To build the kernel and user applications, simply run:

`ash
xmake
`

This command will compile the source code and generate the necessary binaries in myos/build.

## Running

To run the operating system in QEMU, use the un target:

`ash
xmake run
`

This will start QEMU with the compiled kernel and OpenSBI.

## Debugging

To debug the kernel using GDB:

1. **Configure build for debug mode**:
   `ash
   xmake f -m debug
   `

2. **Start QEMU in debug mode**:
   `ash
   xmake run
   `
   QEMU will start in a paused state and listen for GDB connections on port 1234. It will also attempt to launch GDB automatically.

3. **Manual GDB Connection** (if needed):
   If GDB doesn't start automatically or you want to connect manually:
   `ash
   riscv64-unknown-elf-gdb myos/build/kernel/kernel -ex 'target remote localhost:1234'
   `

## Notes

- The build system is configured in xmake.lua.
- OpenSBI is built as part of the process using its own Makefile invoked by xmake.
