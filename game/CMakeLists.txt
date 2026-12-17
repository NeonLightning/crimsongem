cmake_minimum_required(VERSION 3.20)
project(crimsongem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

file(GLOB PSPRECOMP_NATIVE_UNITY CONFIGURE_DEPENDS
  "${CMAKE_CURRENT_SOURCE_DIR}/src/generated/native_unity_*.cpp")
if(PSPRECOMP_NATIVE_UNITY)
  set(PSPRECOMP_GENERATED ${PSPRECOMP_NATIVE_UNITY}
    src/generated/dispatch.cpp)
else()
  file(GLOB PSPRECOMP_FUNCTIONS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/generated/func_*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/generated/shard_*.cpp")
  set(PSPRECOMP_GENERATED ${PSPRECOMP_FUNCTIONS}
    src/generated/dispatch.cpp)
endif()
file(GLOB PSPRECOMP_PATCHES CONFIGURE_DEPENDS
  "${CMAKE_CURRENT_SOURCE_DIR}/patches/*.cpp")

if(WIN32)
  set(PSPRECOMP_PLATFORM
    platform/windows/main.cpp
    platform/windows/platform.cpp)
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
  # Keep PSPrism output intact. Resolve resources beside the public executable.
  file(READ "platform/macos/main.cpp" entry)
  string(REPLACE "const auto resources = executable.parent_path();"
    "const auto resources = executable.parent_path() / \".support\";"
    entry "${entry}")
  file(CONFIGURE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/linux_main.cpp"
    CONTENT "${entry}" @ONLY)
  file(READ "platform/macos/platform.cpp" adapter)
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS platform/macos/platform.cpp platform/macos/main.cpp)
  set(dispatch "bool dispatch_import(State& state, std::uint32_t current_pc) {")
  string(REPLACE "${dispatch}" "${dispatch}
    const auto stub = current_pc - state.memory_base;
    if (stub == 0x9de58) crimsongem::skipIntro(state);
    if (stub == 0x9dda0) {
      note_cpu_import_dispatch(state);
      crimsongem::onPoll(state);
      const auto pad = state.gpr[4];
      refract::pspsdk::sceCtrlPeekBufferPositive(state);
      crimsongem::movieInput(state, pad);
      state.pc = state.gpr[31];
      return true;
    }
    if ((stub >= 0x9dfd8 && stub <= 0x9e048) || stub == 0x9de90) {
      note_cpu_import_dispatch(state);
      if (stub == 0x9de90) refract::pspsdk::sceKernelLockMutex(state);
      else state.gpr[2] = crimsongem::player.call(state,stub);
      state.pc=state.gpr[31];
      return true;
    }" adapter "${adapter}")
  file(CONFIGURE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/linux_platform.cpp"
    CONTENT "#include \"generated.hpp\"
#include \"player.hpp\"
${adapter}" @ONLY)
  set(PSPRECOMP_PLATFORM
    "${CMAKE_CURRENT_BINARY_DIR}/linux_main.cpp"
    "${CMAKE_CURRENT_BINARY_DIR}/linux_platform.cpp")
elseif(APPLE)
  set(PSPRECOMP_PLATFORM
    platform/macos/main.cpp
    platform/macos/platform.cpp)
else()
  message(FATAL_ERROR "No native platform adapter for ${CMAKE_SYSTEM_NAME}")
endif()

add_subdirectory(runtime)
add_executable(crimsongem
  ${PSPRECOMP_GENERATED}
  ${PSPRECOMP_PATCHES}
  ${PSPRECOMP_PLATFORM})
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
  set_target_properties(crimsongem PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/../..")
endif()
target_include_directories(crimsongem PRIVATE
  . include src/generated patches platform platform/linux)
target_link_libraries(crimsongem PRIVATE RengokuRuntime)
if(WIN32)
  set_target_properties(crimsongem PROPERTIES WIN32_EXECUTABLE TRUE)
endif()
if(MSVC)
  target_compile_options(crimsongem PRIVATE /W4 /EHsc /permissive-)
  target_compile_definitions(crimsongem PRIVATE _CRT_SECURE_NO_WARNINGS)
  if(WIN32)
    target_link_options(crimsongem PRIVATE /ENTRY:mainCRTStartup)
  endif()
else()
  target_compile_options(crimsongem PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(APPLE)
  set(PSPRECOMP_RESOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/src/generated/guest_image.bin
    ${CMAKE_CURRENT_SOURCE_DIR}/src/generated/relocations.bin)
  set_source_files_properties(${PSPRECOMP_RESOURCES} PROPERTIES
    MACOSX_PACKAGE_LOCATION Resources)
  target_sources(crimsongem PRIVATE ${PSPRECOMP_RESOURCES})
  set_target_properties(crimsongem PROPERTIES
    MACOSX_BUNDLE TRUE
    MACOSX_BUNDLE_BUNDLE_NAME "Crimson Gem Saga"
    MACOSX_BUNDLE_GUI_IDENTIFIER dev.psprecomp.crimsongem)
else()
  add_custom_command(TARGET crimsongem POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
      ${CMAKE_CURRENT_SOURCE_DIR}/src/generated/guest_image.bin
      $<TARGET_FILE_DIR:crimsongem>/.support/
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
      ${CMAKE_CURRENT_SOURCE_DIR}/src/generated/relocations.bin
      $<TARGET_FILE_DIR:crimsongem>/.support/)
endif()

rengoku_runtime_deploy(crimsongem)

target_link_libraries(RengokuRuntime PUBLIC SDL2_image SDL2_ttf)
