#include "unity.h"
#include "int_ring.h"
#include <stdio.h>

IntRing ring;

void setUp(void){
    int_ring_init(&ring);
}
void tearDown(void){}

void test_initial_buffer(void){
    TEST_ASSERT_TRUE(int_ring_is_empty(&ring));
}


int main(void){
    UNITY_BEGIN();
    RUN_TEST(test_initial_buffer);

    return UNITY_END();
}

