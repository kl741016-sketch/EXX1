#!/bin/bash

if [ $# -lt 1 ]; then
    echo "用法: bash $0 < 0 | 1 | ... >"
    echo "   0   - 编译onebin"
    echo "   1   - 编译特定容量"
    echo "  else - 仅同步code至WSL"
    exit 1
fi

MODE=$1

WIN_DIR="$(pwd)"
WSL_DIR="$HOME/EQ1_wsl/eq1/"

mkdir -p "$WSL_DIR"

rsync -avz --delete --exclude='.git/' --exclude='Bin/' --exclude='*.pyc' --exclude='_out/' --exclude='TimHeader' --exclude='*.log' --exclude='*.htm' --exclude='.tag*' --exclude='Print.h' --exclude='rsync.sh' "$WIN_DIR/" "$WSL_DIR"

case $MODE in
    0)
        echo "  0 - 编译onebin ..."
        cd "$WSL_DIR"
        python build.py r
        echo "Windows中访问地址为："
        wslpath -w "$(pwd)"
        ;;
    1)
        echo "  1 - 编译特定容量 ..."
        cd "$WSL_DIR"
        python build.py
        echo "Windows中访问地址为："
        wslpath -w "$(pwd)"
        ;;
    *)
        echo "code已同步至WSL"
        echo "Windows中访问地址为："
        wslpath -w "$WSL_DIR"
        ;;
esac