# Build do port e das ferramentas de assets (o decomp usa o toolchain do PS2 via decomp/tools/*.ps1, fora do CMake).
cmake_minimum_required(VERSION 3.20)
project(JusticeLeagueHeroesPort LANGUAGES C CXX)

set(CMAKE_C_STANDARD 99)
set(CMAKE_CXX_STANDARD 20)

option(JLH_BUILD_PORT "Compila o port nativo (port/)" OFF)

if(JLH_BUILD_PORT)
  message(FATAL_ERROR "O port ainda não existe: começa depois do decomp (ver port/README.md).")
endif()
