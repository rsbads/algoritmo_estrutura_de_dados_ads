cmake_minimum_required(VERSION 4.3)
project(Pratica_4)

set(CMAKE_CXX_STANDARD 20)

add_executable(lista_ord lista_ord.cpp lista_ord.h)
add_executable(kth_largest kth_largest.cpp lista_ord.h)
add_executable(lista_perf lista_perf.cpp lista_ord.h)
add_executable(anagramas anagramas.cpp)

