#include "credit_card_validator.h"

#include "unity/unity.h"

void setUp(void) {
}
void tearDown(void) {
}

void TestVisaDigitsOnlyValid(void) {
    TEST_ASSERT_EQUAL_INT(kVisaValid, validateCard("4111111111111111"));
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(TestVisaDigitsOnlyValid);
    return UNITY_END();
}
