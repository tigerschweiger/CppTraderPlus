#!bin/bash

mkdir builds
cd builds

cmake -DCMAKE_BUILD_TYPE=RELEASE -DCMAKE_INSTALL_PREFIX=../temp/install -G "Unix Makefiles" ..
make -j4 all

ctest -V

make -j4 install
