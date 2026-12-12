Embedded C Assignment

**Name:** Shivali Gokhale

## Ring Buffer
I have implemented a circular buffer in C to store and read 8-bit data. The buffer has a fixed size of 8 bytes.

## Features
- Write multiple bytes into the buffer.
- Display the buffer count after each operation.
- Check full and empty buffer conditions.
- Handle write attempts when the buffer is full.
- Read data in FIFO order.
- Reuse freed buffer positions.
- Handle read attempts when the buffer is empty.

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
