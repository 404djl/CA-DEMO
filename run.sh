#!/bin/bash

export ANDROID_NDK_HOME=/home/dnj4wx/tools/android-ndk-r27d

rm -rf build

cmake -S . -B build \
	-DCMAKE_TOOLCHAIN_FILE=$ANDROID_NDK_HOME/build/cmake/android.toolchain.cmake \
	-DANDROID_ABI=arm64-v8a \
	-DANDROID_PLATFORM=android-26

cmake --build build

