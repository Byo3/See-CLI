#include "directory.hpp"
#include <filesystem>
#include <stdexcept>
#include <iostream>
#include <string>
#include <chrono>

Directory::Directory(
    const std::string& directory_name, 
    const std::string& directory_path,
    const DirectoryType& directory_type) 
{
    name = validName(directory_name);
    path = validPath(directory_path);
    type = directory_type;
}

std::string Directory::validName(const std::string name)
{
    if (name.empty()) 
    {
        throw std::invalid_argument(
            paint(
                error_menssages::invalid_directory::INVALID_DIRECTORY_NAME,
                Term::YELLOW)
            );
    } 
    if (name.find_first_of("\\/:*?\"<>|") != std::string::npos) 
    {
        throw std::invalid_argument(
            paint(
                error_menssages::invalid_directory::INVALID_DIRECTORY_NAME_CHARS,
                Term::YELLOW)
            );
    }
    if (name.length() > 255) 
    {
        throw std::invalid_argument(
            paint(
                error_menssages::invalid_directory::INVALID_DIRECTORY_LENGTH,
                Term::YELLOW)
            );
    }
    if (name.find_first_of(".") == 0) 
    {
        throw std::invalid_argument(
            paint(
                error_menssages::invalid_directory::INVALID_DIRECTORY_NAME, 
                Term::YELLOW)
            );
    }
    return name;
}

std::string Directory::validPath(const std::string path)
{
    if (path.empty()) 
    {
        throw std::invalid_argument(
            paint(
                error_menssages::error_directory::ERROR_DIRECTORY_PATH, 
                Term::RED)
            );
    }
    if (!std::filesystem::exists(path)) 
    {
        throw std::invalid_argument(
            paint(
                error_menssages::error_directory::ERROR_DIRECTORY_PATH, 
                Term::RED)
            );
    }
    if (std::filesystem::is_directory(path)) 
    {
        
        throw std::invalid_argument(
            paint(
                error_menssages::error_directory::ERROR_DIRECTORY_PATH, 
                Term::RED)
            );
    }
    return path;
}

/** 
 * --------------------------------------------------
 *  DirectoryManager class implementation
 * --------------------------------------------------
 */
// Constructor implementation (if needed)

void DirectoryManager::addDirectory(const std::string& directory_name) 
{
    // It creates a directory showing and its path also
     std::filesystem::path abs_path = std::filesystem::absolute(directory_name);

    if(std::filesystem::exists(directory_name)) 
    {
        std::cout << "Path: " << abs_path.string() << "\n";
        throw std::invalid_argument(
            paint(
                error_menssages::error_directory::ERROR_DIRECTORY_ALREADY_EXISTS, 
                Term::RED)
            );
    } else {
        std::filesystem::create_directory(directory_name);
        std::cout << paint(
            std::string(operation_messages::info_messages::INFO_DIRECTORY_CREATED) + directory_name,
            Term::GREEN) << "\n";
    }
}

void DirectoryManager::removeDirectory(const std::string& directory_path)
{
    // It removes the directory and its content.
    std::filesystem::path abs_path = std::filesystem::absolute(directory_path);
    if (std::filesystem::exists(directory_path)) 
    {
        std::filesystem::remove_all(directory_path);
        std::cout << paint(
            std::string(operation_messages::info_messages::INFO_DIRECTORY_REMOVED) + directory_path, 
            Term::GREEN) << "\n";
        
    }
    else 
    {
        throw std::invalid_argument(
            paint(
                error_menssages::error_directory::ERROR_DIRECTORY_PATH, 
                Term::RED)
            );
    }
}

void DirectoryManager::showFiles(const std::string& directory_path)
{
    // It shows the directory's content
    std::cout << operation_messages::info_messages::INFO_DIRECTORY_LISTED << "\n";
    if (std::filesystem::exists(directory_path) && std::filesystem::is_directory(directory_path)) 
    {
        for (const auto& entry : std::filesystem::directory_iterator(directory_path)) 
        {
            if (std::filesystem::is_regular_file(entry.status())) 
            {
                std::cout << entry.path().filename() << std::endl;
            }
        }
    }
    else 
    {
        throw std::invalid_argument(
            paint(
                error_menssages::error_directory::ERROR_DIRECTORY_PATH, 
                Term::RED)
            );
    }
}

std::vector<Directory> DirectoryManager::loadingDirectories()
{
    // Load directories from the current working directory
    std::filesystem::path cwd = std::filesystem::current_path();
    for (const auto& entry : std::filesystem::directory_iterator(cwd)) 
    {
        if (std::filesystem::is_directory(entry.status())) 
        {
            std::string dir_name = entry.path().filename().string();
            std::string dir_path = entry.path().string();
            Directory dir(dir_name, dir_path, Directory::DirectoryType::SUBDIRECTORY);
            directories.push_back(dir);
        }
    }
    return directories;
}