# Notebook

## 从 .cpp 到可执行程序
1. 预处理(Preprocessing)
- 处理`#include "xx.h"`，把要“include”的文件里的内容“复制-粘贴”过来；
- 处理`#define`；
- 处理注释的内容；
2. 编译(Compilation)
- 单独处理每一个.cpp的文件：使用编译器把每个.cpp文件编译成 .o文件，但这个过程中的每个文件都是彼此独立的；
3. 链接(Linking)
- 链接器 (Linker) (通常是ld，由G++自动调用) 登场。
- 链接器把`main.o`,`x.o`, 和 `OpenCV` 库文件全部链接在一起，最终生成了一个单独的、完整的可执行文件 my_program。

## 常见编译器
- G++/GCC: (GNU Compiler Collection) Linux 与开源世界。gcc 通常指 C 语言，g++ 指 C++ (它会告诉链接器自动链接 C++ 标准库)。
- MSVC: (Microsoft Visual C++) Windows 平台和 Visual Studio 。
- Clang: (发音是 "k-lang") 一个更现代、速度更快的编译器，由LLVM项目孵化，背后有Apple、Google等巨头支持。它以极快的编译速度和极其友好的错误提示而闻名。

cppreference.com (C++爱好者的“圣经”) 维护着一个非常详细的编译器支持列表，你可以精确查到某个特性（比如 std::span）是从哪个版本开始支持的。：https://en.cppreference.com/w/cpp/compiler_support.html

## Makefile 与 CMake
### Makefile
- 对于简单的工程，可以直接用 g++ 的命令来编译，如`g++ main.cpp xx.cpp -o my_program $(pkg-config --cflags --libs opencv4)`。
- 若是复杂工程，则需要 Makefile 来手动书写编译规则。make 工具会根据 Makefile 规则来分析依赖关系，进而完成编译。
- 但是存在一个问题！Makefile 非常难写！而且它不能跨平台（Windows 上的 Makefile 和 Linux 上的完全不同）。

### CMake
- CMake 工具能根据 `CMakeLists.txt` 来生成复杂的 `Makefile`。

### 编译系统流程
1. 运行 `cmake .`, 根据 `CMakeLists.txt` 自动生成 `Makefile`;
2. 运行 `make`，读取生成 `Makefile`，并调用 `g++` 来编译和链接程序。

现代C++项目几乎都使用 CMake：你只用写一份简单的 CMakeLists.txt，它就能在 Linux (生成 Makefile)、Windows (生成 Visual Studio 解决方案 .sln) 和 macOS (生成 Xcode 项目) 上跨平台地构建你的工程。


# g++ 编译

`g++` 是 GCC (GNU 编译器套装) 中的C++编译器。掌握它的基本用法是理解C++工程构建的第一步。

这里是一份从最简单到最完整的 `g++` 用法指南。

### 1\.

最简单的编译：“一步到位”

这是最基本的形式，`g++` 会自动完成“编译”和“链接”两个阶段。

**命令：**

```bash
# 编译一个名为 hello.cpp 的文件
g++ hello.cpp
```

  * **会发生什么？**
    1.  `g++` 编译 `hello.cpp`。
    2.  它会链接C++标准库。
    3.  它会生成一个**可执行文件**，默认名字叫 `a.out`。
  * **如何运行？**
    ```bash
    ./a.out
    ```

-----

### 2\.

指定输出文件名 (使用 `-o`)

你肯定不想你的程序总是叫 `a.out`。使用 `-o` (output) 标志来命名你的可执行文件。

**命令：**

```bash
# -o 后面跟的是你想要的输出文件名
g++ -o hello hello.cpp
```

  * **会发生什么？** 生成一个名为 `hello` 的可执行文件。
  * **如何运行？**
    ```bash
    ./hello
    ```

-----

### 3\.

添加“必用”的编译标志

在实际开发中，你**永远**不应该只用 `g++ hello.cpp`。你至少需要添加三个标志来帮助你写出更好、更规范的代码。

  * **`-std=...`**: 指定C++标准。C++有很多版本（C++11, 14, 17, 20）。你应该明确告诉编译器你用的是哪个版本。
  * **`-Wall`**: 开启**所有** (All) **警告** (Warnings)。编译器会“唠叨”你，指出你代码中潜在的问题（比如使用了未初始化的变量）。**这是一个极好的习惯。**
  * **`-g`**: 包含**调试** (Debug) 信息。这会使你的可执行文件变大，但它允许你使用调试器（如 GDB）逐行跟踪你的代码、查看变量。

