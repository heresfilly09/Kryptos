#include <iostream>
#include <fstream>
#include <vector>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

const std::string HEADER = "KRYPTOS_1";

class Kryptos {
public:
    static bool Lock(const std::string& path, const std::string& key) {
        if (CheckStatus(path)) return false;

        std::vector<char> raw = ReadRaw(path);
        if (raw.empty()) return false;
        
        Mutate(raw, key);
        return WriteOut(path, raw, true);
    }

    static bool Unlock(const std::string& path, const std::string& key) {
        if (!CheckStatus(path)) return false;

        std::vector<char> enc = ReadEnc(path);
        if (enc.empty()) return false;

        Mutate(enc, key);
        return WriteOut(path, enc, false);
    }

private:
    static void Mutate(std::vector<char>& data, const std::string& key) {
        size_t len = key.length();
        for (size_t i = 0; i < data.size(); ++i) {
            data[i] ^= key[i % len];
        }
    }

    static bool CheckStatus(const std::string& path) {
        std::ifstream f(path, std::ios::binary);
        if (!f.is_open()) return false;

        std::vector<char> buf(HEADER.length());
        if (f.read(buf.data(), HEADER.length())) {
            std::string h(buf.begin(), buf.end());
            return h == HEADER;
        }
        return false;
    }

    static std::vector<char> ReadRaw(const std::string& path) {
        std::ifstream f(path, std::ios::binary | std::ios::ate);
        if (!f.is_open()) return {};

        std::streamsize s = f.tellg();
        f.seekg(0, std::ios::beg);

        std::vector<char> buf(s);
        if (f.read(buf.data(), s)) return buf;
        return {};
    }

    static std::vector<char> ReadEnc(const std::string& path) {
        std::ifstream f(path, std::ios::binary | std::ios::ate);
        if (!f.is_open()) return {};

        std::streamsize ts = f.tellg();
        std::streamsize ds = ts - HEADER.length();
        
        f.seekg(HEADER.length(), std::ios::beg);

        std::vector<char> buf(ds);
        if (f.read(buf.data(), ds)) return buf;
        return {};
    }

    static bool WriteOut(const std::string& path, const std::vector<char>& data, bool lock) {
        std::ofstream f(path, std::ios::binary | std::ios::trunc);
        if (!f.is_open()) return false;

        if (lock) {
            f.write(HEADER.c_str(), HEADER.length());
        }
        
        f.write(data.data(), data.size());
        return f.good();
    }
};

int main(int argc, char* argv[]) {
    if (argc < 4) return 1;

    std::string action = argv[1];
    std::string target = argv[2];
    std::string key = argv[3];

    if (action == "lock") {
        return Kryptos::Lock(target, key) ? 0 : 1;
    } 
    else if (action == "unlock") {
        return Kryptos::Unlock(target, key) ? 0 : 1;
    } 
    return 1;
}
