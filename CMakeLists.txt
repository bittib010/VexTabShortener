cmake_minimum_required(VERSION 3.16)

project(vexTabShortener LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(vexTabShortener main.cpp)

include(GNUInstallDirs)
install(TARGETS vexTabShortener
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
