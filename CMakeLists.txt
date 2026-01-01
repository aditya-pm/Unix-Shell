cmake_minimum_required(VERSION 3.16)
project(adishell C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# compiler warnings
if (CMAKE_C_COMPILER_ID MATCHES "Clang|GNU")
    add_compile_options(-Wall -Wextra -Werror -g)
endif()

include_directories(include)

# collect all .c files from src/
file(GLOB SRC_FILES CONFIGURE_DEPENDS
     src/*.c
)

add_executable(adishell ${SRC_FILES})
