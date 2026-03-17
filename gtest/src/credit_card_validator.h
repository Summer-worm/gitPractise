#ifndef CREDIT_CARD_VALIDATOR_H
#define CREDIT_CARD_VALIDATOR_H

/**
 * @enum CardStatus
 * @brief 信用卡校验结果枚举（强类型）
 *
 * 表示综合校验后的最终结果：
 * - kVisaValid：符合 VISA 规则并通过 Luhn
 * - kMastercardValid：符合 MasterCard 规则并通过 Luhn
 * - kInvalid：非法输入、Luhn 失败或不匹配支持的网络类型
 */
enum class CardStatus { kVisaValid, kMastercardValid, kInvalid };

/**
 * @brief 校验信用卡号并识别网络类型（VISA / MasterCard）
 * @param raw 原始输入字符串，可为 NULL；允许包含 '-' 与空格
 * @return CardStatus 返回 kVisaValid、kMastercardValid 或 kInvalid
 * @note 函数内部负责执行预处理、Luhn 校验与网络识别
 */
CardStatus validateCard(const char* raw) noexcept;

#endif
