# Huffman File Compressor

A command-line file compressor written in C++ using the [Huffman coding](https://en.wikipedia.org/wiki/Huffman_coding) algorithm. It can compress and decompress binary files and prompts for the input and output paths at runtime.

## Features

- Byte-oriented compression and decompression
- Variable-length Huffman codes based on byte frequencies
- A single executable for both operations
- Interactive command-line interface

## Requirements

- A C++ compiler with C++11 support or newer
- A terminal on Linux, macOS, or Windows

## Build

From the repository directory, compile `main.cpp`:

```bash
g++ -std=c++11 -O2 main.cpp -o file-compressor
```

On Windows with an equivalent compiler, the executable can be named `file-compressor.exe`.

## Usage

Run the executable:

```bash
./file-compressor
```

Choose `1` to compress or `2` to decompress, then enter the input and output file paths when prompted.

```text
=== Huffman File Compressor (C++) ===
1. Compress a file
2. Decompress a file
Enter choice (1 or 2): 1
Enter input file path: document.txt
Enter output file path: document.huf
```

To decompress the resulting archive:

```text
=== Huffman File Compressor (C++) ===
1. Compress a file
2. Decompress a file
Enter choice (1 or 2): 2
Enter input file path: document.huf
Enter output file path: document-restored.txt
```

## File Format

The generated archive contains:

1. The number of unique bytes in the input
2. Each unique byte and its original frequency
3. The Huffman-encoded data

This format is specific to this project and is not a ZIP, GZIP, or other standard compressed-file format. Use the decompression option in this program to restore an archive.

## Example

```bash
# Build
g++ -std=c++11 -O2 main.cpp -o file-compressor

# Compress
./file-compressor
# Select 1 and provide "input.txt" and "input.huf"

# Decompress
./file-compressor
# Select 2 and provide "input.huf" and "restored.txt"
```

## Limitations

- The program is interactive; it does not currently accept command-line operation arguments.
- `.huf` is only a convention used in the examples; this implementation does not enforce a file extension.
- Empty files and the final partial byte in a compressed payload are not handled reliably.
- Keep the original frequency table intact inside the archive. An edited or corrupt archive may fail to decompress correctly.