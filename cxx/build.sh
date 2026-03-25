#!/bin/bash
# Builds the edamame binaries
StartTime=$(date +%s)
EdamameDir=`pwd`

if [[ -z "$PybindInstall" ]]; then
    echo "Please set the PybindInstall environment variable!"
    exit
else
    echo "PybindInstall = $PybindInstall"
fi
if [[ -z "$EdamameBuild" ]]; then
    echo "Please set the EdamameBuild environment variable to either \"Debug\" or \"Release\"!"
    exit
else
    echo "EdamameBuild = $EdamameBuild"
fi

if [ -d "./bin" ]; then
    echo "Cleaning old bin directory..."
    rm -rf ./bin
fi
echo "Creating bin..."
mkdir bin

if [ -d "./build" ]; then
    echo "Cleaning old build..."
    rm -rf ./build
fi
echo "Creating build directory..."
mkdir build

cd build
echo "Building edamame..."
if [[ -z "$CMAKEFLAGS" ]]; then
    ### from ./build
    cmake ../ -DCMAKE_BUILD_TYPE=$EdamameBuild -DPybindInstall=$PybindInstall
    cmake --build .
else
    echo "using custom cmake flags: $CMAKEFLAGS"
    ### from ./build
    cmake ../ -DCMAKE_BUILD_TYPE=$EdamameBuild $CMAKEFLAGS -DPybindInstall=$PybindInstall
    cmake --build .
fi

### from ./build
echo "Installing edamame binaries..."
mv ./bin/* ../bin/.
cd ..

EndTime=$(date +%s)
ElapsedTime=$((EndTime - StartTime))

echo "edamame build finished in $ElapsedTime seconds!"
