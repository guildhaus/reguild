# gildegold without dcp: GildeGold.exe, server.dll and GildeGold_TL.exe built by VC6 through CMake + Ninja.
#
#   tools\bootstrap.cmd "<game install>"     (once: the toolchain into .toolchain/, then the configure below)
#   .toolchain\cmake\bin\cmake --preset vc6  (CMakePresets.json: Ninja, build-cmake/, cmake/vc6.cmake)
#   .toolchain\cmake\bin\cmake --build --preset verify  (build, then compare with the originals; --preset vc6 only builds)
#
# This file is the build: dcp reads it from build-cmake/ (decompanion.toml [build]) and declares none of it. The
# evidence for each setting (compiler/linker, cflags, archives, library_order, link_time, kind, exports_def,
# resources, units, include and library dirs) is in notes/build-reasons.md, word for word as decompanion.toml held it
# up to b36b41f1: change a setting here, change its reason there. Every tool and library comes from .toolchain/
# (README.md, Toolchain); the game install's path is the one the bootstrap saved in .toolchain/game-dir (or
# -DGAME_DIR=...).
cmake_minimum_required(VERSION 3.25)
project(gildegold C)

if(NOT CMAKE_C_COMPILER_ID STREQUAL "VC6")
  message(FATAL_ERROR "configure with --toolchain cmake/vc6.cmake")
endif()
# every flag is declared per target below; none comes from the environment (CFLAGS, LDFLAGS) or a build type
foreach(v CMAKE_C_FLAGS CMAKE_EXE_LINKER_FLAGS CMAKE_SHARED_LINKER_FLAGS CMAKE_C_STANDARD_LIBRARIES)
  if(NOT "${${v}}" STREQUAL "")
    message(FATAL_ERROR "${v} is '${${v}}': the build declares its flags per target")
  endif()
endforeach()
set(CMAKE_BUILD_TYPE "" CACHE STRING "" FORCE)

# the toolchain's parts (tools/bootstrap.ps1; VC6_ROOT is cmake/vc6.cmake's)
set(TOOLCHAIN "${CMAKE_SOURCE_DIR}/.toolchain")
set(DXSDK6    "${TOOLCHAIN}/dxsdk61")    # DirectX 6.1 SDK headers (ddraw.h, d3d.h, dinput.h of every target)
set(DXSDK7    "${TOOLCHAIN}/dxsdk7a")    # DirectX 7.0a SDK dinput.lib
set(DXSDK81   "${TOOLCHAIN}/dxsdk81")    # DirectX 8.1 SDK libs, the TL's Direct3D 8 headers
set(MSS       "${TOOLCHAIN}/mss61c")     # mss32.lib made again from the game's Mss32.dll
set(VC6SP5CRT "${TOOLCHAIN}/vc6sp5crt")  # VC6 SP5 LIBCMT.LIB
set(PSDK      "${TOOLCHAIN}/psdk3672")   # Platform SDK 5.2.3672.1 x86 import libs
# the game install (the originals; read only): -DGAME_DIR, else the bootstrap's .toolchain/game-dir
if(NOT GAME_DIR AND EXISTS "${TOOLCHAIN}/game-dir")
  file(READ "${TOOLCHAIN}/game-dir" GAME_DIR)
  string(STRIP "${GAME_DIR}" GAME_DIR)
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${TOOLCHAIN}/game-dir")
endif()
foreach(f "${VC6_ROOT}/VC98/Bin/LNKCRT.dll" "${DXSDK6}/include/ddraw.h" "${DXSDK7}/lib/dinput.lib"
    "${DXSDK81}/lib/d3dx8.lib" "${MSS}/lib-long/mss32.lib" "${VC6SP5CRT}/LIBCMT.LIB" "${PSDK}/Lib/Kernel32.Lib"
    "${GAME_DIR}/GildeGold.exe")
  if(NOT EXISTS "${f}")
    message(FATAL_ERROR "${f} is missing: run tools\\bootstrap.cmd \"<game install>\" (README.md)")
  endif()
