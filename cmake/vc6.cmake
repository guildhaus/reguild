# Toolchain file: Visual C++ 6.0 SP5 + Processor Pack (cl 12.00.9044, LINK 6.00.8447 patched to LNKCRT.dll:
# tools/toolchain/README.md). Use it as
#
#   cmake -G Ninja -B build-cmake --toolchain cmake/vc6.cmake [-DVC6_ROOT=...]
#
# CMake does not know cl 12.00, and its MSVC support assumes newer compilers: /showIncludes, -MD runtime selection,
# manifests, `cmake -E vs_link_exe` and cmcldeps. So the compiler is forced without detection, and the rule variables
# (cmake/vc6-rules.cmake) are written out in full. Nothing of CMake's MSVC platform code is used.

set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_SYSTEM_PROCESSOR x86)

set(VC6_ROOT "C:/Tools/MSVC600-SP5PP-qsort" CACHE PATH "Visual C++ 6.0 root (VC98/, Common/MSDev98/); LINK patched to LNKCRT.dll")

set(CMAKE_C_COMPILER "${VC6_ROOT}/VC98/Bin/CL.EXE")
set(CMAKE_LINKER "${VC6_ROOT}/VC98/Bin/LINK.EXE" CACHE FILEPATH "VC6 LINK" FORCE)
set(CMAKE_AR "${VC6_ROOT}/VC98/Bin/LIB.EXE" CACHE FILEPATH "VC6 LIB" FORCE)
set(VC6_RC "${VC6_ROOT}/Common/MSDev98/Bin/RC.EXE")

# no compiler identification or test compile: CL needs MSPDB60.DLL on PATH, which only the launcher sets
set(CMAKE_C_COMPILER_FORCED TRUE)
set(CMAKE_C_COMPILER_ID_RUN TRUE)
set(CMAKE_C_COMPILER_WORKS TRUE)
set(CMAKE_C_ABI_COMPILED TRUE)
set(CMAKE_C_COMPILER_ID "VC6")
set(CMAKE_C_COMPILER_VERSION "12.00.9044")
set(CMAKE_SIZEOF_VOID_P 4)

set(CMAKE_USER_MAKE_RULES_OVERRIDE_C "${CMAKE_CURRENT_LIST_DIR}/vc6-rules.cmake")
