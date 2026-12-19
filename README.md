
# getting started

## build dependencies

NOTE: currently supported on **Linux** and **Windows** (MinGW/LLVM `clang++`
with C++20). supporting macOS requires extending the configurer and adding a
`build_macos.cpp` stage.

clone the repo recusively to recursively pull all its dependencies

```bash
git clone --recursive https://github.com/blameaniket/game-engine-cpp
```

the following static libraries needs to be built before the main project can be built:
- glfw: `external/glfw/build/src/libglfw3.a` this is built through the glfw's own cmake
- glad: `build/glad/libglad.a` if not present the build system detects it and builds it
- imgui: `build/imgui/libimgui.a` same with it also, if not present the build system detects it and builds it
- freetype: `external/freetype/objs/.libs/libfreetype.a` this is built through the freetypes makefile

for example, for **linux** do the following:
- glfw (`external/glfw/build/src/libglfw3.a`):
```
cd external/glfw
mkdir -p build
cmake ..
make
```

- freetype (`external/freetype/objs/.libs/libfreetype.a`):
```
cd external/freetype
./autogen.sh
./configure
make
```

## build instructions

to build the project do the following, this project uses `nob.h` by tsoding as
the build system. [link to tsoding nob.h](https://github.com/tsoding/nob.h)

### for linux:

```bash
clang++ nob.cpp -o nob
./nob config linux
./nob
```

the executable is compiled inside the `build/` directory. after building is
finished run the executable as `./build/app`.

### for windows:

NOTE: this project was built using mingw toolchain for windows, `clang` from the
mingw toolchain was used to build and test the project

```cmd
clang++ nob.cpp -o nob.exe
.\nob.exe config windows
.\nob.exe
```

then run the executable with `.\build\app.exe`

### build options:
- `./nob` (or `.\nob.exe`): Regenerates `config_logger.h` if needed, rebuilds
  Stage 2 (nob_stage2), and updates `build/app` (or `build/app.exe`).
- `./nob config <linux|windows>`: writes the target macro into `build/config.h`.
- `./nob run`: checks if the source files have been edited or not, if edited
  then it compiles and runs the binary, if not then it only runs the binary
- `./nob export_compile_flags`: exports the compile flags for the project into
  `compile_flags.txt`. this is important if you want your lsp to understand
  your project includes and not show errors.