endforeach()
option(VC6_LINK_VERBOSE "LINK /VERBOSE (the log dcp reads: members loaded, ICF groups, /OPT:REF removals)" OFF)

# include_dirs (notes/build-reasons.md, Toolchain), then VC98/Include: INCLUDE, after the units' /Iinclude
set(VC6_SYSTEM_INCLUDE "${DXSDK6}/include" "${VC6_ROOT}/VC98/Include")
# lib_dirs (notes/build-reasons.md, Toolchain: the original's import libraries by name), then VC98/Lib: LINK's library search (the objects' /DEFAULTLIB: LIBC, LIBCMT, OLDNAMES, uuid)
set(VC6_LIBPATH "${PSDK}/Lib" "${DXSDK81}/lib" "${MSS}/lib-long" "${VC6_ROOT}/VC98/Lib")

# --- the build's helpers (tools/build/*.c), compiled here by the toolchain's own CL: no other compiler is needed.
# Configuring again (Ninja does it when a helper's source changes) compiles them again.
set(VC6_HELPERS "${CMAKE_BINARY_DIR}/helpers")
file(MAKE_DIRECTORY "${VC6_HELPERS}")
file(TO_NATIVE_PATH "${VC6_ROOT}/VC98" n_vc98)
file(TO_NATIVE_PATH "${VC6_ROOT}/Common/MSDev98/Bin" n_msdev)
foreach(h vc6cl extract_assets)
  set(src "${CMAKE_SOURCE_DIR}/tools/build/${h}.c")
  file(TO_NATIVE_PATH "${src}" n_src)
  execute_process(
    COMMAND "${CMAKE_COMMAND}" -E env --unset=CL --unset=_CL_ --unset=LNKCRT_TIME
            "PATH=${n_vc98}\\Bin;${n_msdev};$ENV{SystemRoot}\\System32"
            "INCLUDE=${n_vc98}\\Include" "LIB=${n_vc98}\\Lib"
            "${CMAKE_C_COMPILER}" /nologo /O2 /W3 "/Fe${h}.exe" "${n_src}" advapi32.lib
    WORKING_DIRECTORY "${VC6_HELPERS}"
    RESULT_VARIABLE rc OUTPUT_VARIABLE out ERROR_VARIABLE out)
  if(NOT rc EQUAL 0)
    message(FATAL_ERROR "compiling tools/build/${h}.c failed:\n${out}")
  endif()
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${src}")
endforeach()

# --- the compiler launcher: cwd = the source dir, paths relative (VC6 spells __FILE__ as the command line does)
set(launcher "${VC6_HELPERS}/vc6cl.exe" --root "${CMAKE_SOURCE_DIR}" --vc6 "${VC6_ROOT}")
foreach(d IN LISTS VC6_SYSTEM_INCLUDE)
  list(APPEND launcher --sysinclude "${d}")
endforeach()
list(APPEND launcher --)
set(CMAKE_C_COMPILER_LAUNCHER ${launcher})

# --- the tools' environment for LINK, LIB, RC: VC98/Bin and MSDev98/Bin (MSPDB60.DLL) first on PATH, no LIB or
# INCLUDE from the caller (/LIBPATH says where the libraries are), LNKCRT_TIME only as declared
file(TO_NATIVE_PATH "${VC6_ROOT}/VC98/Bin" vc6_bin)
file(TO_NATIVE_PATH "${VC6_ROOT}/Common/MSDev98/Bin" msdev_bin)
set(vc6_env "${CMAKE_COMMAND}" -E env --unset=LIB --unset=INCLUDE --unset=LNKCRT_TIME
    --modify "PATH=path_list_prepend:${msdev_bin}" --modify "PATH=path_list_prepend:${vc6_bin}")
