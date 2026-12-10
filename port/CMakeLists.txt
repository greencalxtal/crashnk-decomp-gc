# Crash Nitro Kart port (P0 scaffold): native build of the decompiled source.
#
# Separate from the matching GameCube build (configure.py + ninja): it compiles
# what is decompiled today with the host compiler, -DPORT, a force-included
# prelude, and links it with loud stubs for everything that is not.
#
#   cmake -S port -B build/port-x86-32 && cmake --build build/port-x86-32
#   ./build/port-x86-32/crashnk_port
#
# See port/README.md.
cmake_minimum_required(VERSION 3.16)
project(crashnk_port C CXX)

set(PORT_ARCH "x86-32" CACHE STRING "x86-32 (GameCube pointer layout) or host-dev (64-bit smoke build, NOT the real layout)")
set_property(CACHE PORT_ARCH PROPERTY STRINGS x86-32 host-dev)

find_package(Python3 REQUIRED COMPONENTS Interpreter)
get_filename_component(PORT_REPO "${CMAKE_CURRENT_SOURCE_DIR}/.." ABSOLUTE)

# --- architecture --------------------------------------------------------------
set(PORT_ARCH_FLAGS "")
set(PORT_ARCH_DEFS "")
if(PORT_ARCH STREQUAL "x86-32")
  set(PORT_ARCH_FLAGS -m32)
  # A 32-bit libc and libstdc++ are required: say what to install, do not guess.
  include(CheckCXXSourceCompiles)
  set(CMAKE_REQUIRED_FLAGS -m32)
  check_cxx_source_compiles("#include <cstdio>\n#include <cstdlib>\nint main(){ std::printf(\"%d\", (int)sizeof(void*)); return 0; }" PORT_HAVE_M32)
  unset(CMAKE_REQUIRED_FLAGS)
  if(NOT PORT_HAVE_M32)
    message(FATAL_ERROR
      "The 32-bit (-m32) C++ toolchain is missing.\n"
      "  Debian/Ubuntu: sudo apt install gcc-multilib g++-multilib   (libc6-dev-i386, lib32stdc++-*-dev)\n"
      "  Fedora:        sudo dnf install glibc-devel.i686 libstdc++-devel.i686\n"
      "  Arch:          sudo pacman -S lib32-glibc lib32-gcc-libs\n"
      "To only check that the scaffold compiles and links with the 64-bit host toolchain\n"
      "(NOT the GameCube layout): -DPORT_ARCH=host-dev")
  endif()
elseif(PORT_ARCH STREQUAL "host-dev")
  set(PORT_ARCH_DEFS PORT_HOST_DEV=1)
  message(WARNING "PORT_ARCH=host-dev: 64-bit smoke build, not the GameCube pointer layout")
else()
  message(FATAL_ERROR "PORT_ARCH must be x86-32 or host-dev")
endif()

# --- source list, generated from what is decompiled today ----------------------
set(PORT_GEN "${CMAKE_BINARY_DIR}/gen")
set(PORT_GEN_ARGS --out "${PORT_GEN}" --cxx "${CMAKE_CXX_COMPILER}" --cc "${CMAKE_C_COMPILER}")
if(PORT_ARCH_FLAGS)
  list(APPEND PORT_GEN_ARGS "--arch-flags=${PORT_ARCH_FLAGS}")
endif()
if(PORT_ARCH_DEFS)
  list(APPEND PORT_GEN_ARGS --define PORT_HOST_DEV)
endif()
message(STATUS "Generating the port source list (compile probe of every unit)")
execute_process(COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/gen_port.py" ${PORT_GEN_ARGS}
  RESULT_VARIABLE PORT_GEN_RESULT OUTPUT_VARIABLE PORT_GEN_OUT ERROR_VARIABLE PORT_GEN_ERR)
if(NOT PORT_GEN_RESULT EQUAL 0)
  message(FATAL_ERROR "gen_port.py failed:\n${PORT_GEN_OUT}\n${PORT_GEN_ERR}")
endif()
message(STATUS "${PORT_GEN_OUT}")
message(STATUS "Full report: ${PORT_GEN}/report.txt")
include("${PORT_GEN}/sources.cmake")
# Re-run the generator when the decompiled sources change.
file(GLOB_RECURSE PORT_WATCH CONFIGURE_DEPENDS "${PORT_REPO}/src/ig/*" "${PORT_REPO}/src/rel/*"
     "${PORT_REPO}/config/GCNE7D/twins.txt")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${PORT_WATCH}
  "${PORT_REPO}/config/GCNE7D/twins.txt" "${PORT_REPO}/port/tools/gen_port.py")

