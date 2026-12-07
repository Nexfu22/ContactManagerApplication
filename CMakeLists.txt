cmake_minimum_required(VERSION 3.20)
project(ContactManagerApplication LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(ContactManagerApplication
    main.cpp
    Contact_GX.h
    DoublyLinkedList_GX.h
    BST_GX.h
    HashTable_GX.h
    Trie_GX.h
    UndoStack_GX.h
    RecentlyViewedQueue_GX.h
    ContactManager_GX.h
)