foreach(d IN LISTS VC6_SYSTEM_INCLUDE)
  file(TO_NATIVE_PATH "${d}" nd)
  list(APPEND vc6_include_env --modify "INCLUDE=path_list_append:${nd}")
endforeach()

# --- the libraries the links name, copied into the build dir (lib/, beside the targets' mss32.lib), and /LIBPATH
# relative to it (LINK runs there): Ninja writes a path under the build dir relative, so the link lines do not grow
# with the checkout's path. CMake's Ninja generator moves a link statement longer than about 7200 characters into a
# response file, which dcp does not read; with absolute paths the TL's is near that wherever the repository lies.
# The copies are the same bytes (configure_file copies again when a library changes). Reason: notes/build-reasons.md,
# Toolchain, the libraries' paths on the link line.
set(VC6_LIBS
  "${PSDK}/Lib/kernel32.lib" "${PSDK}/Lib/user32.lib" "${PSDK}/Lib/gdi32.lib" "${PSDK}/Lib/advapi32.lib"
  "${PSDK}/Lib/ole32.lib" "${PSDK}/Lib/winmm.lib" "${PSDK}/Lib/ws2_32.lib" "${PSDK}/Lib/uuid.lib"
  "${DXSDK7}/lib/dinput.lib" "${DXSDK81}/lib/dxguid.lib" "${DXSDK81}/lib/ddraw.lib" "${DXSDK81}/lib/strmiids.lib"
  "${DXSDK81}/lib/d3d8.lib" "${DXSDK81}/lib/d3dx8.lib" "${DXSDK81}/lib/dinput8.lib"
  "${VC6_ROOT}/VC98/Lib/LIBC.LIB" "${VC6SP5CRT}/LIBCMT.LIB")
set(L "${CMAKE_BINARY_DIR}/lib")
foreach(l IN LISTS VC6_LIBS)
  get_filename_component(n "${l}" NAME)
  configure_file("${l}" "${L}/${n}" COPYONLY)
endforeach()

set(link_common /OPT:REF /OPT:ICF /MACHINE:IX86)
if(VC6_LINK_VERBOSE)
  list(APPEND link_common /VERBOSE)
endif()
foreach(d IN LISTS VC6_LIBPATH)
  file(RELATIVE_PATH rd "${CMAKE_BINARY_DIR}" "${d}")
  file(TO_NATIVE_PATH "${rd}" nd)
  list(APPEND link_common "/LIBPATH:${nd}")
endforeach()

# =================================================================================================== GildeGold.exe
# The exe (reasons: notes/build-reasons.md, Target exe): the original's sha256, cflags /O2 /Gy, DCP_TARGET_exe, LINK /SUBSYSTEM:WINDOWS, link_time 0x3f7a867a.
# The object order is the link order dcp derived from the image's addresses (no units were declared for
# the exe; this list is build/link/exe/link.rsp's, mapped to its units).
set(EXE_SHA256 d6f20fda136cd7ced612b96094e527a137f129543753f0fec0e357f6aecb3074)
set(EXE_UNITS
  bio bio_rw bmp udp ch chwalk evtc chc ecmd sndc reg di_input d3_tools d3_snd dd_vesa dd_color surf qnt err mem mov
  msx msx_amb net path sblib evt evt_glue sfx txt tb tr vfs d3_anim d3_d3d d3_scene d3_engine d3_event d3_fl
  d3_interface d3_wr_io d3_int_io d3_io_t d3_io_a agi_geom d3_io_b d3_bganim d3_io_fl d3_light d3_shade d3_vec d3_mat
  d3_mir d3_par d3_quad d3_pose d3_vtx d3s d3_sky d3_sm ts_texture tex_alias adler32 crc32 deflate gzio infblock
  infcodes inffast inflate inftrees infutil trees unzip zutil d2 gfx surface shp shp_asm ai am am_grave am_law amr
  amr_b amt_ai aicannon poker aip hmt hst mission mission_io rmsg anm rdpoint rd rdroad rt rt_cargo f3snd sndclick cm
  cmlobby cmfight cmorders cmscene cmdump amt ahm ahm_net gv gvcannon grave gs ord ordgrid f3gm f3gmt f3init io_text
  ls sv main he he_person he_c he_b he_recipe he_secret he_grave he_council he_gypsy sv_t tutchap alchwin svcannon
  cabinet svgrave svtip lobby lc townwin crimewin lcmap domizmsg lcdom lcamt trialwin usegood menu options contacts2
  pokerwin shot)
