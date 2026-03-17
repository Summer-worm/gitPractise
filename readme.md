# TDD 题目：信用卡号校验器（VISA / MasterCard）

## 描述

- 校验信用卡号合法性，支持 VISA 与 MasterCard 两种网络。
- 允许输入中包含连字符 `-` 与空格，它们不参与校验；其他非数字字符视为非法。
- 使用 Luhn 校验算法判定号码合法性；再依据前缀与长度判定网络类型。

## 行为与规则

- 预处理：移除 `-` 与空格；其余字符必须为数字。
- Luhn 算法：
  - 从校验位左侧开始，隔位对数字作翻倍；翻倍后若 >9，则减去 9。
  - 将所有处理后数字与校验位求和；`sum % 10 == 0` 视为通过。

  ```mermaid
  flowchart TD
    S[输入 已移除 '-' 与空格 ] --> V{是否全为数字?}
    V -- 否 --> X[INVALID]
    V -- 是 --> R[从右向左遍历各位]
    R --> P{当前位置需要翻倍?}
    P -- 是 --> D[值 *= 2]
    D --> N{值 > 9?}
    N -- 是 --> M[值 -= 9]
    N -- 否 --> Q[保持值]
    M --> A[累加到 sum]
    Q --> A
    A --> T{遍历结束?}
    T -- 否 --> R
    T -- 是 --> J{sum % 10 == 0?}
    J -- 是 --> OK[合法]
    J -- 否 --> X
  ```
- VISA：
  - 以 `4` 开头；长度为 13 或 16。
  - 需通过 Luhn。
- MasterCard：
  - 以 `51–55` 或 `2221–2720` 开头；长度为 16。
  - 需通过 Luhn。

## 输出

- 返回：`VISA_VALID` / `MASTERCARD_VALID` / `INVALID`。

## 技术要求

- 提供 C++（GoogleTest）与 C（Unity）两套实现与测试。
- 严格 TDD：按照红-绿-重构的小步迭代；每个功能点独立一轮迭代与提交。

## 示例


| 输入                      | 输出               | 说明                                     |
| ------------------------- | ------------------ | ---------------------------------------- |
| "4111-1111-1111-1111"     | `VISA_VALID`        | 标准 VISA 16 位，含连字符                 |
| " 4111 1111 1111 1111 "   | `VISA_VALID`        | 含空格，预处理后合法                      |
| "4222222222222"           | `VISA_VALID`        | VISA 13 位合法                            |
| "4012888888881881"        | `VISA_VALID`        | 无分隔符，直接合法                         |
| "4111111111111112"        | `INVALID`           | Luhn 校验错误                             |
| "5555-5555-5555-4444"     | `MASTERCARD_VALID`  | MasterCard 51–55 前缀合法                 |
| "5105105105105100"        | `MASTERCARD_VALID`  | 经典测试号，合法                          |
| "2221 0000 0000 0009"     | `MASTERCARD_VALID`  | MasterCard 2221–2720 前缀合法             |
| "2721 0000 0000 0001"     | `INVALID`           | 前缀 2721 超出范围                        |
| "5500-0000-0000-0004"     | `MASTERCARD_VALID`  | MasterCard 55 前缀，Luhn 合法              |
| "4111_1111_1111_1111"     | `INVALID`           | 含下划线非法                              |
| "4111X11111111111"        | `INVALID`           | 含字母非法                                |
| "!@#$%^&*()"              | `INVALID`           | 全为非法字符                              |
| ""                        | `INVALID`           | 空字符串                                  |
| "5555-5555 5555-4444"     | `MASTERCARD_VALID`  | MasterCard 含空格与连字符                 |
| "4222-2222 2222-2"        | `VISA_VALID`        | VISA 13 位，含分隔符                      |
| "2720 9900 0000 0007"     | `MASTERCARD_VALID`  | MasterCard 2720 边界合法                  |
| "2220 0000 0000 0000"     | `INVALID`           | MasterCard 前缀 2220 越界                 |
| "411111111111"            | `INVALID`           | VISA 长度 12 错误                         |
| "411111111111111"         | `INVALID`           | VISA 长度 15 错误                         |
| "55555555555544440"       | `INVALID`           | MasterCard 长度 17 错误                   |
| " - - - - "               | `INVALID`           | 仅分隔符，归一化为空                     |
| `NULL`                    | `INVALID`           | NULL 指针输入                            |

## 测试覆盖

- 正例：
  - VISA 16 位纯数字、含分隔符、前后空格
  - VISA 13 位边界长度
  - MasterCard 51–55 前缀、2221–2720 新段前缀、含分隔符
- 负例：
  - Luhn 校验失败、前缀越界（如 2721）、长度错误
  - 非法字符（下划线、字母、标点）、空字符串、NULL 输入


## 代码格式化

- 提供统一的 clang-format 规则文件：[.clang-format](file:///home/yang/work/cleancodekatas/examination/credit_card_validator/.clang-format)
- 在子项目下执行格式化：
  - C（Unity）：`make -C examination/credit_card_validator/unity format`
  - C++（gtest）：`make -C examination/credit_card_validator/gtest format`
- 需安装 clang-format；上述命令会格式化 src/ 与 tests/ 下的源文件

## 考试要求

- 创建权限的branch， 命名 方式：`credit_card_validator-<your_name>`
- 已经实现部分功能，要求：
  - 0. 按照 TDD 红绿重构模式实现
  - 1. 修改已有 bug
  - 2. 实现 MasterCard 校验（含两段前缀：51–55 与 2221–2720）
  - 3. 重构代码保证符合鸿泉编码规范
  - 4. 圈复杂度 < 10
  - 5. 每个函数 < 40 行

## 评分标准

- Bug 修复 + 边界条件处理，需 UT 覆盖（30%）
- MasterCard 实现（30%）
- 编码规范 + 代码整洁度（10%）
- TDD 流程完整性（20%）
- Git Commit log 与小步提交（10%）

## 提交要求

- 每一轮 RED / GREEN / REFACTOR 需分别提交且信息清晰。
- 使用约定式提交（Conventional Commits）。
- 测试覆盖典型、边界与非法路径；代码清晰、函数短小。
- 完整的测试代码
- 实现代码

## TDD 建议迭代顺序

- 第 1 轮：纯数字 VISA 16 位合法（最小正例）
- 第 2 轮：移除连字符与空格（预处理）
- 第 3 轮：Luhn 校验错误用例（负例）
- 第 4 轮：VISA 13 位合法（边界长度）
- 第 5 轮：非法字符（下划线、字母）
- 第 6 轮：MasterCard 51–55 前缀合法
- 第 7 轮：MasterCard 2221–2720 前缀合法
- 第 8 轮：前缀越界与长度错误用例