# --- the decompiled game code ----------------------------------------------------
set(PORT_PRELUDE "${CMAKE_CURRENT_SOURCE_DIR}/include/port_prelude.h")
add_library(port_game OBJECT ${PORT_SOURCES})
target_compile_options(port_game PRIVATE ${PORT_ARCH_FLAGS} ${PORT_CXX_FLAGS} -g -O1 -include "${PORT_PRELUDE}")
target_include_directories(port_game PRIVATE "${PORT_INC_OVERLAY}")
target_compile_definitions(port_game PRIVATE ${PORT_DEFINES} ${PORT_ARCH_DEFS})
set_target_properties(port_game PROPERTIES LINKER_LANGUAGE CXX POSITION_INDEPENDENT_CODE OFF)

# --- port runtime and main ----------------------------------------------------------
add_library(port_rt OBJECT src/port_runtime.c)
target_compile_options(port_rt PRIVATE ${PORT_ARCH_FLAGS} -g -O1 -fno-strict-aliasing -include "${PORT_PRELUDE}")
target_include_directories(port_rt PRIVATE include)
target_compile_definitions(port_rt PRIVATE ${PORT_DEFINES} ${PORT_ARCH_DEFS})

add_library(port_main OBJECT src/main.cpp src/ig_object.cpp)
target_compile_options(port_main PRIVATE ${PORT_ARCH_FLAGS} -std=gnu++17 -fno-exceptions -fno-rtti -g -O1 -Wall -include "${PORT_PRELUDE}")
target_include_directories(port_main PRIVATE include "${PORT_INC_OVERLAY}")
target_compile_definitions(port_main PRIVATE ${PORT_DEFINES} ${PORT_ARCH_DEFS})

# --- stubs: every undefined symbol of the objects above, found after compiling ----
set(PORT_STUBS_C "${CMAKE_BINARY_DIR}/stubs.c")
# 600+ objects with long paths: pass them in a file, not on the command line
file(GENERATE OUTPUT "${CMAKE_BINARY_DIR}/objects.txt"
     CONTENT "$<JOIN:$<TARGET_OBJECTS:port_game>,\n>\n$<JOIN:$<TARGET_OBJECTS:port_rt>,\n>\n$<JOIN:$<TARGET_OBJECTS:port_main>,\n>\n")
add_custom_command(
  OUTPUT "${PORT_STUBS_C}" "${CMAKE_BINARY_DIR}/stubs.txt"
  COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/gen_stubs.py"
          --out "${PORT_STUBS_C}" --report "${CMAKE_BINARY_DIR}/stubs.txt"
          --cxx "${CMAKE_CXX_COMPILER}" "--arch-flags=${PORT_ARCH_FLAGS}"
          --objects-file "${CMAKE_BINARY_DIR}/objects.txt"
  # The object files, not the object-library targets: a target dependency does
  # not order this command after the compilations, so a newly added unit could
  # still be missing from the stub list (duplicate definitions at link).
  DEPENDS $<TARGET_OBJECTS:port_game> $<TARGET_OBJECTS:port_rt> $<TARGET_OBJECTS:port_main>
          "${CMAKE_CURRENT_SOURCE_DIR}/tools/gen_stubs.py"
          "${PORT_REPO}/config/GCNE7D/symbols.txt" "${PORT_REPO}/config/GCNE7D/symbols_rel.txt"
  COMMENT "Generating trap stubs for undefined symbols"
  VERBATIM)
add_library(port_stubs OBJECT "${PORT_STUBS_C}")
# The custom command above depends on the object *files* of the other targets
# (so the stub list is complete), which only works once those targets are
# built: order them explicitly or a parallel clean build runs the generator
# before any object exists.
add_dependencies(port_stubs port_game port_rt port_main)
target_compile_options(port_stubs PRIVATE ${PORT_ARCH_FLAGS} -g -O0 -w)
target_include_directories(port_stubs PRIVATE include)

add_executable(crashnk_port $<TARGET_OBJECTS:port_game> $<TARGET_OBJECTS:port_rt>
               $<TARGET_OBJECTS:port_main> $<TARGET_OBJECTS:port_stubs>)
set_target_properties(crashnk_port PROPERTIES LINKER_LANGUAGE CXX)
target_link_options(crashnk_port PRIVATE ${PORT_ARCH_FLAGS} -no-pie)
target_link_libraries(crashnk_port PRIVATE m)
