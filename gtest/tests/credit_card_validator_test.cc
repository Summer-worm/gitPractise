#include "credit_card_validator.h"

#include <gtest/gtest.h>

TEST(Visa, DigitsOnly16Valid) {
    EXPECT_EQ(CardStatus::kVisaValid, validateCard("4111111111111111"));
}
