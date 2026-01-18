# xv6 File System Enhancements: Large Files & Encryption

This project involves deep modifications to the **xv6 File System (xv6-fs)**. The primary focus was increasing the maximum file size support through advanced indexing and implementing a kernel-level disk encryption system using the Caesar cipher.

## 🚀 Key Features

### 1. Large File Support (Double Indirect Nodes)
The standard xv6 file system has a strict limit on file size. I modified the `inode` and `dinode` structures to support **double indirect pointers**. 
- **Capacity increase**: From the original limit to $11 + 128 + (128 \times 128)$ blocks.
- **Reliability**: Fully integrated with the existing file system lifecycle (creation, reading, writing, and deletion).

### 2. Disk Encryption (Kernel-Level)
Implemented an integrated encryption layer within the system calls:
- **Automatic Encryption/Decryption**: The `read` and `write` system calls were modified to automatically encrypt data when writing to disk and decrypt it when reading, provided the file is flagged.
- **Caesar Cipher**: Uses a globally set integer key for the transformation of all ASCII characters.
- **Metadata Persistence**: The `major` attribute in the `inode` structure is used as a flag ($0$ for plain text, $1$ for encrypted) to ensure the system knows how to handle the data across reboots.

### 3. Advanced Console Control
Added a `setecho` feature that allows the terminal to hide sensitive input (e.g., when entering a secret key), replacing characters with `*`.

## 🛠 New System Calls

| System Call | Description |
| :--- | :--- |
| `int setkey(int key)` | Sets the global kernel-level encryption key. |
| `int setecho(int echo)` | Toggles console echo (input masking). |
| `int encr(int fd)` | Encrypts an existing file on disk. |
| `int decr(int fd)` | Decrypts an existing file on disk. |

## 💻 User Programs

The following utilities were developed to interact with the new kernel features:
- `blockwriter`: A stress-test tool that creates massive files (default 150 blocks) to verify double-indirect pointer logic.
- `setkey`: Used to update the encryption key. Supports a `--secret` flag to mask input.
- `encr` / `decr`: Command-line tools to encrypt or decrypt specific files or all files in a directory.

## 📦 Technical Details

- **Language**: C
- **Kernel Space**: Modified `fs.c`, `file.h`, `sysfile.c`, and `console.c`.
- **User Space**: Created new programs in `user/`.

## 🔧 Setup and Execution

1. **Clone and Build**:
   ```bash
   git clone https://github.com/YourUsername/xv6-fs-extended-encryption.git
   make qemu
