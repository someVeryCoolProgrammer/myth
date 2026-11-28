# About

Myth os is a: free, fast, open-source, privacy respecting, easy to use, general purpose operating system.

# Getting started 

Python3 is also recommend.

```shell
git clone --depth 1 https://github.com/someVeryCoolProgrammer/myth.git

sudo apt install -y qemu-system make dosfstools mtools clang-format

cd myth

mkdir bin

make

qemu-system-x86_64 bin/main_floppy.img
```
