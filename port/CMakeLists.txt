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

set(PORT_ARCH "x86-32" CACHE STRING "x86-32 (GameCube pointer layout), host-dev (64-bit smoke build, NOT the real layout) or vita-arm (PS Vita ELF, needs the VitaSDK toolchain)")
set_property(CACHE PORT_ARCH PROPERTY STRINGS x86-32 linux-arm host-dev vita-arm)

find_package(Python3 REQUIRED COMPONENTS Interpreter)
get_filename_component(PORT_REPO "${CMAKE_CURRENT_SOURCE_DIR}/.." ABSOLUTE)

# --- architecture --------------------------------------------------------------
set(PORT_ARCH_FLAGS "")
set(PORT_ARCH_DEFS "")
set(PORT_NO_X86_SSE FALSE)
if(PORT_ARCH STREQUAL "x86-32")
  # GameCube aligns double and 64-bit integers to 8 inside structs; i386 to 4.
  set(PORT_ARCH_FLAGS -m32 -malign-double -fno-omit-frame-pointer)
  # A caller that declares a struct return is left 4 bytes off (tools/x86-as/as), so
  # no function may trust the incoming stack to be aligned for SSE.
  add_compile_options(-mincoming-stack-boundary=2)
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
elseif(PORT_ARCH STREQUAL "linux-arm")
  # ARMv7 Linux build of the Vita CPU, run under qemu-arm (PLAN.md P4):
  #   -DCMAKE_C_COMPILER=arm-linux-gnueabihf-gcc -DCMAKE_CXX_COMPILER=arm-linux-gnueabihf-g++
  set(PORT_ARCH_FLAGS -march=armv7-a -mfpu=neon -mfloat-abi=hard -fsigned-char) # mwcc: -char signed
  set(PORT_NO_X86_SSE TRUE)
elseif(PORT_ARCH STREQUAL "host-dev")
  set(PORT_ARCH_DEFS PORT_HOST_DEV=1)
  message(WARNING "PORT_ARCH=host-dev: 64-bit smoke build, not the GameCube pointer layout")
elseif(PORT_ARCH STREQUAL "vita-arm")
  # The compiler comes from the VitaSDK toolchain file, not from this file:
  #   cmake -S port -B build/port-vita -DPORT_ARCH=vita-arm \
  #       -DCMAKE_TOOLCHAIN_FILE=$VITASDK/share/vita.toolchain.cmake
  if(NOT CMAKE_CXX_COMPILER MATCHES "arm-vita-eabi")
    message(FATAL_ERROR
      "PORT_ARCH=vita-arm needs the VitaSDK toolchain, e.g.\n"
      "  cmake -S port -B build/port-vita -DPORT_ARCH=vita-arm \\\n"
      "      -DCMAKE_TOOLCHAIN_FILE=$ENV{VITASDK}/share/vita.toolchain.cmake")
  endif()
  set(PORT_ARCH_FLAGS -march=armv7-a -mfpu=neon -mfloat-abi=hard -fsigned-char)
  set(PORT_ARCH_DEFS PORT_VITA=1)
  set(PORT_NO_X86_SSE TRUE)
else()
  message(FATAL_ERROR "PORT_ARCH must be x86-32, linux-arm, host-dev or vita-arm")
endif()

# --- source list, generated from what is decompiled today ----------------------
set(PORT_GEN "${CMAKE_BINARY_DIR}/gen")
set(PORT_GEN_ARGS --out "${PORT_GEN}" --cxx "${CMAKE_CXX_COMPILER}" --cc "${CMAKE_C_COMPILER}")
string(JOIN " " PORT_ARCH_FLAGS_STR ${PORT_ARCH_FLAGS})
if(PORT_ARCH_FLAGS)
  list(APPEND PORT_GEN_ARGS "--arch-flags=${PORT_ARCH_FLAGS_STR}")
endif()
if(PORT_NO_X86_SSE)
  list(APPEND PORT_GEN_ARGS --no-x86-sse)
endif()
foreach(def ${PORT_ARCH_DEFS})
  list(APPEND PORT_GEN_ARGS "--define=${def}")