list(TRANSFORM EXE_UNITS PREPEND "src/")
list(TRANSFORM EXE_UNITS APPEND ".c")

# the library unit: src/mss32lib.c is the code member of the Miles import library (MSS_auto_cleanup 0x5de460 and its
# exit callback 0x5de470, after the DINPUT stubs and before the AIL_shutdown thunk at 0x5de480). No installation has
# mss32.lib, so its object goes into the mss32.lib the build makes, not the link.
add_library(exe_mss32lib OBJECT src/mss32lib.c)
set(exe_lib_dir "${CMAKE_BINARY_DIR}/lib/exe")
add_custom_command(
  OUTPUT "${exe_lib_dir}/mss32.lib"
  COMMAND "${CMAKE_COMMAND}" -E make_directory "${exe_lib_dir}"
  COMMAND "${CMAKE_COMMAND}" -E copy "${MSS}/lib-long/mss32.lib" "${exe_lib_dir}/mss32.lib"
  # LIB stamps its members with time(): LNKCRT_TIME makes the archive reproducible (LINK copies no member stamp)
  COMMAND ${vc6_env} LNKCRT_TIME=0x3f7a867a "${CMAKE_AR}" /NOLOGO /OUT:mss32.lib mss32.lib $<TARGET_OBJECTS:exe_mss32lib>
  WORKING_DIRECTORY "${exe_lib_dir}"
  DEPENDS "${MSS}/lib-long/mss32.lib" $<TARGET_OBJECTS:exe_mss32lib>
  COMMENT "mss32.lib with the library unit mss32lib"
  VERBATIM)

# resources: res/exe.rc names icon_101.ico, extracted from the user's original (sha256 checked) into the build dir
set(exe_res_dir "${CMAKE_BINARY_DIR}/res/exe")
add_custom_command(
  OUTPUT "${exe_res_dir}/icon_101.ico"
  COMMAND "${VC6_HELPERS}/extract_assets.exe" --image "${GAME_DIR}/GildeGold.exe"
          --sha256 ${EXE_SHA256} --out "${exe_res_dir}" icon_101.ico
  DEPENDS "${VC6_HELPERS}/extract_assets.exe"
  COMMENT "assets of the original GildeGold.exe"
  VERBATIM)
file(TO_NATIVE_PATH "${exe_res_dir}" n_res_dir)
file(TO_NATIVE_PATH "${CMAKE_SOURCE_DIR}/res" n_rc_dir)
file(TO_NATIVE_PATH "${CMAKE_SOURCE_DIR}/res/exe.rc" n_rc)
add_custom_command(
  OUTPUT "${exe_res_dir}/exe.res"
  # RC /r /fo<res> /i<assets> /i<script dir> <script>, in the assets dir (resources.rs compile_scripts)
  COMMAND ${vc6_env} ${vc6_include_env} "${VC6_RC}" /r "/fo${n_res_dir}\\exe.res" "/i${n_res_dir}" "/i${n_rc_dir}" "${n_rc}"
  WORKING_DIRECTORY "${exe_res_dir}"
  DEPENDS "${CMAKE_SOURCE_DIR}/res/exe.rc" "${exe_res_dir}/icon_101.ico"
  COMMENT "RC res/exe.rc"
  VERBATIM)
