#include <iostream>
#include "src/directory.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>


int main() 
{
    std::filesystem::path cwd = std::filesystem::current_path() / "filename.txt";
    std::ofstream file(cwd.string());
    file.close();
    DirectoryManager directoryManager;
    directoryManager.addDirectory("fd");

    return 0;
}
