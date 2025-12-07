#! /bin/bash
rm -rf build
mkdir build
cd build
cmake ../CMakeLists.txt
make
./main