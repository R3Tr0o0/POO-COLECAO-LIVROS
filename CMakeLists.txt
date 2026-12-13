cmake_minimum_required(VERSION 3.16)
project(colecao_livros LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
option(BIBLIOTECA_BUILD_GUI "Compilar a interface Qt" ON)

set(AVISOS -Wall -Wextra -Wpedantic -Wshadow -Wold-style-cast -Wcast-align
    -Wconversion -Wsign-conversion -Wnon-virtual-dtor -Wdouble-promotion
    -Wformat=2 -Werror)

add_library(biblioteca src/item.cpp src/livro.cpp src/revista.cpp src/servico.cpp)
target_include_directories(biblioteca PUBLIC include)
target_compile_options(biblioteca PRIVATE ${AVISOS})

add_executable(biblioteca_terminal src/main.cpp src/terminal.cpp)
target_link_libraries(biblioteca_terminal PRIVATE biblioteca)
target_compile_options(biblioteca_terminal PRIVATE ${AVISOS})
if(MINGW)
    target_link_options(biblioteca_terminal PRIVATE -static -static-libgcc -static-libstdc++)
endif()

if(BIBLIOTECA_BUILD_GUI)
    find_package(Qt6 6.2 REQUIRED COMPONENTS Widgets)
    set(CMAKE_AUTOMOC ON)
    add_executable(biblioteca_gui src/gui_main.cpp src/janela.cpp include/biblioteca/janela.hpp)
    target_link_libraries(biblioteca_gui PRIVATE biblioteca Qt6::Widgets)
    target_compile_options(biblioteca_gui PRIVATE ${AVISOS})
endif()
