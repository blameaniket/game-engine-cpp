
# getting started

## dependencies

- `gcc` as compiler
- `glfw`, opengl (glad.h by dav1d.de), and `freetype`, they are already
  vendored with the project, and can be found in the `external/` directory.
- `nob.h` by tsoding as the build system. [link to tsoding nob.h](https://github.com/tsoding/nob.h)

## build instructions

to build the project do the following:

```bash
gcc nob.c -o nob
./nob
```

the executable is compiled inside the `build/` directory. after building is
finished run the executable as `./build/app`.

NOTE for windows: as `gcc` is not natively available on windows you can install
`gcc` through mingw, but this project uses winlibs which provides all the mingw
binaries, so you might as well use that.

### for windows:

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

