# EmbedKit_Abhay_Akhade

## Project Name

Ring Buffer Implementation in C

## Name

Abhay Akhade

## Description

This project is part of the Embedded Developer Fresher Assignment from
Embed Square Solutions Pvt. Ltd.

In this project, I implemented an 8-byte Ring Buffer (Circular Buffer)
using C programming. The buffer follows the FIFO (First In, First Out)
method.

The program supports: - Initializing the buffer - Writing one byte into
the buffer - Reading one byte from the buffer - Checking whether the
buffer is full or empty - Getting the number of bytes stored in the
buffer

The program also uses bitwise AND for circular index calculation instead
of the modulo operator. The buffer size is 8, which is a power of 2.

## Technologies Used

-   Programming language: C
-   C standard: C99
-   Compiler: GCC
-   Code editor: Visual Studio Code
-   Header files: `stdio.h`, `stdint.h`

## Project Files

-   `ringbuf.c` -- Contains the ring buffer implementation and the
    `main()` function used to demonstrate and test the operations.

## How to Compile

Open a terminal in the project folder and run:

``` bash
gcc -Wall -std=c99 ringbuf.c -o ringbuf
```

## How to Run

On Windows PowerShell:

``` powershell
.\ringbuf.exe
```

On Linux or macOS:

``` bash
./ringbuf
```

## Testing

The program demonstrates these test cases:

1.  Write 8 bytes into the buffer.
2.  Attempt to write another byte when the buffer is full.
3.  Read 3 bytes from the buffer.
4.  Write 3 new bytes into the freed positions.
5.  Read all remaining bytes.
6.  Attempt to read when the buffer is empty.

The program was compiled with `gcc -Wall -std=c99` and the above test
sequence ran successfully on the development system.

## Learning Outcome

Through this assignment, I practised C structures, arrays, pointers,
FIFO operations, buffer management, and bitwise operations.
