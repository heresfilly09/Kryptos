# Kryptos

Volatile-memory XOR file cryptography module. 

Kryptos is a lightweight, low-level C++ utility designed to apply bitwise XOR transformations to files directly in memory. It prevents sensitive data from touching the disk in plaintext during the encryption/decryption phase by injecting a custom identification header and overwriting the physical sector in a single pass. 

Built with zero dependencies to run silently via CLI.

## Compilation

Requires a standard C++17 compiler (MSVC, GCC, or Clang). 

**MSVC:**
```cmd
cl.exe /O2 main.cpp /Fe:Kryptos.exe
```

**GCC/MinGW:**
```bash
g++ -O3 main.cpp -o Kryptos.exe
```

## Usage

Kryptos operates entirely silently via arguments. 

```bash
# Lock a file
Kryptos.exe lock <target_file> <key>

# Unlock a file
Kryptos.exe unlock <target_file> <key>
```

### Example
```bash
Kryptos.exe lock database.db "super_secret_key_123"
```
