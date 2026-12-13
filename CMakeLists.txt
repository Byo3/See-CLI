cmake_minimum_required(VERSION 3.16)

project(SeeDirectories LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(SeeDirectories 
    main.cpp
    src/directory.cpp
    src/directory.hpp
    src/files.hpp
)

include(GNUInstallDirs)
install(TARGETS SeeDirectories
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