# the generated link inputs as sources that are not compiled: CMake writes their rules into this target's build
set_source_files_properties("${exe_res_dir}/exe.res" "${exe_lib_dir}/mss32.lib" PROPERTIES HEADER_FILE_ONLY TRUE)

add_executable(exe WIN32 ${EXE_UNITS} "${exe_res_dir}/exe.res" "${exe_lib_dir}/mss32.lib")
set_target_properties(exe PROPERTIES OUTPUT_NAME GildeGold
  C_LINKER_LAUNCHER "${vc6_env};LNKCRT_TIME=0x3f7a867a")
target_compile_options(exe PRIVATE /O2 /Gy)
target_compile_definitions(exe PRIVATE DCP_TARGET_exe)
target_include_directories(exe PRIVATE include)
target_compile_options(exe_mss32lib PRIVATE /O2 /Gy)
target_compile_definitions(exe_mss32lib PRIVATE DCP_TARGET_exe)
target_include_directories(exe_mss32lib PRIVATE include)
target_link_options(exe PRIVATE ${link_common} /SUBSYSTEM:WINDOWS "/MAP:GildeGold.map")
# after the objects the .res (LINK runs CVTRES on it; dcp put it last of the objects: as an EXTERNAL_OBJECT source
# CMake would list it first), then library_order, each the declared archive or the first of its name in lib_dirs
target_link_libraries(exe PRIVATE "${exe_res_dir}/exe.res"
  "${L}/kernel32.lib" "${L}/user32.lib" "${L}/gdi32.lib" "${L}/advapi32.lib"
  "${L}/ole32.lib" "${L}/winmm.lib" "${L}/ws2_32.lib" "${L}/dinput.lib"
  "${exe_lib_dir}/mss32.lib" "${L}/dxguid.lib" "${L}/ddraw.lib" "${L}/strmiids.lib"
  "${L}/LIBC.LIB")

# ====================================================================================================== server.dll
# The server (reasons: notes/build-reasons.md, Target server; the units order's evidence is there): cflags /O2 /Gy /MT, DCP_TARGET_server, LINK /DLL /DEF:src/server.def, link_time 0x3f7a8411,
# units = the object order.
set(SERVER_UNITS
  src/adler32.c src/srv/udp.c src/srv/compress.c src/crc32.c src/deflate.c src/err.c src/gzio.c src/infblock.c
  src/infcodes.c src/inffast.c src/inflate.c src/inftrees.c src/infutil.c src/mem.c src/net.c src/trees.c src/unzip.c
  src/tr.c src/vfs.c src/zutil.c src/server_main.c src/srv/srv_net.c src/srv/amt.c src/srv/ai.c src/srv/ahm.c
  src/ahm_net.c src/srv/gv.c src/srv/cmfight.c src/srv/cm.c src/srv/grave.c src/srv/gs.c src/srv/hmt.c src/srv/ls.c
  src/lb.c src/rd.c src/srv/f3gm.c src/srv/f3gmt.c)
add_library(server SHARED ${SERVER_UNITS})
set_target_properties(server PROPERTIES OUTPUT_NAME server DEFINE_SYMBOL ""   # no server_EXPORTS
  C_LINKER_LAUNCHER "${vc6_env};LNKCRT_TIME=0x3f7a8411"
  LINK_DEPENDS "${CMAKE_SOURCE_DIR}/src/server.def")
target_compile_options(server PRIVATE /O2 /Gy /MT)
target_compile_definitions(server PRIVATE DCP_TARGET_server)
target_include_directories(server PRIVATE include)
file(TO_NATIVE_PATH "${CMAKE_SOURCE_DIR}/src/server.def" n_def)
target_link_options(server PRIVATE ${link_common} "/DEF:${n_def}" "/MAP:server.map")
target_link_libraries(server PRIVATE
  "${L}/kernel32.lib" "${L}/user32.lib" "${L}/ws2_32.lib" "${L}/winmm.lib"
  "${L}/LIBCMT.LIB")

