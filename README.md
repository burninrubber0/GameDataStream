# GameDataStream

A subclass of [QDataStream](https://doc.qt.io/qt-6/qdatastream.html) intended to make handling video game assets easier.

Its main features include updated pointer and string handling, along with platform-based byte order and bit width differentiation.

## Usage

You must have [Qt 6](https://doc.qt.io/qt-6/get-and-install-qt.html) installed, preferably with it in PATH and with `CMAKE_PREFIX_PATH` set.

To retrieve GameDataStream for use in your project, use FetchContent and link the library:

```cmake
include(FetchContent)
find_package(Qt6 COMPONENTS Core REQUIRED)
FetchContent_Declare(
  GameDataStream
  GIT_REPOSITORY https://github.com/burninrubber0/GameDataStream.git
  GIT_TAG        v2.0.0 # Or whichever is the latest version
)
FetchContent_MakeAvailable(GameDataStream)
# ...
target_link_libraries(ExampleProject PRIVATE GameDataStream::GameDataStream Qt6::Core)
```

Then, in your code:

```cpp
#include <gamedatastream.h>
#include <QFile>
// ...
auto file = QFile("C:\\Example.bin");
auto stream = GameDataStream(&file, GameDataStream::Platform::PC64);
```

From there, usage is similar to QDataStream. Further documentation is available on the [wiki](https://github.com/burninrubber0/GameDataStream/wiki).

## Building

Assuming CMake is in PATH:

```sh
cd /path/to/gamedatastream
cmake -B build
```

## Compatibility

For projects using older versions, 2.0.0 introduced several breaking and potentially breaking changes. The previous version of GameDataStream remains available on the [v1 branch](https://github.com/burninrubber0/GameDataStream/tree/v1).
