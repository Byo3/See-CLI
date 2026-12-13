#pragma once
#include <iostream>
#include <string>
#include <string_view>
#include <vector>
#include <chrono>

namespace Term {
    constexpr const char* RESET  = "\033[0m";
    constexpr const char* RED    = "\033[1;31m";
    constexpr const char* GREEN  = "\033[1;32m";
    constexpr const char* YELLOW = "\033[1;33m";
    constexpr const char* GRAY   = "\033[1;37m";
    constexpr const char* BLUE   = "\033[1;34m";

} // namespace term

namespace error_menssages
{
    namespace invalid_directory
    {
        inline std::string_view INVALID_DIRECTORY_NAME         = 
            "[Invalid] The directory name. It should not be empty.";
        inline std::string_view INVALID_DIRECTORY_NAME_CHARS   = 
            "[Invalid] The directory name. It contains one of these invalid characters [\\/:*?\"<>|].";
        inline std::string_view INVALID_DIRECTORY_LENGTH       = 
            "[Invalid] the directory name exceeds 255 characters.";
    } // namespace InvalidDirectory
    namespace error_directory
    {
        inline std::string_view ERROR_DIRECTORY_ALREADY_EXISTS = 
            "[ERROR] The directory already exists.";
        inline std::string_view ERROR_DIRECTORY_PATH           = 
            "[ERROR] Invalid directory path.";
    } // namespace ErrorDirectory
} // namespace error_menssages

namespace operation_messages
{
    namespace info_messages
    {
        inline std::string_view INFO_DIRECTORY_CREATED = 
            "[INFO] Directory created successfully.";
        inline std::string_view INFO_DIRECTORY_REMOVED =
            "[INFO] Directory removed successfully.";
        inline std::string_view INFO_DIRECTORY_LISTED =
            "[INFO] Directory listed successfully.";
    } // namespace info_messages
} // namespace operation_messages

static inline std::string paint(const std::string_view& text, const char* term){
    return std::string(term) + std::string(text) + Term::RESET;
}


struct Directory
{
        enum class DirectoryType {ROOT, ROOTSUBDIRECTORY, SUBDIRECTORY};
        std::string name;
        std::string path;
        std::time_t last_modified;
        DirectoryType type;
        Directory(
            const std::string& directory_name,
            const std::string& directory_path,
            const DirectoryType& dictory_type
        );
        std::string validName(const std::string name);
        std::string validPath(const std::string path);
};

struct DirectoryManager
{
    DirectoryManager() = default;
    std::vector<Directory> directories;

    void addDirectory(const std::string& directory_name);
    void removeDirectory(const std::string& directoryPath);
    void showFiles(const std::string& directoryPath);
    std::vector<Directory> loadingDirectories();
};