# =============================================================================================== GildeGold_TL.exe
# The TL, the Direct3D 8 build of the game (reasons: notes/build-reasons.md, Target tl): cflags /O2 /Gy /MT,
# DCP_TARGET_tl, LINK /SUBSYSTEM:WINDOWS, link_time 0x3f7a87ac, the exe's resources, the libraries of the image's
# Rich header and import directory. The units are the exe's in the exe's order, but for dd_vesa, which the TL
# replaces by d8_vesa (src/tl/d8_vesa.c, the image's own name for it); the TL lacks d3_shade, dd_color, surf and
# shp_asm, and its shp is two objects (Rich Utc12_C 9044 x154 against the exe's x157).
set(TL_SHA256 cd40c06ee82db8e240a32d50f24481dfa980594a6faebd5c55989ef08cb2f6d0)
set(TL_UNITS ${EXE_UNITS})
list(TRANSFORM TL_UNITS REPLACE "^src/dd_vesa\\.c$" "src/tl/d8_vesa.c")
list(TRANSFORM TL_UNITS REPLACE "^src/d3_engine\\.c$" "src/tl/d3_engine.c")
# the TL's texture manager (Direct3D 8, 0x70-byte slots): notes/build-reasons.md, Target tl, units
list(TRANSFORM TL_UNITS REPLACE "^src/ts_texture\\.c$" "src/tl/ts_texture.c")
# the TL's surfaces (Direct3D 8 textures, 0x5c-byte D2SURF) and shapes: notes/build-reasons.md, Target tl, units
list(TRANSFORM TL_UNITS REPLACE "^src/surface\\.c$" "src/tl/surface.c")
list(TRANSFORM TL_UNITS REPLACE "^src/shp\\.c$" "src/tl/shp.c")
# the TL's d3_d3d / d3_scene (Direct3D 8 render states, viewport, textures): notes/build-reasons.md, Target tl, units
list(TRANSFORM TL_UNITS REPLACE "^src/d3_d3d\\.c$" "src/tl/d3_d3d.c")
list(TRANSFORM TL_UNITS REPLACE "^src/d3_scene\\.c$" "src/tl/d3_scene.c")
# the TL's sky (Direct3D 8 vertex / index buffers, 0x390-byte D3SKY): notes/build-reasons.md, Target tl, units
list(TRANSFORM TL_UNITS REPLACE "^src/d3_sky\\.c$" "src/tl/d3_sky.c")
# the TL's lights (Direct3D 8 device lights; d3_ShadeInit / d3_ShadeReset in their place): notes/build-reasons.md,
# Target tl, units
list(TRANSFORM TL_UNITS REPLACE "^src/d3_light\\.c$" "src/tl/d3_light.c")
# the TL's d3_anim (animated points written into a D3DX mesh): notes/build-reasons.md, Target tl, units
list(TRANSFORM TL_UNITS REPLACE "^src/d3_anim\\.c$" "src/tl/d3_anim.c")
# the TL's ground (Direct3D 8 meshes per tile type, water vertex / index buffers): notes/build-reasons.md, Target tl,
# units
list(TRANSFORM TL_UNITS REPLACE "^src/d3_fl\\.c$" "src/tl/d3_fl.c")
# the TL's mirror (a reflected world transform, no outline planes): notes/build-reasons.md, Target tl, units
list(TRANSFORM TL_UNITS REPLACE "^src/d3_mir\\.c$" "src/tl/d3_mir.c")
# the TL's particles (Direct3D 8 point sprites): notes/build-reasons.md, Target tl, units
list(TRANSFORM TL_UNITS REPLACE "^src/d3_par\\.c$" "src/tl/d3_par.c")
# the TL's shadows (Direct3D 8 render to texture): notes/build-reasons.md, Target tl, units
list(TRANSFORM TL_UNITS REPLACE "^src/d3s\\.c$" "src/tl/d3s.c")
# the TL's 2D layer (a new version of the d2 unit, D:\develop\Units\d2.v1\: d2 and GFX.C) and its rewritten d3 tools,
# BGF loader, shadow map and matrices: notes/build-reasons.md, Target tl, units
list(TRANSFORM TL_UNITS REPLACE "^src/d2\\.c$" "src/tl/d2.c")
list(TRANSFORM TL_UNITS REPLACE "^src/gfx\\.c$" "src/tl/gfx.c")
list(TRANSFORM TL_UNITS REPLACE "^src/d3_tools\\.c$" "src/tl/d3_tools.c")
list(TRANSFORM TL_UNITS REPLACE "^src/d3_io_t\\.c$" "src/tl/d3_io_t.c")
list(TRANSFORM TL_UNITS REPLACE "^src/d3_sm\\.c$" "src/tl/d3_sm.c")
list(TRANSFORM TL_UNITS REPLACE "^src/d3_mat\\.c$" "src/tl/d3_mat.c")
list(REMOVE_ITEM TL_UNITS src/d3_shade.c)
# dd_color is our split of Dd_vesa.c: its dd_RGB / dd_SplitRGB / dd_Line are d8_vesa's in the TL, one of the
# objects the TL lacks (notes/build-reasons.md, Target tl, units: Rich Utc12_C x154)
list(REMOVE_ITEM TL_UNITS src/dd_color.c)
# shp_asm, the 8-bit software shape blitters, has no code, data (its d2_ShpDataOfs = 50) or caller in the TL; in its
# place after shp the TL links its Direct3D shapes, the second of its two shape objects (src/tl/shp_d3d.c: d2_LoadBank
# does not know shp's d2_GetFileShape), and surf, an object without surviving code or data, is out so that the Rich
# header's 154 stay (notes/build-reasons.md, Target tl, units, round 34)
list(TRANSFORM TL_UNITS REPLACE "^src/shp_asm\\.c$" "src/tl/shp_d3d.c")
list(REMOVE_ITEM TL_UNITS src/surf.c)

