# 1945 Raylib
Welcome to a school project that consists in recreating the game ***Strikers 1945***.

The CMake files support both builds for linux and for windows, and to build the project you can run the following commands:
```shell
cmake -B <folder_name> # I recommand calling the folder build
cmake --build <folder_name>
```

Then to run the executable file you can:
1. On Windows:
    - On CMD: from the project folder you can run `./<folder_name>/Debug/1945.exe`.
    - From File explorer: Enter the folder you built and inside the "Debug" folder you'll be able to find the executable. Double click it and it'll start.
2. On Linux:
    - On console: from the project folder you can run `./<folder_name>/1945`.
    - From File manager: Enter the folder you built and it you'll be able to find the executable. Double click it and it'll start.

If you want to compile it by hand, you can use the following command (LLVM):
**Windows**:
```shell
clang -I include -o ./bin/1945.exe ./src/*.c -L lib -l raylibdll
```

**Linux**:
```shell
clang -I include -o ./bin/1945 ./src/*.c ./lib/linux/libraylib.a -lm -lpthread -ldl -lGL -lX11
```