**推荐的“开发模式”命令：**

```bash
# 使用C++17标准，开启所有警告，并包含调试信息
g++ -std=c++17 -Wall -g -o hello hello.cpp
```

-----

### 4\.

编译多文件项目 (真正的C++工程)

当你的项目变大时（比如你有 `main.cpp`, `A.cpp`, `A.h`），你不会把所有文件都放在一行命令里。正确的做法是“**先编译，再链接**”。

#### 阶段 1: 编译 (Compile)

使用 `-c` 标志告诉 `g++` **只编译，不链接**。这会把你的 `.cpp` 文件（源代码）翻译成 `.o` 文件（目标文件，即机器码）。

**命令：**

```bash
# 编译 main.cpp，生成 main.o
g++ -std=c++17 -Wall -g -c main.cpp

# 编译 A.cpp，生成 A.o
g++ -std=c++17 -Wall -g -c A.cpp
```

  * **会发生什么？** 现在你的文件夹里有了 `main.o` 和 `A.o`。它们是半成品，还不能运行。

#### 阶段 2: 链接 (Link)

现在，你把所有的 `.o` 半成品“粘”在一起，生成最终的可执行文件。

**命令：**

```bash
# 链接 main.o 和 A.o，生成 my_program
g++ -g -o my_program main.o A.o
```

  * **为什么这么做？**
    **效率！** 假设你的项目有100个文件。如果你只修改了 `A.cpp`，你**只需要重新编译 A.cpp**（`g++ -c A.cpp`），然后重新链接所有 `.o` 文件。你不需要重新编译其他99个未改动的文件，这能节省大量时间。(`Makefile` 和 `CMake` 就是自动帮你管理这个过程的工具)。

-----

### 5\.

链接外部库 (比如你的OpenCV)

你的 `main.cpp` 里写了 `#include <opencv2/core.hpp>`。`g++` 不知道去哪里找这个文件，你必须告诉它。

这里有三个新的、至关重要的标志：

  * **`-I` (Include)**: 告诉**编译器**去哪里找**头文件 (`.h`, `.hpp`)**。
  * **`-L` (Library Path)**: 告诉**链接器**去哪里找**库文件 (`.so`, `.a`)**。
  * **`-l` (Link)**: 告诉**链接器***哪个*库文件是你需要的。

#### 

以你的OpenCV为例：

**命令 (“一步到位”的完整版)：**

```bash
g++ -std=c++17 -Wall -g \
    -o my_app main.cpp A.cpp \
    -I/usr/local/include/opencv4 \
    -L/usr/local/lib \
    -lopencv_core -lopencv_imgproc -lopencv_highgui
```

**分解这个命令：**

  * `g++ ...`: 调用编译器。
  * `-o my_app main.cpp A.cpp`: 把 `main.cpp` 和 `A.cpp` 编译并链接，生成 `my_app`。
  * **`-I/usr/local/include/opencv4`**:
      * 告诉编译器：“嘿，如果在默认路径找不到头文件，也去 `/usr/local/include/opencv4` 这个文件夹里找找。” (告诉它 `opencv2/core.hpp` 在哪里)
  * **`-L/usr/local/lib`**:
      * 告诉链接器：“嘿，如果在默认路径找不到库，也去 `/usr/local/lib` 这个文件夹里找找。”
  * **`-lopencv_core`**:
      * 告诉链接器：“去找一个叫 `libopencv_core.so` (或 `.a`) 的文件，并把它链接进来。” (注意：`-l` 后面跟的名字会**自动添加 `lib` 前缀和 `.so` / `.a` 后缀**)。
  * **`-lopencv_imgproc`**:
      * “再去找 `libopencv_imgproc.so` 并链接进来。”
  * **`-lopencv_highgui`**:
      * “再去找 `libopencv_highgui.so` 并链接进来。”

-----

### 总结 (命令备忘录)

