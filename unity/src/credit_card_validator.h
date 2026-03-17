#ifndef CREDIT_CARD_VALIDATOR_H_
#define CREDIT_CARD_VALIDATOR_H_

/**
 * @enum card_status
 * @brief 信用卡校验结果枚举
 *
 * 表示对输入卡号进行预处理与 Luhn 校验后，结合网络类型识别的最终结果。
 * - VISA_VALID：卡号符合 VISA 规则（以 4 开头，长度 13 或 16）且通过 Luhn 校验
 * - MASTERCARD_VALID：卡号符合 MasterCard 规则（51–55 或 2221–2720，长度 16）且通过 Luhn
 * - INVALID：输入非法、未通过 Luhn，或不匹配任何受支持的网络类型
 */
typedef enum { kVisaValid, kMastercardValid, kInvalid } CardStatus;

/**
 * @brief 校验信用卡号并识别网络类型（VISA / MasterCard）
 * @param raw 原始输入字符串，可为 NULL；允许包含连字符 '-' 与空格，它们在预处理中会被移除
 * @return card_status 返回 VISA_VALID、MASTERCARD_VALID 或 INVALID
 *
 * @details
 * 1) 预处理：移除 '-' 与空格；其余字符必须为数字，否则视为 INVALID
 * 2) Luhn：对预处理后的数字串执行 Luhn 校验；失败则返回 INVALID
 * 3) 识别：
 *    - VISA：以 '4' 开头，长度为 13 或 16
 *    - MasterCard：前缀 51–55 或 2221–2720，长度为 16
 *
 * @note 该函数不在外部暴露实现细节，调用方无需自行执行预处理或 Luhn 校验
 */
CardStatus validateCard(const char* raw);

#endif
