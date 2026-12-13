cmake_minimum_required(VERSION 3.16)
project(colecao_livros LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(AVISOS -Wall -Wextra -Wpedantic -Wshadow -Wold-style-cast -Wcast-align
    -Wconversion -Wsign-conversion -Wnon-virtual-dtor -Wdouble-promotion
    -Wformat=2 -Werror)

add_library(biblioteca src/item.cpp src/livro.cpp src/revista.cpp src/servico.cpp)
target_include_directories(biblioteca PUBLIC include)
target_compile_options(biblioteca PRIVATE ${AVISOS})

add_executable(biblioteca_terminal src/main.cpp)
target_link_libraries(biblioteca_terminal PRIVATE biblioteca)
target_compile_options(biblioteca_terminal PRIVATE ${AVISOS})
if(MINGW)
    target_link_options(biblioteca_terminal PRIVATE -static -static-libgcc -static-libstdc++)
endif()
