# ***Template SKSE Project for Skyrim SE - CommonLibSSE-NG***

## ***Runtime requirements***

- [Skyrim Script Extender (SKSE)](https://skse.silverlock.org/)
- [Address Library for SKSE Plugins](https://www.nexusmods.com/skyrimspecialedition/mods/32444)

## ***Build requirements***

- [CMake](https://cmake.org/)
- [vcpkg](https://vcpkg.io/en/)
- [Visual Studio Community 2022](https://visualstudio.microsoft.com/vs/community/)
- [CommonLibSSE-NG](https://github.com/alandtse/CommonLibVR/tree/ng)

#### ***CommonLibSSE-NG***

CommonLibSSE-NG is used as a git-submodule by default. To use with overlay-ports, remove the submodule and edit vcpkg.json. Add "commonlibsse-ng" as a dependency and remove it's dependencies.

Since v16, CommonLibSSE-NG takes its `REX` utilities from [commonlib-shared](https://github.com/libxse/commonlib-shared) and needs **C++23**. The template is set up for this:

- `vcpkg-configuration.json` pins the vcpkg registry baseline that CommonLibSSE-NG uses and adds the submodule's `cmake/ports` as an overlay (it provides `commonlib-shared`). Your vcpkg itself must still be recent, because ports at that baseline use newer vcpkg helper scripts: in your `VCPKG_ROOT`, run `git pull` and then `bootstrap-vcpkg.bat`.
- `REX::INI` settings are enabled with `COMMONLIB_INI` in `CMakeLists.txt` (the old `REX_OPTION_INI` define is gone). For `REX::JSON` or `REX::TOML`, set `COMMONLIB_JSON` / `COMMONLIB_TOML` to `ON` and add the matching `json` / `toml` feature to `commonlib-shared` in `vcpkg.json`.
- `fmt` is no longer pulled in. spdlog uses `std::format`, so use `std::format` too.

## ***Building***

Edit the CMakeLists.txt to configure plugin information (Project name, author etc.)

In `Developer Command Prompt for VS 2022` or `Developer PowerShell for VS 2022`, run:

~~~
git clone
~~~

then

~~~
git submodule init
git submodule update --remote
~~~

then

~~~
.\_Build.bat
~~~

or

~~~
.\cmake\build.ps1
~~~

or

~~~
cmake -B build -S . --preset release --fresh
cmake --build build --preset release
~~~

Then get the .dll in build/Release, or the .zip (ready to install using mod manager) in build.

## ***File local.cmake***

CMake will use a file named local.cmake (project root), in this file you can add something like:

~~~
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy "bin\\$<CONFIG>\\${PROJECT_NAME}.dll" "C:\\games\\Skyrim\\Data\\SKSE\\Plugins\\${PROJECT_NAME}.dll"
    COMMAND ${CMAKE_COMMAND} -E copy "bin\\$<CONFIG>\\${PROJECT_NAME}.pdb" "C:\\games\\Skyrim\\Data\\SKSE\\Plugins\\${PROJECT_NAME}.pdb"
)
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND "C:\\games\\Skyrim\\skse64_loader.exe" WORKING_DIRECTORY "C:\\games\\Skyrim"
)
~~~

## Credits
- Original template by epinter [SKSE ClibNG Template](https://github.com/epinter/skse-clibng-template)