endforeach()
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
     "${PORT_REPO}/src/auto/*" "${PORT_REPO}/src/png/*" "${PORT_REPO}/src/zlib/*"
     "${PORT_REPO}/src/cri/*" "${PORT_REPO}/src/sdk/*" "${PORT_REPO}/src/runtime/*"
     "${PORT_REPO}/config/GCNE7D/twins.txt")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${PORT_WATCH}
  "${PORT_REPO}/config/GCNE7D/twins.txt" "${PORT_REPO}/port/tools/gen_port.py")

# --- the decompiled game code ----------------------------------------------------
set(PORT_PRELUDE "${CMAKE_CURRENT_SOURCE_DIR}/include/port_prelude.h")
add_library(port_game OBJECT ${PORT_SOURCES})
target_compile_options(port_game PRIVATE ${PORT_ARCH_FLAGS} ${PORT_CXX_FLAGS} -g -O1 -include "${PORT_PRELUDE}")
target_include_directories(port_game PRIVATE "${PORT_INC_OVERLAY}")
# the CRI units include "include/cri_*.h" and "cri_*.h"
target_compile_options(port_game PRIVATE "SHELL:-idirafter ${PORT_REPO}" "SHELL:-idirafter ${PORT_REPO}/include")
target_compile_definitions(port_game PRIVATE ${PORT_DEFINES} ${PORT_ARCH_DEFS})
if(PORT_ARCH STREQUAL "x86-32")
target_compile_options(port_game PRIVATE -B${CMAKE_CURRENT_SOURCE_DIR}/tools/x86-as/)
endif()
if(PORT_NO_X86_SSE)
  # Anchors address a unit's .bss without its symbol, past the retail-layout block.
  target_compile_options(port_game PRIVATE -fno-section-anchors)
  # PowerPC returns every struct through a pointer; ARM returns one of a word, or
  # of floats, in registers. Declarations that spell the pointer out must agree.
  target_compile_options(port_game PRIVATE -fpcc-struct-return)
endif()
set_target_properties(port_game PROPERTIES LINKER_LANGUAGE CXX POSITION_INDEPENDENT_CODE OFF)

# --- port runtime and main ----------------------------------------------------------
# OSAlloc.c is the decompiled SDK heap, built against port/include/sdk.
add_library(port_rt OBJECT src/port_runtime.c src/gc_replacements.c "${PORT_REPO}/src/sdk/os/OSAlloc.c")
target_compile_options(port_rt PRIVATE ${PORT_ARCH_FLAGS} -g -O1 -fno-strict-aliasing -include "${PORT_PRELUDE}")
target_include_directories(port_rt PRIVATE include include/sdk)
target_compile_definitions(port_rt PRIVATE ${PORT_DEFINES} ${PORT_ARCH_DEFS})

add_library(port_main OBJECT src/main.cpp src/ig_object.cpp src/msl_heap.cpp src/arena_host.cpp src/os_host.cpp src/dvd_host.cpp src/audio_host.cpp src/gx_host.cpp)
target_compile_options(port_main PRIVATE ${PORT_ARCH_FLAGS} -std=gnu++17 -fno-exceptions -fno-rtti -g -O1 -Wall -include "${PORT_PRELUDE}")
target_include_directories(port_main PRIVATE include "${PORT_INC_OVERLAY}")
target_compile_definitions(port_main PRIVATE ${PORT_DEFINES} ${PORT_ARCH_DEFS})

# The game's own GX library (gen_port.py, GX_UNITS).
add_library(port_gx OBJECT ${PORT_GX_SOURCES})
target_compile_options(port_gx PRIVATE ${PORT_ARCH_FLAGS} ${PORT_CXX_FLAGS} -g -O1 -include "${PORT_PRELUDE}")
target_include_directories(port_gx PRIVATE "${PORT_GX_INC}" "${PORT_REPO}/include/sdk" "${PORT_REPO}/include")
target_compile_definitions(port_gx PRIVATE ${PORT_DEFINES} ${PORT_ARCH_DEFS})

