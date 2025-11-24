# CppTrader

[![License](https://img.shields.io/badge/License-MIT-green.svg)](LICENSE)

This project includes code from CppTrader (https://github.com/hongmings/CppTrader),
which is licensed under the MIT License. 
Copyright (c) 2017-2024 Ivan Shynkarenka

C++ Trader Plus is a set of components for building high performance Trading with low latency properity.


# Features
* Linux: Test on Ubuntu 24.04
* Benchmarks
* Examples
* Tests

# Requirements
* Linux
* [cmake](https://www.cmake.org)
* [gcc](https://gcc.gnu.org)
* [git](https://git-scm.com)
* [gil](https://github.com/chronoxor/gil.git)
* [python3](https://www.python.org)

Optional:
* [clang](https://clang.llvm.org)
* [CLion](https://www.jetbrains.com/clion)
* [Cygwin](https://cygwin.com)
* [MSYS2](https://www.msys2.org)
* [MinGW](https://mingw-w64.org/doku.php)
* [Visual Studio](https://www.visualstudio.com)

# How to build?

### Linux: install required packages
```shell
sudo apt-get install -y binutils-dev uuid-dev
```

### Install [gil (git links) tool](https://github.com/chronoxor/gil)
```shell
pip3 install gil
```

### Setup repository
```shell
git clone 
cd CppTrader+
gil update
```

### Linux
```shell
mkdir builds
cd builds
cmake -DCMAKE_BUILD_TYPE=RELEASE -DCMAKE_INSTALL_PREFIX=../temp/install -G "Unix Makefiles" ..
make -j4 all
```


# Performance

Here comes several micro-benchmarks for trading components.

Benchmark environment is the following:
```
CPU architecture: AMD Ryzen 7 9800X3D 8-Core Processor
CPU logical cores: 16
CPU physical cores: 8
CPU clock speed: 5.271 GHz (max), 0.600 GHz (min)
CPU Hyper-Threading: enabled
RAM total: 31.962 GiB  
RAM free: 21.623 GiB    

```

## NASDAQ ITCH handler

Sample ITCH file could be downloaded from https://emi.nasdaq.com/ITCH

* ./cpptrader-tests-itch_handler_test --input '../01302019.NASDAQ_ITCH50'
```
ITCH processing...Done!

Processing time: 7.771 s
Total ITCH messages: 362316680
ITCH message latency: 21 ns
ITCH message throughput: 46622726 msg/s
```

## Market manager

Sample ITCH file could be downloaded from https://emi.nasdaq.com/ITCH

* ./cpptrader-tests-market_manager_test --input '../01302019.NASDAQ_ITCH50'
```
ITCH processing...Done!

Errors: 0

Processing time: 51.246 s
Total ITCH messages: 362316680
ITCH message latency: 141 ns
ITCH message throughput: 7070091 msg/s
Total market updates: 776936560
Market update latency: 65 ns
Market update throughput: 15160804 upd/s

Market statistics: 
Max symbols: 8713
Max order books: 8713
Max order book levels: 3136
Max order book orders: 3046
Max orders: 1742866

Order statistics: 
Add order operations: 189862171
Update order operations: 6387499
Delete order operations: 188172288
Execute order operations: 8075218
```

## Market manager SPSC(single producer single consumer, optimized version)


Sample ITCH file could be downloaded from https://emi.nasdaq.com/ITCH

* ./cpptrader-tests-market_manager_SPSC_test --input '../01302019.NASDAQ_ITCH50'
```
ITCH processing...Done!

Errors: 0

Processing time: 46.186 s
Total ITCH messages: 362316680
ITCH message latency: 127 ns
ITCH message throughput: 7844698 msg/s
Total market updates: 776936560
Market update latency: 59 ns
Market update throughput: 16821839 upd/s

Market statistics: 
Max symbols: 8713
Max order books: 8713
Max order book levels: 3136
Max order book orders: 3046
Max orders: 1742866

Order statistics: 
Add order operations: 189862171
Update order operations: 6387499
Delete order operations: 188172288
Execute order operations: 8075218
```

