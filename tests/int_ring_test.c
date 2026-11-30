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

void test_push_pop(void){
    int valor;

    TEST_ASSERT_EQUAL(RING_OK, int_ring_push(&ring, 1));
    TEST_ASSERT_EQUAL(1, int_ring_size(&ring));
    TEST_ASSERT_FALSE(int_ring_is_empty(&ring));
    TEST_ASSERT_EQUAL(RING_OK, int_ring_peek(&ring, &valor));
    TEST_ASSERT_EQUAL(1, valor);
    TEST_ASSERT_EQUAL(RING_OK, int_ring_pop(&ring, &valor));
    TEST_ASSERT_TRUE(int_ring_is_empty(&ring));
}

void test_FIFO_ordering(void){
    int valor;

    int_ring_push(&ring, 1);
    int_ring_push(&ring, 2);
    int_ring_push(&ring, 3);
    int_ring_pop(&ring, &valor);
    TEST_ASSERT_EQUAL(1, valor);
    int_ring_pop(&ring, &valor);
    TEST_ASSERT_EQUAL(2, valor);
    int_ring_pop(&ring, &valor);
    TEST_ASSERT_EQUAL(3, valor);

    TEST_ASSERT_TRUE(int_ring_is_empty(&ring));
}

void test_is_buffer_full(void){
    int_ring_push(&ring, 1);
    int_ring_push(&ring, 1);
    int_ring_push(&ring, 1);
    int_ring_push(&ring, 1);
    int_ring_push(&ring, 1);
    int_ring_push(&ring, 1);
    int_ring_push(&ring, 1);
    int_ring_push(&ring, 1);
    TEST_ASSERT_TRUE(int_ring_is_full(&ring));
}

void test_full_reject(void){
    int_ring_push(&ring, 1);
    int_ring_push(&ring, 1);
    int_ring_push(&ring, 1);
    int_ring_push(&ring, 1);
    int_ring_push(&ring, 1);
    int_ring_push(&ring, 1);
    int_ring_push(&ring, 1);
    int_ring_push(&ring, 1);
    TEST_ASSERT_TRUE(int_ring_is_full(&ring));
    TEST_ASSERT_EQUAL(RING_ERROR_FULL, int_ring_push(&ring, 1));   
}

void test_empty_reject(void){
    int x;
    TEST_ASSERT_TRUE(int_ring_is_empty(&ring));
    TEST_ASSERT_EQUAL(RING_ERROR_EMPTY, int_ring_peek(&ring, &x));
    TEST_ASSERT_EQUAL(RING_ERROR_EMPTY, int_ring_pop(&ring, &x));
}

void test_wrap_around(void){
    int x;
    for(unsigned int i = 0U; i < 2*INT_RING_CAPACITY; i++){
        
        TEST_ASSERT_EQUAL(RING_OK, int_ring_push(&ring, 1));
        TEST_ASSERT_EQUAL(RING_OK, int_ring_pop(&ring, &x));
    }
}

void test_reuse_empty_buffer(void){
    int x;
    int_ring_push(&ring, 1);
    int_ring_push(&ring, 1);
    int_ring_push(&ring, 1);
    int_ring_push(&ring, 1);
    int_ring_pop(&ring, &x);
    int_ring_pop(&ring, &x);
    int_ring_pop(&ring, &x);
    int_ring_pop(&ring, &x);

    TEST_ASSERT_TRUE(int_ring_is_empty(&ring));
    
    TEST_ASSERT_EQUAL(RING_ERROR_EMPTY,int_ring_pop(&ring, &x));
    TEST_ASSERT_EQUAL(RING_OK, int_ring_push(&ring, 10));
    TEST_ASSERT_EQUAL(RING_OK, int_ring_pop(&ring, &x));
    TEST_ASSERT_EQUAL(x, 10);

}

void test_null_pointer(void){
    TEST_ASSERT_EQUAL(RING_ERROR_NULL, int_ring_push(NULL, 5));
}

int main(void){
    UNITY_BEGIN();
    RUN_TEST(test_initial_buffer);
    RUN_TEST(test_push_pop);
    RUN_TEST(test_FIFO_ordering);
    RUN_TEST(test_is_buffer_full);
    RUN_TEST(test_full_reject);
    RUN_TEST(test_empty_reject);
    RUN_TEST(test_wrap_around);
    RUN_TEST(test_reuse_empty_buffer);
    RUN_TEST(test_null_pointer);

    return UNITY_END();
}