# The renderer behind it: VGX (Unlicense), from a checkout that is not part of
# this repository. Without it the GX stream is dropped.
set(PORT_VGX_DIR "" CACHE PATH "platform/ directory of a galaxy-vita checkout (its vgx/ renderer)")
if(PORT_VGX_DIR)
  file(GLOB PORT_VGX_SOURCES CONFIGURE_DEPENDS "${PORT_VGX_DIR}/vgx/src/*.cpp")
  if(NOT PORT_VGX_SOURCES)
    message(FATAL_ERROR "PORT_VGX_DIR=${PORT_VGX_DIR} has no vgx/src/*.cpp")
  endif()
  # PORT_GL draws with Mesa through EGL, without a window; else the null back end.
  option(PORT_GL "Draw with OpenGL ES (host builds)" OFF)
  if(PORT_GL)
    list(FILTER PORT_VGX_SOURCES EXCLUDE REGEX "/vgx_backend_null\\.cpp$")
    list(APPEND PORT_VGX_SOURCES "${PORT_VGX_DIR}/vgx/host/vgx_host_egl.cpp")
    set(PORT_KHR_INCLUDE "" CACHE PATH "directory with EGL/, GLES2/ and KHR/ when they are not installed")
    set(PORT_GL_LIBDIR "" CACHE PATH "directory with libEGL.so.1 and libGLESv2.so.2 when they are not installed")
  else()
    list(FILTER PORT_VGX_SOURCES EXCLUDE REGEX "/vgx_backend_gl\\.cpp$")
  endif()
  # The game keeps vertex colours as 0xRRGGBBAA words; VGX reads the bytes of an
  # indexed RGBA8 colour in memory order. Build a copy that reads the host word.
  set(vgx_state "${PORT_VGX_DIR}/vgx/src/vgx_state.cpp")
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${vgx_state}")
  file(READ "${vgx_state}" text)
  foreach(edit
      "default: o[0] = s[0]; o[1] = s[1]; o[2] = s[2]; o[3] = s[3]; break;|default: { const uint32_t v = rd32(s, le); o[0] = v >> 24; o[1] = v >> 16; o[2] = v >> 8; o[3] = v; break; }"
      "if (a.type == 5) a.fn = a.fnx[0] = a.fnx[1] = kRgba8Fn[im];|if (a.type == 5) a.fn = a.fnx[0] = kRgba8Fn[im];"
      "if (a.type == 5) { // RGBA8|if (a.type == 5 && !le) { // RGBA8")
    string(FIND "${edit}" "|" bar)
    string(SUBSTRING "${edit}" 0 ${bar} old)
    math(EXPR bar "${bar} + 1")
    string(SUBSTRING "${edit}" ${bar} -1 new)
    string(FIND "${text}" "${old}" at)
    if(at EQUAL -1)
      message(FATAL_ERROR "vgx_state.cpp changed: update the vertex colour patch")
    endif()
    string(REPLACE "${old}" "${new}" text "${text}")
  endforeach()
  file(CONFIGURE OUTPUT "${CMAKE_BINARY_DIR}/vgx_state.cpp" CONTENT "${text}" @ONLY)
  list(REMOVE_ITEM PORT_VGX_SOURCES "${vgx_state}")
  list(APPEND PORT_VGX_SOURCES "${CMAKE_BINARY_DIR}/vgx_state.cpp")
  add_library(port_vgx STATIC ${PORT_VGX_SOURCES})
  target_compile_options(port_vgx PRIVATE ${PORT_ARCH_FLAGS} -std=gnu++20 -O2 -fno-exceptions -fno-rtti -w
                         "SHELL:-idirafter ${PORT_VGX_DIR}/include")
  target_include_directories(port_vgx PUBLIC "${PORT_VGX_DIR}/vgx/src" "${PORT_VGX_DIR}/vgx/third_party" ${PORT_KHR_INCLUDE})
  set_source_files_properties(src/gx_host.cpp PROPERTIES COMPILE_DEFINITIONS PORT_VGX=1
    COMPILE_OPTIONS "-std=gnu++20;-w;-I${PORT_VGX_DIR}/vgx/src;-I${PORT_VGX_DIR}/vgx/third_party;-idirafter;${PORT_VGX_DIR}/include")
