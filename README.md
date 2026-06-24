# Smart Hospital Patient Management System

This is a demo Smart Hospital Management System built in C++ using OOP and a Qt Widgets GUI. It demonstrates advanced OOP concepts: inheritance, polymorphism, abstract classes, operator overloading, dynamic memory, exception handling and file I/O.

Build (Qt6 + CMake):

```bash
mkdir build && cd build
cmake ..
cmake --build . --config Release
./hospital_app
```

Files of interest:
- `src/include/*.h` — class headers
- `src/impl/*.cpp` — implementations
- `src/MainWindow.cpp, src/main.cpp` — GUI and entry
- `data/*.txt` — persistent data files

See `docs/UML.md` for class diagrams and flowcharts.
