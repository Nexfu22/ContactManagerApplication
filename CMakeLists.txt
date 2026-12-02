cmake_minimum_required(VERSION 4.3)
project(untitled1)

set(CMAKE_CXX_STANDARD 20)

add_executable(untitled1 main.cpp
        Contact_GX.h
        DoublyLinkedList_GX.h
        BST_GX.h)
target_compile_options(untitled1 PRIVATE -g -fsanitize=address)
target_link_options(untitled1 PRIVATE -fsanitize=address)