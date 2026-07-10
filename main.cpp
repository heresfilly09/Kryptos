#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>

#ifdef _WIN32
#include <windows.h>
#endif

// Magic bytes to identify if a file is already locked by FillyLocker
const std::string MAGIC_HEADER = "FILLYLOCKv1";

class Cryptor {
public:
    static bool LockFile(const std::string& filePath, const std::string& password) {
        if (IsLocked(filePath)) {
            std::cerr << "[!] Error: File is already locked.\n";
            return false;
        }

        std::vector<char> fileData = ReadFileBytes(filePath);
        if (fileData.empty()) return false;

        std::cout << "[*] Read " << fileData.size() << " bytes into memory.\n";
        
        // Encrypt the data in memory
        XorCipher(fileData, password);

        // Write magic header + encrypted data back to disk
        return WriteEncryptedFile(filePath, fileData);
    }

    static bool UnlockFile(const std::string& filePath, const std::string& password) {
        if (!IsLocked(filePath)) {
            std::cerr << "[!] Error: File is not locked by FillyLocker or is corrupted.\n";
            return false;
        }

        std::vector<char> encryptedData = ReadEncryptedData(filePath);
        if (encryptedData.empty()) return false;

        std::cout << "[*] Read " << encryptedData.size() << " encrypted bytes into memory.\n";

        // Decrypt the data in memory
        XorCipher(encryptedData, password);

        // Write decrypted data back to disk
        return WriteDecryptedFile(filePath, encryptedData);
    }

private:
    static void XorCipher(std::vector<char>& data, const std::string& key) {
        std::cout << "[*] Applying Bitwise XOR cipher in volatile memory...\n";
        size_t keyLen = key.length();
        for (size_t i = 0; i < data.size(); ++i) {
            data[i] ^= key[i % keyLen];
        }
    }

    static bool IsLocked(const std::string& filePath) {
        std::ifstream file(filePath, std::ios::binary);
        if (!file.is_open()) return false;

        std::vector<char> headerBuffer(MAGIC_HEADER.length());
        if (file.read(headerBuffer.data(), MAGIC_HEADER.length())) {
            std::string readHeader(headerBuffer.begin(), headerBuffer.end());
            return readHeader == MAGIC_HEADER;
        }
        return false;
    }

    static std::vector<char> ReadFileBytes(const std::string& filePath) {
        std::ifstream file(filePath, std::ios::binary | std::ios::ate);
        if (!file.is_open()) {
            std::cerr << "[!] Error: Could not open file for reading.\n";
            return {};
        }

        std::streamsize size = file.tellg();
        file.seekg(0, std::ios::beg);

        std::vector<char> buffer(size);
        if (file.read(buffer.data(), size)) {
            return buffer;
        }
        return {};
    }

    static std::vector<char> ReadEncryptedData(const std::string& filePath) {
        std::ifstream file(filePath, std::ios::binary | std::ios::ate);
        if (!file.is_open()) return {};

        std::streamsize totalSize = file.tellg();
        std::streamsize dataSize = totalSize - MAGIC_HEADER.length();
        
        file.seekg(MAGIC_HEADER.length(), std::ios::beg);

        std::vector<char> buffer(dataSize);
        if (file.read(buffer.data(), dataSize)) {
            return buffer;
        }
        return {};
    }

    static bool WriteEncryptedFile(const std::string& filePath, const std::vector<char>& data) {
        std::ofstream file(filePath, std::ios::binary | std::ios::trunc);
        if (!file.is_open()) {
            std::cerr << "[!] Error: Could not open file for writing.\n";
            return false;
        }

        std::cout << "[*] Injecting Magic Byte Header...\n";
        file.write(MAGIC_HEADER.c_str(), MAGIC_HEADER.length());
        
        std::cout << "[*] Flushing scrambled buffer to disk...\n";
        file.write(data.data(), data.size());
        
        return file.good();
    }

    static bool WriteDecryptedFile(const std::string& filePath, const std::vector<char>& data) {
        std::ofstream file(filePath, std::ios::binary | std::ios::trunc);
        if (!file.is_open()) {
            std::cerr << "[!] Error: Could not open file for writing.\n";
            return false;
        }

        std::cout << "[*] Restoring original binary structure...\n";
        file.write(data.data(), data.size());
        
        return file.good();
    }
};

int main(int argc, char* argv[]) {
    std::cout << "======================================\n";
    std::cout << "          FillyLocker v1.0            \n";
    std::cout << "  In-Memory XOR File Cryptography     \n";
    std::cout << "======================================\n\n";

    if (argc < 4) {
        std::cerr << "Usage: FillyLocker.exe <lock/unlock> <path_to_file> <password>\n";
        return 1;
    }

    std::string mode = argv[1];
    std::string targetFile = argv[2];
    std::string password = argv[3];

    if (mode == "lock") {
        std::cout << "[*] Initializing Lock Sequence...\n";
        if (Cryptor::LockFile(targetFile, password)) {
            std::cout << "\n[+] File successfully locked.\n";
        } else {
            std::cout << "\n[-] Lock operation failed.\n";
        }
    } 
    else if (mode == "unlock") {
        std::cout << "[*] Initializing Unlock Sequence...\n";
        if (Cryptor::UnlockFile(targetFile, password)) {
            std::cout << "\n[+] File successfully unlocked.\n";
        } else {
            std::cout << "\n[-] Unlock operation failed. (Wrong password or corrupted file)\n";
        }
    } 
    else {
        std::cerr << "[!] Invalid mode. Use 'lock' or 'unlock'.\n";
    }

    return 0;
}
