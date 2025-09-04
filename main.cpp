#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <windows.h>

std::string author = "t.me/Bengamin_Button t.me/XillenAdapter";

class Antivirus {
private:
    std::vector<std::string> signatures;
public:
    Antivirus() {
        signatures = {"virus", "malware", "trojan", "backdoor"};
    }
    bool scanFile(const std::string& filename) {
        std::ifstream file(filename);
        if (!file) return false;
        std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
        for (const auto& sig : signatures) {
            if (content.find(sig) != std::string::npos) {
                return true;
            }
        }
        return false;
    }
    void scanDirectory(const std::string& path) {
        WIN32_FIND_DATAA findData;
        HANDLE hFind = FindFirstFileA((path + "\\*").c_str(), &findData);
        if (hFind != INVALID_HANDLE_VALUE) {
            do {
                if (!(findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
                    std::string fullPath = path + "\\" + findData.cFileName;
                    if (scanFile(fullPath)) {
                        std::cout << "Угроза обнаружена: " << fullPath << std::endl;
                    }
                }
            } while (FindNextFileA(hFind, &findData));
            FindClose(hFind);
        }
    }
};

int main(int argc, char* argv[]) {
    std::cout << author << std::endl;
    Antivirus av;
    if (argc < 2) {
        std::cout << "Использование: " << argv[0] << " <путь>" << std::endl;
        return 1;
    }
    std::cout << "Сканирование: " << argv[1] << std::endl;
    av.scanDirectory(argv[1]);
    std::cout << "Сканирование завершено." << std::endl;
    return 0;
}

