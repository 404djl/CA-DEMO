
# ta_loader

`ta_loader` 是一个用于在 Android ARM64 设备上通过 QSEECom 接口加载 Qualcomm TrustZone TA 的简单测试程序。

当前程序会调用 `QSEECom_start_app()`，尝试从设备上的 TA 路径加载指定的 trusted application。

## 项目结构

```text
ta_loader/
├── CMakeLists.txt
├── loader.cpp
├── run.sh
├── include/
│   └── QSEEComAPI.h
└── libs/
    └── arm64-v8a/
        └── libQSEEComAPI.so
```

## 依赖环境

需要准备 Android NDK。

当前 `run.sh` 中使用的 NDK 路径是：

```bash
/home/dnj4wx/tools/android-ndk-r27d
```

如果你的 NDK 安装在其他位置，需要修改 `run.sh` 里的这一行：

```bash
export ANDROID_NDK_HOME=/home/dnj4wx/tools/android-ndk-r27d
```

## 编译方法

推荐直接运行：

```bash
run.sh
```

如果没有执行权限，先执行：

```bash
chmod +x run.sh
run.sh
```

`run.sh` 做了以下事情：

```bash
export ANDROID_NDK_HOME=/home/dnj4wx/tools/android-ndk-r27d
```

设置 Android NDK 路径。

```bash
rm -rf build
```

删除旧的构建目录，避免之前的 CMake 缓存影响本次编译。

```bash
cmake -S . -B build \
    -DCMAKE_TOOLCHAIN_FILE=$ANDROID_NDK_HOME/build/cmake/android.toolchain.cmake \
    -DANDROID_ABI=arm64-v8a \
    -DANDROID_PLATFORM=android-26
```

使用 Android NDK 的 CMake toolchain 进行交叉编译配置。

参数说明：

- `-S .`：源码目录是当前目录
- `-B build`：构建目录是 `build`
- `-DCMAKE_TOOLCHAIN_FILE=...`：指定 Android NDK 交叉编译工具链
- `-DANDROID_ABI=arm64-v8a`：目标平台是 Android ARM64
- `-DANDROID_PLATFORM=android-26`：目标 Android API level 是 26

```bash
cmake --build build
```

开始编译并链接，生成可执行文件。

编译成功后，输出文件位于：

```text
build/ta_loader
```

## 手动编译命令

如果不使用 `run.sh`，也可以手动执行：

```bash
export ANDROID_NDK_HOME=/home/dnj4wx/tools/android-ndk-r27d

rm -rf build

cmake -S . -B build \
    -DCMAKE_TOOLCHAIN_FILE=$ANDROID_NDK_HOME/build/cmake/android.toolchain.cmake \
    -DANDROID_ABI=arm64-v8a \
    -DANDROID_PLATFORM=android-26

cmake --build build
```

## 程序行为

当前 [loader.cpp](loader.cpp) 中加载的 TA 路径是：

```cpp
"/vendor/firmware_mnt/image"
```

TA 名称是：

```cpp
"smplap64"
```

也就是说程序会尝试加载：

```text
/vendor/firmware_mnt/image/smplap64
```

核心调用如下：

```cpp
int ret = QSEECom_start_app(
        &handle,
        "/vendor/firmware_mnt/image",
        "smplap64",
        4096);
```

参数说明：

- `handle`：QSEECom 返回的应用句柄
- `"/vendor/firmware_mnt/image"`：TA 所在目录
- `"smplap64"`：TA 名称
- `4096`：共享缓冲区大小

如果加载成功，程序会输出：

```text
TA loaded successfully!
```

然后调用：

```cpp
QSEECom_shutdown_app(&handle);
```

卸载 TA 并释放资源。

## 推送到 Android 设备运行

编译完成后，可以将可执行文件推送到 Android 设备：

```bash
adb push build/ta_loader /data/local/tmp/
adb shell chmod +x /data/local/tmp/ta_loader
adb shell /data/local/tmp/ta_loader
```

如果目标设备上没有对应的 `libQSEEComAPI.so`，需要同时推送依赖库：

```bash
adb push libQSEEComAPI.so /data/local/tmp/
adb shell 'cd /data/local/tmp && LD_LIBRARY_PATH=/data/local/tmp ./ta_loader'
```

如果设备系统路径中已经存在 `libQSEEComAPI.so`，则通常不需要手动设置 `LD_LIBRARY_PATH`。

## 常见问题

### 1. unable to find library -lQSEEComAPI

说明链接器找不到 `libQSEEComAPI.so`。

当前工程在 [CMakeLists.txt](CMakeLists.txt) 中直接指定了库路径：

```cmake
set(QSEECOMAPI_LIB ${CMAKE_CURRENT_SOURCE_DIR}/libs/arm64-v8a/libQSEEComAPI.so)
```

因此需要确认文件存在：

```bash
ls libs/arm64-v8a/libQSEEComAPI.so
```

### 2. file in wrong format

如果看到类似错误：

```text
libQSEEComAPI.so: error adding symbols: file in wrong format
```

说明用了本机 Linux 编译器去链接 Android ARM64 的 `.so`。

错误原因通常是直接执行了：

```bash
cmake -S . -B build
cmake --build build
```

这样会使用 `/usr/bin/g++` 编译 x86_64 Linux 程序。

正确方式是使用 Android NDK toolchain：

```bash
./run.sh
```

或者手动指定：

```bash
-DCMAKE_TOOLCHAIN_FILE=$ANDROID_NDK_HOME/build/cmake/android.toolchain.cmake
-DANDROID_ABI=arm64-v8a
```

### 3. QSEECom_start_app 返回负数

如果程序运行后输出：

```text
QSEECom_start_app ret=-X
```

说明 TA 加载失败。常见原因包括：

- 设备上不存在对应 TA 文件
- TA 名称不正确
- TA 路径不正确
- 当前进程权限不足
- 设备系统不支持当前 QSEECom 接口
- `libQSEEComAPI.so` 与设备系统版本不匹配

可以先在设备上检查 TA 文件是否存在：

```bash
adb shell ls /vendor/firmware_mnt/image
```

确认其中是否有 `smplap64` 对应的 TA 文件。
```

补一句：你这个 README 重点应该强调“必须用 Android NDK 编译”，因为之前的错误核心就是拿 Linux x86_64 编译器去链接 Android ARM64 的库。