endif()

# --- stubs: every undefined symbol of the objects above, found after compiling ----
# Two object lists: the data generator runs on the compiled game/runtime/main
# objects, the stub generator runs on those plus the generated data objects
# (so a symbol only the data references still gets a stub).
file(GENERATE OUTPUT "${CMAKE_BINARY_DIR}/objects-base.txt"
     CONTENT "$<JOIN:$<TARGET_OBJECTS:port_game>,\n>\n$<JOIN:$<TARGET_OBJECTS:port_rt>,\n>\n$<JOIN:$<TARGET_OBJECTS:port_main>,\n>\n$<JOIN:$<TARGET_OBJECTS:port_gx>,\n>\n")
file(GENERATE OUTPUT "${CMAKE_BINARY_DIR}/objects.txt"
     CONTENT "$<JOIN:$<TARGET_OBJECTS:port_game>,\n>\n$<JOIN:$<TARGET_OBJECTS:port_rt>,\n>\n$<JOIN:$<TARGET_OBJECTS:port_main>,\n>\n$<JOIN:$<TARGET_OBJECTS:port_gx>,\n>\n$<JOIN:$<TARGET_OBJECTS:port_data>,\n>\n")

# --- game data, from the user's own main.dol/main.rel (never committed) -----------
set(PORT_DATA_C "${CMAKE_BINARY_DIR}/data.c")
set(PORT_DATA_PROVIDED "${CMAKE_BINARY_DIR}/data_provided.txt")
set(PORT_DOL "${PORT_REPO}/orig/GCNE7D/sys/main.dol")
set(PORT_REL "${PORT_REPO}/orig/GCNE7D/sys/main.rel")
set(PORT_DATA_DEPS
  "${CMAKE_CURRENT_SOURCE_DIR}/tools/gen_data.py"
  "${PORT_REPO}/config/GCNE7D/symbols.txt" "${PORT_REPO}/config/GCNE7D/symbols_rel.txt"
  "${PORT_REPO}/config/GCNE7D/splits_rel.txt")
if(PORT_ARCH STREQUAL "x86-32" OR PORT_ARCH STREQUAL "vita-arm" OR PORT_ARCH STREQUAL "linux-arm")
  set(PORT_POINTER_SIZE 4)
else()
  set(PORT_POINTER_SIZE 8)
endif()
foreach(dep "${PORT_DOL}" "${PORT_REL}")
  if(EXISTS "${dep}")
    list(APPEND PORT_DATA_DEPS "${dep}")
  endif()
endforeach()
add_custom_command(
  OUTPUT "${PORT_DATA_C}" "${PORT_DATA_PROVIDED}" "${CMAKE_BINARY_DIR}/data.txt"
  COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/gen_data.py"
          --out "${PORT_DATA_C}" --provided "${PORT_DATA_PROVIDED}"
          --report "${CMAKE_BINARY_DIR}/data.txt"
          --cxx "${CMAKE_CXX_COMPILER}" "--arch-flags=${PORT_ARCH_FLAGS_STR}"
          --objects-file "${CMAKE_BINARY_DIR}/objects-base.txt"
          --dol "${PORT_DOL}" --rel "${PORT_REL}"
          --symbols "${PORT_REPO}/config/GCNE7D/symbols.txt"
          --symbols-rel "${PORT_REPO}/config/GCNE7D/symbols_rel.txt"
          --splits-rel "${PORT_REPO}/config/GCNE7D/splits_rel.txt"
          --pointer-size ${PORT_POINTER_SIZE}
  DEPENDS $<TARGET_OBJECTS:port_game> $<TARGET_OBJECTS:port_rt> $<TARGET_OBJECTS:port_main> $<TARGET_OBJECTS:port_gx>
          ${PORT_DATA_DEPS}
  COMMENT "Generating game data from main.dol/main.rel (build directory only)"
  VERBATIM)
