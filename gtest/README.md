# 信用卡号校验器（C++ / GoogleTest）

## 目标

- 以 TDD 方式实现信用卡号校验器，支持 VISA 与 MasterCard
- 使用本地 Makefile 与 vendor 的 GoogleTest 源码，不依赖 CMake
- 先本地编译 gtest 为库（.a/.so），后链接到工程测试

## 目录结构

- src/：题目接口与参考实现
  - [credit_card_validator.h]
  - [credit_card_validator.cpp]
- tests/：GoogleTest 用例
  - [credit_card_validator_test.cc]
- vendor/：本地 gtest 源码目录
  - [googletest]
- 构建脚本
  - [Makefile]

## 构建与运行

```bash
make clean
make
make test
```

- 若希望库重新构建可执行：`make gtest_clean` 再 `make`
- 当前实现与用例均已通过，作为参考解；练习 TDD 时可从占位实现开始迭代

## 代码格式化

- 使用仓库内的 clang-format 规则（自动向上查找 [.clang-format](../.clang-format)）
- 在 gtest 目录执行：

```bash
make format
```

- 会格式化 src/ 与 tests/ 下的 C/C++ 源文件；需已安装 clang-format

