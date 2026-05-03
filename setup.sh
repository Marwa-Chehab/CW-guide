#!/bin/bash

path_openocd="/home/marwa/Documents/riscv-openocd-0.10.0-2019.05.1-x86_64-linux-ubuntu14"
path_gcc="/home/marwa/Documents/riscv64-unknown-elf-gcc-8.2.0-2019.05.3-x86_64-linux-ubuntu14"
path_qemu="/home/marwa/Documents/riscv-qemu-3.1.0-2019.05.1-x86_64-linux-ubuntu14"

if [ -x "$path_openocd/bin/openocd" ]; then
  export PATH="$path_openocd/bin:$PATH"
else
  echo "openocd non trouvé dans $path_openocd/bin"
fi

if [ -x "$path_gcc/bin/riscv64-unknown-elf-gcc" ]; then
  export PATH="$path_gcc/bin:$PATH"
else
  echo "GCC RISC-V non trouvé dans $path_gcc/bin"
fi

echo "🛠️ PATH configuré."

echo "openocd version :"
openocd --version
echo "gcc version : "
riscv64-unknown-elf-gcc --version
echo "Activation de l'environnement : "
source ~/.cwvenv/bin/activate
cd chipwhisperer/jupyter
jupyter notebook



