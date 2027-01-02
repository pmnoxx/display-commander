# Version (single source of truth for addon; used by compile definitions and version.rc)
set(DISPLAY_COMMANDER_VERSION_MAJOR 1)
set(DISPLAY_COMMANDER_VERSION_MINOR 28)
set(DISPLAY_COMMANDER_VERSION_PATCH 5)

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
if(EXPERIMENTAL_TAB)
  target_compile_definitions(zzz_display_commander PRIVATE EXPERIMENTAL_TAB=1)
endif()
# The "Feedback" section ends then (2027-01-15 00:00 UTC): older builds hide it, builds made later do not contain it.
set(_dc_feedback_end 1799971200)
string(TIMESTAMP _dc_now "%s" UTC)
if(_dc_now LESS _dc_feedback_end)
  target_compile_definitions(zzz_display_commander PRIVATE DC_FEEDBACK_END=${_dc_feedback_end})
endif()
# Bug reports from inside the game: only for 2 weeks after the build.
math(EXPR _dc_bug_reports_end "${_dc_now} + 14 * 86400")
set_source_files_properties(ui/new_ui/report_form.cpp PROPERTIES COMPILE_DEFINITIONS DC_BUG_REPORTS_END=${_dc_bug_reports_end})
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
  target_include_directories(minhook PRIVATE "${_dc_repo_root}/external/minhook/include"
                                             "${_dc_repo_root}/external/minhook/src")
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

