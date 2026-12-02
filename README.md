One of my training projects. An attempt to implement a favorite childhood game using SFML - Battletoads & DoubleDragon (SEGA)

![Pic](https://github.com/LopatinAV26/BTDD/assets/82997099/0c1a7733-c6ef-4462-ad6a-91883e4544a4)

## Static build

Use CMake 3.28 or later, Git, and a C++20 toolchain. On the first configure,
CMake downloads SFML 3.1.0 and its dependencies. The SFML graphics, window and
system modules are linked statically.

### Windows (Visual Studio, x64)

Install Visual Studio with the **Desktop development with C++** workload.

```powershell
cmake -S . -B build/windows-static -A x64
cmake --build build/windows-static --config Release --parallel
Set-Location build/windows-static/Release
.\btdd.exe
```

The MSVC runtime is linked statically.

### Linux (GCC, X11)

On Debian or Ubuntu, install the compiler and development packages. Install
CMake 3.28 or later if your distribution supplies an older version.

```sh
sudo apt install build-essential git libgl1-mesa-dev libx11-dev libxrandr-dev libxcursor-dev libxi-dev libudev-dev
cmake -S . -B build/linux-static -DCMAKE_BUILD_TYPE=Release
cmake --build build/linux-static --parallel 2
cd build/linux-static
./btdd
```

GCC links libstdc++ and libgcc statically. The Linux executable uses shared
system libraries for glibc, X11, OpenGL and udev.

### Game resources

Place the game textures in `Resources/Textures` in the source directory before
configuring. The build copies `Resources` next to the executable. Run from
that directory so the game can find its assets. The debug overlay uses the
optional `Resources/Fonts/Droid Sans Mono Slashed.ttf`.
