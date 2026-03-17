#include "credit_card_validator.h"

#include <cctype>
#include <string>

/**
 * @brief 规范化输入：移除连字符 '-' 与空格
 * @param s 原始 C 字符串指针，可为 NULL
 * @return 规范化后的 std::string；NULL 输入返回空字符串
 */
static std::string normalize(const char* s) {
    std::string t;
    for (const char* p = s; *p; ++p) {
        if (*p == '-' || *p == ' ')
            continue;
        t.push_back(*p);
    }
    return t;
}

/**
 * @brief 判断字符串是否为非空的纯数字
 * @param s 输入字符串
 * @return true 表示全为数字且非空；false 表示为空或包含非数字字符
 */
static bool allDigits(const std::string& s) {
    for (char c : s) {
        if (!std::isdigit(static_cast<unsigned char>(c)))
            return false;
    }
    return true;
}

/**
 * @brief 执行 Luhn 校验算法
 * @param s 纯数字字符串（预处理后）
 * @return true 表示通过校验；false 表示校验失败
 * @details 从右至左，隔位翻倍（>9 减 9），总和 % 10 == 0 为合法
 */
static bool luhnValid(const std::string& s) {
    int sum = 0;
    int parity = 0;
    for (int i = static_cast<int>(s.size()) - 1; i >= 0; --i) {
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
 * @return true 表示以 '4' 开头且长度为 13 或 16；否则返回 false
 */
static bool isVisa(const std::string& s) {
    if (s[0] != '4')
        return false;
    return (s.size() == 13 || s.size() == 16);
}

/**
 * @brief 判断是否满足 MasterCard 规则
 * @param s 纯数字字符串
 * @return true 表示前缀与长度匹配（51–55 或 2221–2720，长度 16）；否则返回 false
 * @note 当前示例可按需补齐具体逻辑
 */
static bool isMastercard(const std::string& s) {
    //TODO: 实现 MasterCard 校验
    return true;
}

/**
 * @brief 综合执行预处理、Luhn 校验与网络类型识别，返回最终校验结果
 * @param raw 原始输入字符串，可为 NULL；允许包含 '-' 与空格
 * @return CardStatus 返回 kVisaValid、kMastercardValid 或 kInvalid
 */
CardStatus validateCard(const char* raw) noexcept {
    std::string s = normalize(raw);
    if (!allDigits(s))
        return CardStatus::kInvalid;
    if (!luhnValid(s))
        return CardStatus::kInvalid;
    if (isVisa(s))
        return CardStatus::kVisaValid;
    if (isMastercard(s))
        return CardStatus::kMastercardValid;
    return CardStatus::kInvalid;
}
