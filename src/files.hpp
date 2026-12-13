#pragma once
#include <iostream>
#include <string>
#include <chrono>

namespace error_menssages
{
    const std::string INVALID_FILE_NAME      = "Invalid file name.";
    const std::string INVALID_FILE_EXTENSION = "Invalid file extension.";
    const std::string INVALID_FILE_PATH      = "Invalid file path.";
} // namespace error_menssages

struct File
{
    std::string file_name;
    std::string file_path;
    std::string file_extension;
    std::chrono::system_clock::time_point last_modified;

    File(const std::string& name,
        const std::string& path,
        const std::string& extension)
    {
        //Checks if the name, extension and path are valid.
        validName(name);
        validExtension(extension);
        validPath(path);
        /**
         * The actual  data members are initialized using 
         * separate setter methods after ensure that the values are valid.
         */
    };
    bool validName(const std::string& name);
    bool validExtension(const std::string& extension);
    bool validPath(const std::string& path);
};

struct FileMethods : File
{
    void addFile();
    void removeFile(const std::string& filePath);
    void showFileInfo(const File file) const
    {
        std::cout << "File Name: " << file.file_name << "\n";
        std::cout << "File Path: " << file.file_path << "\n";
        std::cout << "File Extension: " << file.file_extension << "\n";
        std::cout << "Last Modified: " << 
        std::chrono::system_clock::to_time_t(file.last_modified) << "\n";
    }
    std::time_t getLastModifiedTime(const std::string& fileName);
};
