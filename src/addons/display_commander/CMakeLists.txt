# Version (single source of truth for addon; used by compile definitions and version.rc)
set(DISPLAY_COMMANDER_VERSION_MAJOR 1)
set(DISPLAY_COMMANDER_VERSION_MINOR 13)
set(DISPLAY_COMMANDER_VERSION_PATCH 0)

# Repository root (this file: src/addons/display_commander/CMakeLists.txt → ../../..).
set(_dc_repo_root "${CMAKE_CURRENT_LIST_DIR}/../../..")
set(_dc_external_modules_root "${_dc_repo_root}/external-private/display-commander2-modules")

# All addon .cpp under this directory (recursive).
file(GLOB_RECURSE DISPLAY_COMMANDER_SOURCES
  CONFIGURE_DEPENDS

  ${CMAKE_CURRENT_LIST_DIR}/*.cpp
)


# Exclude Lite-only stubs so the real modules provide OverrideReShadeSettings and audio inline panel.
list(FILTER DISPLAY_COMMANDER_SOURCES EXCLUDE REGEX ".*/config/override_reshade_settings_stub\\.cpp$")
list(FILTER DISPLAY_COMMANDER_SOURCES EXCLUDE REGEX ".*/config/audio_draw_main_tab_inline_lite_stub\\.cpp$")

# Debug pipe: private repo, built only when checked out (local QA builds); otherwise the no-op stub.
set(_dc_debug_pipe_src_dir "${_dc_repo_root}/external-private/display-commander-private/src/debug_pipe_public")
if(EXISTS "${_dc_debug_pipe_src_dir}")
  file(GLOB _dc_debug_pipe_sources CONFIGURE_DEPENDS "${_dc_debug_pipe_src_dir}/*.cpp")
  list(REMOVE_ITEM DISPLAY_COMMANDER_SOURCES "${CMAKE_CURRENT_LIST_DIR}/debug_pipe_stub.cpp")
  list(APPEND DISPLAY_COMMANDER_SOURCES ${_dc_debug_pipe_sources})
  message(STATUS "Display Commander: debug pipe from ${_dc_debug_pipe_src_dir}")
endif()

if(DC_EXTERNAL_MODULES)
  set(_dc_external_modules_src_dir "${_dc_external_modules_root}/src/nmodules")
  if(NOT EXISTS "${_dc_external_modules_src_dir}")
    message(FATAL_ERROR "DC_EXTERNAL_MODULES=ON but external modules directory was not found: ${_dc_external_modules_src_dir}")
  endif()

  file(GLOB_RECURSE DISPLAY_COMMANDER_EXTERNAL_MODULE_SOURCES
    CONFIGURE_DEPENDS
    "${_dc_external_modules_src_dir}/*.cpp"
  )
  if(NOT DISPLAY_COMMANDER_EXTERNAL_MODULE_SOURCES)
    message(FATAL_ERROR "DC_EXTERNAL_MODULES=ON but no module sources were found under: ${_dc_external_modules_src_dir}")
  endif()
  list(APPEND DISPLAY_COMMANDER_SOURCES ${DISPLAY_COMMANDER_EXTERNAL_MODULE_SOURCES})
endif()

# Full timeslowdown implementation is in external-private when DC_EXTERNAL_MODULES=ON; otherwise link this stub so
# QueryPerformanceFrequency_Original is defined (timing.cpp, etc.). Exclude stub when external TU is present.
if(DC_EXTERNAL_MODULES)
  list(FILTER DISPLAY_COMMANDER_SOURCES EXCLUDE REGEX ".*/hooks/system/timeslowdown_hooks_stub\\.cpp$")
endif()

set(DISPLAY_COMMANDER_VERSION_STRING "${DISPLAY_COMMANDER_VERSION_MAJOR}.${DISPLAY_COMMANDER_VERSION_MINOR}.${DISPLAY_COMMANDER_VERSION_PATCH}.${GIT_COMMIT_COUNT}")
if(CMAKE_SIZEOF_VOID_P EQUAL 4)
  set(DISPLAY_COMMANDER_BITNESS "32-bit")
else()
  set(DISPLAY_COMMANDER_BITNESS "64-bit")
endif()
configure_file(
  ${CMAKE_CURRENT_LIST_DIR}/version_config.hpp.in
  ${CMAKE_CURRENT_BINARY_DIR}/version_config.hpp
  @ONLY
)
configure_file(
  ${CMAKE_CURRENT_LIST_DIR}/proxy_dll/version.rc.in
  ${CMAKE_CURRENT_BINARY_DIR}/version.rc
  @ONLY
)

add_library(zzz_display_commander MODULE
  ${DISPLAY_COMMANDER_SOURCES}
  ${CMAKE_CURRENT_BINARY_DIR}/version.rc
)
set(_dc_link_exports_def "${CMAKE_CURRENT_LIST_DIR}/proxy_dll/exports.def")
target_sources(zzz_display_commander PRIVATE ${_dc_link_exports_def})

set(DISPLAY_COMMANDER_SIGNING_CERT_DER_HEX "" CACHE STRING "Public DER release signing certificate in hexadecimal")
if(NOT DISPLAY_COMMANDER_SIGNING_CERT_DER_HEX STREQUAL "")
  string(LENGTH "${DISPLAY_COMMANDER_SIGNING_CERT_DER_HEX}" _dc_signing_cert_length)
  math(EXPR _dc_signing_cert_remainder "${_dc_signing_cert_length} % 2")
  if(NOT DISPLAY_COMMANDER_SIGNING_CERT_DER_HEX MATCHES "^[0-9A-Fa-f]+$" OR _dc_signing_cert_remainder)
    message(FATAL_ERROR "DISPLAY_COMMANDER_SIGNING_CERT_DER_HEX must be a hex-encoded DER certificate")
  endif()
  string(TOUPPER "${DISPLAY_COMMANDER_SIGNING_CERT_DER_HEX}" _dc_signing_cert)

  include(FetchContent)
  set(BUILD_SHARED_LIBS OFF)
  set(LIEF_C_API OFF)
  set(LIEF_EXAMPLES OFF)
  set(LIEF_ENABLE_JSON OFF)
  set(LIEF_LOGGING OFF)
  set(LIEF_LOGGING_DEBUG OFF)
  set(LIEF_USE_CCACHE OFF)
  set(LIEF_DISABLE_EXCEPTIONS OFF)
  set(LIEF_INSTALL OFF)
  set(LIEF_ELF OFF)
  set(LIEF_MACHO OFF)
  set(LIEF_DEX OFF)
  set(LIEF_ART OFF)
  FetchContent_Declare(lief
    GIT_REPOSITORY https://github.com/lief-project/LIEF.git
    GIT_TAG d05b3499b6934137e917c009a4df0a9dc8cb11c5 # 1.0.0
    GIT_CONFIG core.symlinks=false
  )
  FetchContent_MakeAvailable(lief)
  target_link_libraries(zzz_display_commander PRIVATE LIEF::LIEF)
  set_property(SOURCE main_entry.cpp APPEND PROPERTY COMPILE_DEFINITIONS DISPLAY_COMMANDER_SIGNING_CERT_DER_HEX)
  set_property(SOURCE self_signature.cpp APPEND PROPERTY COMPILE_DEFINITIONS
    LIEF_STATIC "DISPLAY_COMMANDER_SIGNING_CERT_DER_HEX=\"${_dc_signing_cert}\"")
endif()

if(EXPERIMENTAL_TAB)
  target_compile_definitions(zzz_display_commander PRIVATE EXPERIMENTAL_TAB=1)
endif()
if(EXPERIMENTAL_FEATURES)
  target_compile_definitions(zzz_display_commander PRIVATE EXPERIMENTAL_FEATURES=1)
endif()
if(DEBUG_TABS)
  target_compile_definitions(zzz_display_commander PRIVATE DISPLAY_COMMANDER_DEBUG_TABS=1)
endif()
if(DC_EXTERNAL_MODULES)
  target_compile_definitions(zzz_display_commander PRIVATE DC_EXTERNAL_MODULES=1)
endif()
# Includes: repo include/ first; third-party as SYSTEM (never put bare SYSTEM on its own line — MSVC can emit -I.../SYSTEM).
target_include_directories(zzz_display_commander PRIVATE
  "${_dc_repo_root}/include"
  "${_dc_repo_root}/src/addons/display_commander"
  "${CMAKE_CURRENT_BINARY_DIR}"
)
if(DC_EXTERNAL_MODULES)
  target_include_directories(zzz_display_commander PRIVATE
    "${_dc_external_modules_root}/src/nmodules"
  )
endif()
target_include_directories(zzz_display_commander SYSTEM PRIVATE
  $<BUILD_INTERFACE:${_dc_repo_root}/external/reshade/include>
  $<BUILD_INTERFACE:${_dc_repo_root}/external/reshade/deps/imgui>
  $<BUILD_INTERFACE:${_dc_repo_root}/external/Streamline/include>
  $<BUILD_INTERFACE:${_dc_repo_root}/external/nvapi>
  $<BUILD_INTERFACE:${_dc_repo_root}/external/minhook/include>
  $<BUILD_INTERFACE:${_dc_repo_root}/external/vulkan-headers/include>
  $<BUILD_INTERFACE:${_dc_repo_root}/external/reshade/deps/stb>
)
if(MSVC)
  # Single /arch flag: MSVC does not allow multiple /arch options (x86 build was failing with /arch:SSE2 /arch:AVX /arch:AVX2).
  if(CMAKE_SIZEOF_VOID_P EQUAL 4)
    set(DC_MSVC_ARCH "/arch:SSE2")
  else()
    set(DC_MSVC_ARCH "/arch:AVX2")
  endif()
  # Suppress warnings: 4191 unsafe cast, 4244/4267 conversion loss, 4996 deprecated CRT, 4005 macro redefinition
  target_compile_options(zzz_display_commander PRIVATE
    /bigobj ${DC_MSVC_ARCH} /utf-8 /D_ENABLE_EXTENDED_ALIGNED_STORAGE
    /wd4191 /wd4244 /wd4267 /wd4996 /wd4005
  )
  set_target_properties(zzz_display_commander PROPERTIES
    PDB_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
    PDB_NAME "zzz_display_commander"
  )
endif()

# System libs: xinput/dinput/winmm/dbghelp are dynamic-load only. setupapi/tdh/advapi32/user32/winhttp: device/setup,
# ETW (PresentMon-style), Win32. version: GetFileVersionInfo*/VerQueryValueW (main_entry ReShade detection). No opengl32.lib
# (proxy exports; standalone UI loads GL at runtime).
target_link_libraries(zzz_display_commander PRIVATE setupapi tdh advapi32 user32 winhttp version)

# MinHook (static); NVAPI is loaded at runtime (nvapi_loader), headers only from external/nvapi.
if(EXISTS "${_dc_repo_root}/external/minhook")
  set(MINHOOK_SOURCES
    ${_dc_repo_root}/external/minhook/src/buffer.c
    ${_dc_repo_root}/external/minhook/src/hook.c
    ${_dc_repo_root}/external/minhook/src/trampoline.c
  )
  if(CMAKE_SIZEOF_VOID_P EQUAL 8)
    list(APPEND MINHOOK_SOURCES ${_dc_repo_root}/external/minhook/src/hde/hde64.c)
  else()
    list(APPEND MINHOOK_SOURCES ${_dc_repo_root}/external/minhook/src/hde/hde32.c)
  endif()
  add_library(minhook STATIC ${MINHOOK_SOURCES})
  target_compile_definitions(minhook PRIVATE MH_STATIC=1)
  target_include_directories(minhook PRIVATE "${_dc_repo_root}/external/minhook/include")
  target_link_libraries(zzz_display_commander PRIVATE minhook)
  message(STATUS "MinHook library configured successfully")
else()
  message(FATAL_ERROR "MinHook not found at ${_dc_repo_root}/external/minhook. Run: git submodule update --init --recursive")
endif()

# Output naming
if(CMAKE_GENERATOR_PLATFORM STREQUAL "Win32" OR CMAKE_EXE_LINKER_FLAGS MATCHES "/machine:X86" OR CMAKE_SIZEOF_VOID_P EQUAL 4)
  set(TARGET_SUFFIX ".addon32")
else()
  set(TARGET_SUFFIX ".addon64")
endif()

set_target_properties(zzz_display_commander PROPERTIES SUFFIX "${TARGET_SUFFIX}")