| 标志 | 名字 | 作用 (在哪个阶段?) | 示例 |
| :--- | :--- | :--- | :--- |
| **(无)** | 输入文件 | 要编译的源代码 | `main.cpp` |
| **`-o`** | Output (输出) | 指定输出的可执行文件名 (链接阶段) | `-o my_program` |
| **`-std`**| Standard (标准) | 指定C++语言标准 (编译阶段) | `-std=c++17` |
| **`-g`** | Debug (调试) | 包含调试信息 (编译 & 链接) | `-g` |
| **`-Wall`** | Warnings All (所有警告) | 开启大部分的编译器警告 (编译阶段) | `-Wall` |
| **`-c`** | Compile (编译) | **只编译**，不链接，生成 `.o` 文件 | `g++ -c main.cpp` |
| **`-I`** | Include (包含路径) | 添加头文件搜索路径 (编译阶段) | `-I/path/to/headers` |
| **`-L`** | Library Path (库路径) | 添加库文件搜索路径 (链接阶段) | `-L/path/to/libs` |
| **`-l`** | Link (链接库) | 指定要链接的库的**名字** (链接阶段) | `-lopencv_core` |


# C++ 编程规范

下面我为你分解当今最主流的几种规范。

-----

### 1\. 命名规范 (Naming Conventions)

命名法是代码风格中最直观的部分。主要有两大阵营：

#### 阵营 A: `snake_case` (下划线风格)

这种风格使用**小写字母**，并用**下划线**分隔单词。

  * **变量:** `int current_user_count;`
  * **函数:** `void print_user_report()`
  * **常量/宏:** `const int MAX_CONNECTIONS = 100;` (全大写是几乎所有风格的共识)
  * **类/结构体:** `class UserProfile;` (类名通常还是用大驼峰`CamelCase`)

**谁在用?**

  * **C++ 标准库 (STL):** `std::vector`, `std::unordered_map`, `std::string` 都是这种。
  * **C++ 核心准则 (C++ Core Guidelines):** 这是由C++之父 Bjarne Stroustrup 和微软等公司主导的现代C++最佳实践，它推荐 `snake_case`。
  * **Boost 库:** C++最著名的第三方库之一。

#### 阵营 B: `CamelCase` (驼峰风格)

这种风格通过**大写每个单词的首字母**来连接它们。

  * **小驼峰 (lowerCamelCase):** 首个单词小写，其余首字母大写。
      * **变量:** `int currentUserCount;`
      * **函数:** `void printUserReport();`
  * **大驼峰 (UpperCamelCase / PascalCase):** 所有单词首字母都大写。
      * **类/结构体:** `class UserProfile;` (这在两个阵营中几乎是共识)

**谁在用?**

  * **Google C++ 风格指南:** 这是非常流行的一个规范。
      * **类/函数:** `UpperCamelCase`
      * **变量:** `snake_case` (Google是混合使用)
  * **Qt 框架:** 一个著名的C++ GUI库。
  * **Unreal Engine (虚幻引擎):** 游戏开发巨头，广泛使用大驼峰 `UpperCamelCase`。

-----

### 2\. 大括号 { } 的位置

你问的“大括号是不是新起一行”是编程界最“神圣”的战争之一。这主要有两种风格：

#### 风格 1: K\&R 风格 (大括号**不**新起一行)

也称为“1TBS (One True Brace Style)”。它将**起始大括号放在与声明同一行的末尾**。

```cpp
void myFunction(bool condition) 
{
    if (condition) {
        // ...代码...
    } else {
        // ...代码...
    }
}
```

  * **优点:** 代码更“紧凑”，垂直空间占用小。
  * **谁在用:** **Google**, **C++ 核心准则 (及微软的现代推荐)**, C++标准库源码, Linux 内核, Java。

#### 风格 2: Allman 风格 (大括号**新起一行**)

这种风格将**起始大括号单独放在新的一行**，并与它的声明对齐。

```cpp
void myFunction(bool condition)
{
    if (condition)
    {
        // ...代码...
    }
    else
    {
        // ...代码...
    }
}
```

  * **优点:** 代码块的“开始”和“结束”在视觉上完全对齐，结构非常清晰，易于阅读。
  * **谁在用:** **微软** (这是Visual Studio的默认格式，也是C\#的官方风格), Unreal Engine, Qt。
