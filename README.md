# Huffman File Compressor (C++)

A lightweight, command-line **lossless file compression and decompression tool** built in C++ using **Huffman Coding**. It reads any file in binary mode, assigns variable-length prefix codes based on character frequency, and packs bits into compact binary output files.

---

## Features

* **Lossless Compression & Decompression:** Restores the original file using a self-contained frequency table header.
* **Bit-Level Packing:** Buffers generated binary codes and writes packed 8-bit bytes instead of plain-text `'0'`/`'1'` strings.
* **Binary File Support:** Uses `ios::binary` for safe raw byte reading and writing across platforms.
* **Automatic Memory Cleanup:** Recursively frees all dynamically allocated Huffman Tree nodes after each operation.
* **Interactive CLI:** Simple terminal menu to choose between compressing and decompressing files.

---

## How It Works

### 1. Compression (`compressfile`)

1. Reads the input file byte-by-byte and builds a frequency map (`unordered_map<unsigned char, unsigned long long>`).
2. Builds a **Huffman Binary Tree** using a **Min-Heap** (`priority_queue` with a custom `Compare` functor).
3. Traverses the tree recursively (`generateCodes`) to assign shorter binary codes to frequent bytes (`0` for left, `1` for right).
4. Writes a header containing the number of unique characters (`mapSize`) followed by each `(character, frequency)` pair.
5. Re-reads the input file, concatenates binary codes into a buffer, packs every 8 bits into a single byte, and pads the final byte with trailing `0`s if needed.

### 2. Decompression (`decompressfile`)

1. Reads `mapSize` and reconstructs the exact frequency map from the file header.
2. Rebuilds the identical Huffman Tree from that frequency map.
3. Reads the compressed bytes bit-by-bit (from most significant bit to least significant bit), traversing left on `0` and right on `1`.
4. Whenever a leaf node is reached, writes its character to the output file and resets traversal back to the root.

---

## Data Structures & Complexity

* **Data Structures:** Binary Tree (`Node`), Min-Heap (`std::priority_queue`), Hash Map (`std::unordered_map`), Dynamic Array (`std::vector`), File Streams (`std::ifstream` / `std::ofstream`).
* **Time Complexity:**
  * Frequency Counting: $O(N)$ where $N$ is the file size in bytes.
  * Building Huffman Tree: $O(K \log K)$ where $K$ is the number of unique byte values ($K \le 256$).
  * Encoding / Decoding: $O(N \cdot L)$ where $L$ is the average code length.
* **Space Complexity:** $O(K)$ for the frequency map, Huffman tree, and code table.

---

## Project Structure

```text
huffman-file-compressor/
├── main.cpp      # C++ implementation (compression & decompression)
├── sample.txt    # Optional test file
└── README.md     # Project documentation
```

---

## Getting Started

### Prerequisites

* A C++ compiler supporting C++11 or later (e.g., `g++`, `clang++`, or MSVC).

### Compile & Run

```bash
# Compile
g++ -std=c++17 -O2 main.cpp -o huffman

# Run (Linux/macOS)
./huffman

# Run (Windows PowerShell)
.\huffman.exe
```

### Example Usage

```text
=== Huffman File Compressor (C++) ===
1. Compress a file
2. Decompress a file
Enter choice (1 or 2): 1
Enter input file path: sample.txt
Enter output file path: sample.huf
```

To restore the file:

```text
=== Huffman File Compressor (C++) ===
1. Compress a file
2. Decompress a file
Enter choice (1 or 2): 2
Enter input file path: sample.huf
Enter output file path: restored.txt
```

### Verify Output Integrity

* **Windows (PowerShell/CMD):**

  ```powershell
  fc.exe sample.txt restored.txt
  ```
* **Linux / macOS:**

  ```bash
  diff sample.txt restored.txt
  ```

---

## Future Improvements

* Print compression statistics (original size, compressed size, and percentage saved).
* Store `totalChars` in the header and stop decoding once `totalChars` bytes are written (prevents trailing padding bits from decoding into an extra character).
* Handle edge cases for empty files and single-unique-character files.
* Accept file paths via command-line arguments (`argv`).

---

## Author

**Labhay Jain**\
B.Tech (Mathematics & Computing), JIIT Sector 62, Noida\
[GitHub](https://github.com/labhay16) · [LinkedIn](https://www.linkedin.com/in/labhayjain/)
