set(CMAKE_SYSTEM_NAME Windows)

set(CMAKE_C_COMPILER "C:/LLVM/bin/clang.exe")
set(CMAKE_CXX_COMPILER "C:/LLVM/bin/clang++.exe")

set(CMAKE_C_COMPILER_TARGET "x86_64-w64-windows-gnu")
set(CMAKE_CXX_COMPILER_TARGET "x86_64-w64-windows-gnu")

set(CMAKE_EXE_LINKER_FLAGS_INIT "-fuse-ld=lld")
set(CMAKE_MODULE_LINKER_FLAGS_INIT "-fuse-ld=lld")
set(CMAKE_SHARED_LINKER_FLAGS_INIT "-fuse-ld=lld")

set(CMAKE_SYSROOT "C:/mingw64")
