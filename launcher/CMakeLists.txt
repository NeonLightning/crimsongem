cmake_minimum_required(VERSION 3.20)
project(CrimsonGemLauncher LANGUAGES CXX)
find_package(Qt6 6.5 REQUIRED COMPONENTS Widgets)
find_package(SDL2 CONFIG REQUIRED)
add_executable(crimsongem-launcher tools/launcher.cpp)
target_compile_features(crimsongem-launcher PRIVATE cxx_std_20)
target_include_directories(crimsongem-launcher PRIVATE
  ../toolchain/psprism/runtime/src/host)
target_link_libraries(crimsongem-launcher PRIVATE Qt6::Widgets SDL2::SDL2)
set_target_properties(crimsongem-launcher PROPERTIES
  OUTPUT_NAME "Crimson Gem Saga Launcher"
  RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/../build/linux")

find_package(ZLIB REQUIRED)
add_executable(unpack-cso tools/unpack-cso.cpp)
target_link_libraries(unpack-cso PRIVATE Qt6::Core ZLIB::ZLIB)
set_target_properties(unpack-cso PROPERTIES
  RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/../build/linux/.support/bin")
