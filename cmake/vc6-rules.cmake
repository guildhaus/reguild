# The rule variables of the VC6 toolchain (included by CMakeCInformation through CMAKE_USER_MAKE_RULES_OVERRIDE_C).
# Each is the command dcp ran. Only the paths differ (see tools/build/vc6cl.py).

set(CMAKE_C_OUTPUT_EXTENSION .obj)
set(CMAKE_EXECUTABLE_SUFFIX .exe)
set(CMAKE_SHARED_LIBRARY_PREFIX "")
set(CMAKE_SHARED_LIBRARY_SUFFIX .dll)
set(CMAKE_IMPORT_LIBRARY_PREFIX "")
set(CMAKE_IMPORT_LIBRARY_SUFFIX .lib)
set(CMAKE_STATIC_LIBRARY_PREFIX "")
set(CMAKE_STATIC_LIBRARY_SUFFIX .lib)
set(CMAKE_LINK_LIBRARY_SUFFIX .lib)
set(CMAKE_INCLUDE_FLAG_C "/I")
set(CMAKE_C_DEFINE_FLAG "/D")
set(CMAKE_C_STANDARD_LIBRARIES_INIT "")
set(CMAKE_C_FLAGS_INIT "")
set(CMAKE_SHARED_LIBRARY_CREATE_C_FLAGS "")   # the generic platform's -shared
set(CMAKE_SHARED_LIBRARY_C_FLAGS "")
set(CMAKE_C_LINK_OPTIONS_PIE "")
set(CMAKE_C_COMPILE_OPTIONS_PIC "")

# CL /nologo /c <flags> /D... /I... /Fo<obj> <src>, as dcp (vc6.rs Tools::compile)
set(CMAKE_C_COMPILE_OBJECT "<CMAKE_C_COMPILER> /nologo /c <FLAGS> <DEFINES> <INCLUDES> /Fo<OBJECT> <SOURCE>")

# Header dependencies: VC6 has no /showIncludes, so the launcher writes a gcc depfile from a CL /E beside the
# compile, and takes the flag off the command line.
set(CMAKE_C_DEPENDS_USE_COMPILER TRUE)
set(CMAKE_C_DEPFILE_FORMAT gcc)
set(CMAKE_DEPFILE_FLAGS_C "--vc6-depfile=<DEP_FILE>")

# LINK /NOLOGO /OUT [/DLL] <options> <objects in declared order> <libraries in declared order> (vc6.rs link_args).
# No response file, so `ninja -t commands` shows the whole link line.
set(CMAKE_C_LINK_EXECUTABLE "<CMAKE_LINKER> /NOLOGO /OUT:<TARGET> <LINK_FLAGS> <OBJECTS> <LINK_LIBRARIES>")
set(CMAKE_C_CREATE_SHARED_LIBRARY "<CMAKE_LINKER> /NOLOGO /OUT:<TARGET> /IMPLIB:<TARGET_IMPLIB> /DLL <LINK_FLAGS> <OBJECTS> <LINK_LIBRARIES>")
set(CMAKE_C_USE_RESPONSE_FILE_FOR_OBJECTS 0)
set(CMAKE_C_USE_RESPONSE_FILE_FOR_LIBRARIES 0)
set(CMAKE_C_USE_RESPONSE_FILE_FOR_INCLUDES 0)
set(CMAKE_C_LINK_LIBRARY_FILE_FLAG "")
