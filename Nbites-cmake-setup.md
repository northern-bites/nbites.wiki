For some background, make sure to look at [[Compilation]] and [[Makefiles]] first!

### CMake
We use [CMake](http://www.cmake.org/) to generate a Makefile that is then used to build our code. CMake parses files written in special CMake syntax for directions in which to generate targets and all of such. We run the cmake command in the target build folder of choice (e.g. for qtool the source is in src/qtool but all of the generated buold files are in build/qtool) and give it the target source directory. CMake will then look for a file called CMakeLists.txt to parse. Then this file will include any other files that need to be parsed and so forth.

You may wonder where the cmake command is called! We wrap it in a Makefile under a virtual target! A quick look at [the QTool Makefile](https://github.com/northern-bites/nbites/blob/master/src/qtool/Makefile) reveals that the `build` target depends on the target `$(GEN_MAKEFILE) = build/qtool/Makefile` to be present. If it's not present then the commands under the `$(GEN_MAKEFILE)` target are executed. The last one is the actual cmake command!

### CCMake
`ccmake` is short for curses-gui cmake cache editor. The curses-gui part means it uses the curses library to build its gui, which is a command line gui library. That explains the looks!

What it does is it allows you to quickly edit the cmake configuration cache file for a particular build. When CMake first gets run, it can be configured by passing -DVAR_NAME=value, for example -DUSE_MOTION=OFF or -DROBOT_NAME=marvin. Then it stores all of these variables used in configuring in a cache file in the build directory, so the user doesn't have to input his configuration options each file. By running `ccmake` and giving it the path to the cache file (usually it's in the build directory), then you can quickly edit some of the options, then re-build the project with the new options.

Again, the command is wrapped in our Makefile so that it is automatically called when we call some targets (like `make cross` or `make straight`)!.

CCMake could, in theory, be swapped in for any other cmake cache editor (like cmake-gui) or you could even manually edit the cache file if you're hardcore enough :) .

### CMakeLists.txt
You should first check out this handy [tutorial](http://www.cs.swarthmore.edu/~adanner/tips/cmake.php) and also this [official one](http://www.cmake.org/cmake/help/cmake_tutorial.html).

The way CMake is set up with our code is that the topmost CMakeLists.txt will include each subdirectory with a CMakeLists.txt file using the command `add_subdirectory()`. Each CMakeLists.txt usually defines one (or more) target libraries, each comprised of source files residing in the same folder as the CMakeLists.txt file. Also, each of these CMakeLists.txt files will declare the include directories they depend on, the other targets their target library depends on and all of the external dependencies (usually found with `find_package()`). Sometimes it will also configure some files, add some custom targets or run some tests (more on this later). All of these lesser libraries get linked in the end in the target overarching binary (be in the man library or the qtool executable).

### Find_package
Once in a while we want to import some external libraries and includes for use in our code. The problem is the installation point of these files changes from system to system! Well, CMake addresses this issue with the inclusion of so-called CMake find modules that one can call easily with the command `find_package()`.