# the compiler launcher of the TL: the DirectX 8.1 SDK's headers (d3d8.h, d3dx8.h, dinput.h 8) before the exe's
set(tl_launcher "${VC6_HELPERS}/vc6cl.exe" --root "${CMAKE_SOURCE_DIR}" --vc6 "${VC6_ROOT}"
    --sysinclude "${DXSDK81}/include")
foreach(d IN LISTS VC6_SYSTEM_INCLUDE)
  list(APPEND tl_launcher --sysinclude "${d}")
endforeach()
list(APPEND tl_launcher --)

# mss32.lib with the library unit mss32lib compiled for the TL (the same member: Rich Linker600 8447 x53 as the exe)
add_library(tl_mss32lib OBJECT src/mss32lib.c)
set(tl_lib_dir "${CMAKE_BINARY_DIR}/lib/tl")
add_custom_command(
  OUTPUT "${tl_lib_dir}/mss32.lib"
  COMMAND "${CMAKE_COMMAND}" -E make_directory "${tl_lib_dir}"
  COMMAND "${CMAKE_COMMAND}" -E copy "${MSS}/lib-long/mss32.lib" "${tl_lib_dir}/mss32.lib"
  COMMAND ${vc6_env} LNKCRT_TIME=0x3f7a87ac "${CMAKE_AR}" /NOLOGO /OUT:mss32.lib mss32.lib $<TARGET_OBJECTS:tl_mss32lib>
  WORKING_DIRECTORY "${tl_lib_dir}"
  DEPENDS "${MSS}/lib-long/mss32.lib" $<TARGET_OBJECTS:tl_mss32lib>
  COMMENT "mss32.lib with the library unit mss32lib (TL)"
  VERBATIM)

