cmake_minimum_required(VERSION 4.3)
project(Pratica_7)

set(CMAKE_CXX_STANDARD 20)

add_executable(bst_avl bst_avl.cpp bst.cpp avl.cpp bst.h avl.h)
add_executable(tree_sort tree_sort.cpp bst.cpp avl.cpp bst.h avl.h)
add_executable(words words.cpp)
