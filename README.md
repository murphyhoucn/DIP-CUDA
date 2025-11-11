# img-processing-cuda
Forked from: https://github.com/ConsciousML/img-processing-cuda

# Project Env
``` bash
# lsb_release -a
No LSB modules are available.
Distributor ID: Ubuntu
Description:    Ubuntu 20.04.6 LTS
Release:        20.04
Codename:       focal

# g++ --version
g++ (Ubuntu 9.4.0-1ubuntu1~20.04.3) 9.4.0
Copyright (C) 2019 Free Software Foundation, Inc.
This is free software; see the source for copying conditions.  There is NO
warranty; not even for MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

# gcc --version
gcc (Ubuntu 9.4.0-1ubuntu1~20.04.3) 9.4.0
Copyright (C) 2019 Free Software Foundation, Inc.
This is free software; see the source for copying conditions.  There is NO
warranty; not even for MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

# nvcc -V
nvcc: NVIDIA (R) Cuda compiler driver
Copyright (c) 2005-2021 NVIDIA Corporation
Built on Mon_May__3_19:15:13_PDT_2021
Cuda compilation tools, release 11.3, V11.3.109
Build cuda_11.3.r11.3/compiler.29920130_0

# cmake --version
cmake version 3.16.3

# pkg-config --modversion opencv4
4.8.0
```

# C++ Google 编程规范
- https://zh-google-styleguide.readthedocs.io/en/latest/google-cpp-styleguide/

**长话短说：C++没有一个“官方统一”的规范。**

不像Python（有PEP 8）或Go（有`gofmt`），C++的世界里存在几个主流的、相互竞争的“流派”。你选择的规范通常取决于你的团队、项目或个人偏好。

### 总结：主流风格对比表

| 规范元素 | Google 风格 (混合型) | C++ 核心准则 (纯粹型) |
| :--- | :--- | :--- |
| **变量** | `snake_case` (e.g., `int my_var;`) | `snake_case` (e.g., `int my_var;`) |
| **函数** | `UpperCamelCase` (e.g., `void MyFunction();`) | `snake_case` (e.g., `void my_function();`) |
| **类/结构体** | `UpperCamelCase` (e.g., `class MyClass;`) | `UpperCamelCase` (e.g., `class MyClass;`) |
| **类成员变量**| `snake_case_` (带后缀下划线, e.g., `int m_member_var;` 或 `int member_var_;`) | `snake_case` (e.g., `int member_var;`) (不推荐 `m_` 前缀) |
| **常量/宏** | `kUpperCamelCase` (e.g., `const int kMaxCount = 10;`) 或 `ALL_CAPS` | `ALL_CAPS` (e.g., `const int MAX_COUNT = 10;`) |
| **大括号 { }** | **K\&R 风格** (不换行) | **K\&R 风格** (不换行) |
| **缩进** | 2 个空格 | 2 或 4 个空格 |


# Record

## 2025.11.11 
- OpenCV env config: https://blog.cosmicdusty.cc/post/Knowledge/OpenCV-CPP/
- 2023 年 C++ 生态系统报告：https://blog.jetbrains.com/clion/2024/01/the-cpp-ecosystem-in-2023/
  - C++17目前占比最大，C++20版本占后面可能会登顶。
![C++ standards trends](https://blog.jetbrains.com/wp-content/uploads/2024/01/standards_trends.png)






# Image Processing with CUDA C++

## Objective
The objective of this project is to implement from scratch in CUDA C++ various image processing algorithms.
A Cpu and a Gpu version of the following algorithms is implemented and commented:
- Canny Edge Detection
- Non Local-Means De-Noising
- K-Nearest Neighbors De-Noising
- Convolution Blurring
- Pixelize

We benchmarked the [Gpu](https://github.com/ConsciousML/canny-edge-cuda/blob/master/src/gpu/bench/benchs.ipynb) and [Cpu](https://github.com/ConsciousML/canny-edge-cuda/blob/master/src/cpu/bench/benchs.ipynb) version.

## Setup:
Make sure you have a CUDA capable GPU and install cudatoolkit for your OS.
Then run:
```bash
    cd src/gpu
    mkdir build && cd build
    cmake ..
    make
```

## Algorithms :
### Canny Edge Detection
![nlm](images/edge_detect.jpg)
<br>
Detects the edges of an image.
<br>

Usage:
```bash
    ./main <image_path> edge_detect
```

### Non Local-Means De-noising
![nlm](images/nlm_results.jpg)
<br>
Removes the grain of an image.
<br>
Benchmark:
- Cpu:

<img src="images/bench_cpu_nlm_514.png" height="256" width="414">

- Gpu:

<img src="images/bench_gpu_nlm_514.png" height="256" width="414">

Usage:
```bash
    ./main <image_path> nlm <conv_size> <hyper_param>
```

### K-Nearest Neighbors De-noising
![nlm](images/knn_results.jpg)
<br>
Removes the noise of an image using the KNN algorithm.
<br>
Benchmark:
- Cpu:

<img src="images/bench_cpu_knn.png" height="256" width="414">

- Gpu:

<img src="images/bench_gpu_knn.png" height="256" width="414">

Usage:
```bash
    ./main <image_path> nlm <conv_size> <block_radius> <weight_decay>
```

### Convolution Blurring
![conv_res](images/conv_res.jpg)
<br>
Blurs an image using the convolution operator.
<br>
Usage:
```bash
    ./main <image_path> conv <conv_size>
    ./main <image_path> shared_conv <conv_size>
```
Use `shared_conv` for an optimized version using shared memory.

### Pixelize
![conv_res](images/pixelize.jpg)
<br>
Pixelizes an image.
<br>
Usage
```bash
    ./main <image_path> pixelize <conv_size>
```
