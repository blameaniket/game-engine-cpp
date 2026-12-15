
# getting started

## dependencies

- `gcc` toolchain (for windows, read below)
- `glfw`, `glad` as opengl loader, `freetype` for font rendering, and `imgui`
    for rendering debug ui
- `nob.h` by tsoding as the build system. [link to tsoding nob.h](https://github.com/tsoding/nob.h)

## build instructions

to build the project do the following:

```bash
gcc nob.c -o nob
./nob
```

the executable is compiled inside the `build/` directory. after building is
finished run the executable as `./build/app`.

### for windows:

NOTE for windows: as `gcc` is not natively available on windows you can install
`gcc` through mingw, this project was made using winlibs, so using mingw may
cause some issues.

```cmd
gcc nob.c -o nob.exe
.\nob.exe
```

then run the executable with `.\build\app.exe`

### build options:

- `./nob run`: checks if the source files have been edited or not, if edited
  then it compiles and runs the binary, if not then it only runs the binary

- `./nob export_compile_flags`: exports the compile flags for the project into
  `compile_flags.txt`. this is important if you want your lsp to understand
  your project includes and not show errors.

