Embedded C Assignment

**Name:** Shivali Gokhale

## Ring Buffer
I have implemented a circular buffer in C to store and read 8-bit data. The buffer has a fixed size of 8 bytes.

## Features
- Initialize the buffer.
- Write one byte into the buffer.
- Read one byte from the buffer.
- Check the number of bytes stored.
- Check whether the buffer is full.
- Check whether the buffer is empty.
- Prevent overwriting data when the buffer is full.
- Handle read operation when the buffer is empty.

## Technologies Used
- Programming Language: C
- C Standard: C99
- Compiler: GCC
- Operating System: Windows 10 Pro
- Code Editor: Code::Blocks

## How to Compile
```bash
gcc -Wall -std=c99 ringbuf.c -o ringbuf
```
## How to Run
```bash
ringbuf.exe
```
