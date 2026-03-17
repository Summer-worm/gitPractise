#include "credit_card_validator.h"

#include <stddef.h>
#include <stdlib.h>

/**
 * @brief 规范化输入：移除连字符 '-' 与空格
 * @param s 原始字符串，可为 NULL
 * @return 新分配的规范化字符串指针；若 s 为 NULL 或内存分配失败则返回 NULL
 *
 * @details
 * - 仅移除 '-' 与空格，其余字符保持不变；不进行合法性校验（由其他函数处理）
 * - 返回值由调用方负责释放（free）
 */
static char* normalize(const char* s) {
    size_t n = 0;
    while (s[n] != '\0') ++n;
    char* t = (char*) malloc(n + 1);
    if (!t)
        return NULL;
    size_t j = 0;
    for (size_t i = 0; i < n; ++i) {
        char c = s[i];
        if (c == '-' || c == ' ')
            continue;
        t[j++] = c;
    }
    t[j] = '\0';
    return t;
}

/**
 * @brief 判断字符串是否为非空的纯数字
 * @param s 输入字符串，可为 NULL
 * @return 1 表示全为数字且非空；0 表示为空、为 NULL 或包含非数字字符
 */
static int allDigits(const char* s) {
    if (!s)
        return 0;
    for (size_t i = 0; s[i] != '\0'; ++i) {
        if (s[i] < '0' || s[i] > '9')
            return 0;
    }
    return 1;
}

/**
 * @brief 执行 Luhn 校验算法
 * @param s 纯数字字符串（预处理后）
 * @return 1 表示通过校验；0 表示校验失败
 *
 * @details
 * - 从右至左遍历，隔位对数字翻倍；翻倍后若 > 9，则减去 9
 * - 所有位的和对 10 取模为 0 则视为合法
 */
static int luhnValid(const char* s) {
    int sum = 0;
    int parity = 0;
    size_t len = 0;
    while (s[len] != '\0') ++len;
    for (int i = (int) len - 1; i >= 0; --i) {
        int d = s[i] - '0';
        if (parity) {
            d *= 2;
            if (d > 9)
                d -= 9;
        }
        sum += d;
        parity ^= 1;
    }
    return (sum % 10) == 0;
}

/**
 * @brief 判断是否满足 VISA 规则
 * @param s 纯数字字符串
 * @return 1 表示前缀与长度匹配（以 '4' 开头，长度 13 或 16）；否则返回 0
 */
static int isVisa(const char* s) {
    size_t len = 0;
    while (s[len] != '\0') ++len;
    if (s[0] != '4')
        return 0;
    return (len == 13 || len == 16);
}

/**
 * @brief 判断是否满足 MasterCard 规则
 * @param s 纯数字字符串
 * @return 1 表示前缀与长度匹配（51–55 或 2221–2720，长度 16）；否则返回 0
 */
static int isMastercard(const char* s) {
    // TODO： Implement isMastercard
    return 0;
}

/**
 * @brief 综合执行预处理、Luhn 校验与网络类型识别，返回最终校验结果
 * @param raw 原始输入字符串，可为 NULL；允许包含 '-' 与空格
 * @return card_status 返回 VISA_VALID、MASTERCARD_VALID 或 INVALID
 *
 * @details
 * - 若输入为 NULL 或预处理后为空，或包含非数字字符，则返回 INVALID
 * - Luhn 未通过亦返回 INVALID
 * - 通过 Luhn 后根据前缀与长度判定 VISA / MasterCard，否则 INVALID
 *
 * @note 内部会为规范化字符串分配内存，使用后释放
 */
CardStatus validateCard(const char* raw) {
    char* s = normalize(raw);
    if (!s)
        return kInvalid;
    if (!allDigits(s)) {
        return kInvalid;
    }
    if (!luhnValid(s)) {
        return kInvalid;
    }
    CardStatus st = kInvalid;
    if (isVisa(s))
        st = kVisaValid;
    else if (isMastercard(s))
        st = kMastercardValid;
    return st;
}