add_library(port_data OBJECT "${PORT_DATA_C}")
add_dependencies(port_data port_game port_rt port_main port_gx)
target_compile_options(port_data PRIVATE ${PORT_ARCH_FLAGS} -g -O0 -w -fno-pic -fno-pie)
target_include_directories(port_data PRIVATE include)
target_compile_definitions(port_data PRIVATE ${PORT_DEFINES} ${PORT_ARCH_DEFS})

set(PORT_STUBS_C "${CMAKE_BINARY_DIR}/stubs.c")
add_custom_command(
  OUTPUT "${PORT_STUBS_C}" "${CMAKE_BINARY_DIR}/stubs.txt"
  COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/gen_stubs.py"
          --out "${PORT_STUBS_C}" --report "${CMAKE_BINARY_DIR}/stubs.txt"
          --cxx "${CMAKE_CXX_COMPILER}" "--arch-flags=${PORT_ARCH_FLAGS_STR}"
          --objects-file "${CMAKE_BINARY_DIR}/objects.txt"
          --provided "${PORT_DATA_PROVIDED}"
  # The object files, not the object-library targets: a target dependency does
  # not order this command after the compilations, so a newly added unit could
  # still be missing from the stub list (duplicate definitions at link).
  DEPENDS $<TARGET_OBJECTS:port_game> $<TARGET_OBJECTS:port_rt> $<TARGET_OBJECTS:port_main> $<TARGET_OBJECTS:port_gx>
          $<TARGET_OBJECTS:port_data> "${PORT_DATA_PROVIDED}"
          "${CMAKE_CURRENT_SOURCE_DIR}/tools/gen_stubs.py"
          "${PORT_REPO}/config/GCNE7D/symbols.txt" "${PORT_REPO}/config/GCNE7D/symbols_rel.txt"
  COMMENT "Generating trap stubs for undefined symbols"
  VERBATIM)
add_library(port_stubs OBJECT "${PORT_STUBS_C}")
# The custom command above depends on the object *files* of the other targets
# (so the stub list is complete), which only works once those targets are
# built: order them explicitly or a parallel clean build runs the generator
# before any object exists.
add_dependencies(port_stubs port_game port_rt port_main port_gx port_data)
target_compile_options(port_stubs PRIVATE ${PORT_ARCH_FLAGS} -g -O0 -w)
target_include_directories(port_stubs PRIVATE include)

# port_stubs first: its .bss block (retail layout) replaces the units' own
# definitions, and the first definition wins. gen_stubs.py rejects any other
# duplicate, since the linker no longer does.
add_executable(crashnk_port $<TARGET_OBJECTS:port_stubs> $<TARGET_OBJECTS:port_game>
               $<TARGET_OBJECTS:port_rt> $<TARGET_OBJECTS:port_main> $<TARGET_OBJECTS:port_gx> $<TARGET_OBJECTS:port_data>)
target_link_options(crashnk_port PRIVATE -Wl,--allow-multiple-definition)
set_target_properties(crashnk_port PROPERTIES LINKER_LANGUAGE CXX)
if(PORT_ARCH STREQUAL "vita-arm")
  # ARMv7 ELF for the Vita: the toolchain file adds -Wl,-q (keeps the relocation
  # table for vita-elf-create); no -no-pie, the Vita toolchain is not PIE by default.
  target_link_options(crashnk_port PRIVATE ${PORT_ARCH_FLAGS})
else()
  target_link_options(crashnk_port PRIVATE ${PORT_ARCH_FLAGS} -no-pie)
endif()
target_link_libraries(crashnk_port PRIVATE m)
if(PORT_VGX_DIR)
  target_link_libraries(crashnk_port PRIVATE port_vgx pthread)
  if(PORT_GL)
    if(PORT_GL_LIBDIR)
      target_link_options(crashnk_port PRIVATE "-L${PORT_GL_LIBDIR}" "-Wl,-rpath-link,${PORT_GL_LIBDIR}")
    endif()
    target_link_libraries(crashnk_port PRIVATE -l:libEGL.so.1 -l:libGLESv2.so.2)
  endif()
endif()