# resources: the TL's .rsrc is the exe's (the same 1288 bytes but for the three data entries' RVAs): res/exe.rc
set(tl_res_dir "${CMAKE_BINARY_DIR}/res/tl")
add_custom_command(
  OUTPUT "${tl_res_dir}/icon_101.ico"
  COMMAND "${VC6_HELPERS}/extract_assets.exe" --image "${GAME_DIR}/GildeGold_TL.exe"
          --sha256 ${TL_SHA256} --out "${tl_res_dir}" icon_101.ico
  DEPENDS "${VC6_HELPERS}/extract_assets.exe"
  COMMENT "assets of the original GildeGold_TL.exe"
  VERBATIM)
file(TO_NATIVE_PATH "${tl_res_dir}" n_tl_res_dir)
add_custom_command(
  OUTPUT "${tl_res_dir}/exe.res"
  COMMAND ${vc6_env} ${vc6_include_env} "${VC6_RC}" /r "/fo${n_tl_res_dir}\\exe.res" "/i${n_tl_res_dir}" "/i${n_rc_dir}" "${n_rc}"
  WORKING_DIRECTORY "${tl_res_dir}"
  DEPENDS "${CMAKE_SOURCE_DIR}/res/exe.rc" "${tl_res_dir}/icon_101.ico"
  COMMENT "RC res/exe.rc (TL)"
  VERBATIM)
set_source_files_properties("${tl_res_dir}/exe.res" "${tl_lib_dir}/mss32.lib" PROPERTIES HEADER_FILE_ONLY TRUE)

add_executable(tl WIN32 ${TL_UNITS} "${tl_res_dir}/exe.res" "${tl_lib_dir}/mss32.lib")
set_target_properties(tl PROPERTIES OUTPUT_NAME GildeGold_TL
  C_COMPILER_LAUNCHER "${tl_launcher}"
  C_LINKER_LAUNCHER "${vc6_env};LNKCRT_TIME=0x3f7a87ac")
set_target_properties(tl_mss32lib PROPERTIES C_COMPILER_LAUNCHER "${tl_launcher}")
foreach(t tl tl_mss32lib)
  target_compile_options(${t} PRIVATE /O2 /Gy /MT)
  target_compile_definitions(${t} PRIVATE DCP_TARGET_tl)
  target_include_directories(${t} PRIVATE include)
endforeach()
target_link_options(tl PRIVATE ${link_common} /SUBSYSTEM:WINDOWS "/MAP:GildeGold_TL.map")
# the .res after the objects as the exe's; library_order (notes/build-reasons.md, Target tl)
target_link_libraries(tl PRIVATE "${tl_res_dir}/exe.res"
  "${L}/kernel32.lib" "${L}/user32.lib" "${L}/gdi32.lib" "${L}/advapi32.lib"
  "${L}/ole32.lib" "${L}/winmm.lib" "${L}/ws2_32.lib" "${L}/uuid.lib"
  "${tl_lib_dir}/mss32.lib" "${L}/d3d8.lib" "${L}/d3dx8.lib" "${L}/dxguid.lib"
  "${L}/ddraw.lib" "${L}/strmiids.lib" "${L}/dinput8.lib" "${L}/LIBCMT.LIB")

# ========================================================================================================== verify
# Build all three, then compare each with the game install's original byte for byte (cmake/verify.cmake):
#   .toolchain\cmake\bin\cmake --build --preset verify
add_custom_target(verify
  COMMAND "${CMAKE_COMMAND}" -P "${CMAKE_SOURCE_DIR}/cmake/verify.cmake"
    "$<TARGET_FILE:exe>" "${GAME_DIR}/GildeGold.exe"
    "$<TARGET_FILE:server>" "${GAME_DIR}/server/server.dll"
    "$<TARGET_FILE:tl>" "${GAME_DIR}/GildeGold_TL.exe"
  DEPENDS exe server tl
  COMMENT "compare with the originals in ${GAME_DIR}"
  VERBATIM)
