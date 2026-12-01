#include "unity.h"
#include "int_ring.h"
#include <stdio.h>

IntRing ring;

void setUp(void){
    int_ring_init(&ring);
}
void tearDown(void){}

static void ring_equal(const IntRing* old, const IntRing* new){
    TEST_ASSERT_EQUAL(old->size, new->size);
    TEST_ASSERT_EQUAL(old->head, new->head);
    TEST_ASSERT_EQUAL(old->tail, new->tail);
}

void test_null_pointer(void){
    int value;
    TEST_ASSERT_EQUAL(RING_ERROR_NULL, int_ring_init(NULL));
    TEST_ASSERT_EQUAL(RING_ERROR_NULL, int_ring_pop(NULL, &value));
    TEST_ASSERT_EQUAL(RING_ERROR_NULL, int_ring_peek(NULL, &value));
    TEST_ASSERT_EQUAL(RING_ERROR_NULL, int_ring_push(NULL, 1));
    TEST_ASSERT_EQUAL(RING_ERROR_NULL, int_ring_validate(NULL));

}

void test_output_null_pointer(void){
    TEST_ASSERT_EQUAL(RING_OK, int_ring_push(&ring, 1));
    IntRing snapshot = ring;

    TEST_ASSERT_EQUAL(RING_ERROR_NULL, int_ring_pop(&ring, NULL));
    ring_equal(&snapshot, &ring);
    TEST_ASSERT_EQUAL(RING_ERROR_NULL, int_ring_peek(&ring, NULL));
    ring_equal(&snapshot, &ring);
} 

void test_output_unchanged(void){
    int value = 999;
    TEST_ASSERT_EQUAL(RING_ERROR_EMPTY, int_ring_pop(&ring, &value));
    TEST_ASSERT_EQUAL(999, value);
    TEST_ASSERT_EQUAL(RING_ERROR_EMPTY, int_ring_peek(&ring, &value));
    TEST_ASSERT_EQUAL(999, value);

    TEST_ASSERT_EQUAL(RING_OK, int_ring_push(&ring, 10)); 
    TEST_ASSERT_EQUAL(RING_OK, int_ring_push(&ring, 20));   

    TEST_ASSERT_EQUAL(RING_ERROR_NULL, int_ring_pop(NULL, &value));
    TEST_ASSERT_EQUAL(999, value);
    TEST_ASSERT_EQUAL(RING_ERROR_NULL, int_ring_peek(NULL, &value));
    TEST_ASSERT_EQUAL(999, value);

    TEST_ASSERT_EQUAL(RING_OK, int_ring_pop(&ring, &value)); 
    TEST_ASSERT_EQUAL(RING_OK, int_ring_pop(&ring, &value)); 

    TEST_ASSERT_EQUAL(RING_ERROR_EMPTY, int_ring_pop(&ring, &value));
    TEST_ASSERT_EQUAL(20, value); 
    TEST_ASSERT_EQUAL(RING_ERROR_EMPTY, int_ring_peek(&ring, &value)); 
    TEST_ASSERT_EQUAL(20, value); 

}

void test_state_unchanged(void){
    IntRing snapshot1 = ring;
    int value;

    TEST_ASSERT_EQUAL(RING_ERROR_EMPTY, int_ring_pop(&ring, &value));
    ring_equal(&snapshot1, &ring);
    TEST_ASSERT_EQUAL(RING_ERROR_EMPTY, int_ring_peek(&ring, &value));
    ring_equal(&snapshot1, &ring);

    TEST_ASSERT_EQUAL(RING_OK, int_ring_push(&ring, 10)); 
    IntRing snapshot2 = ring;

    TEST_ASSERT_EQUAL(RING_ERROR_NULL, int_ring_pop(&ring, NULL));
    ring_equal(&snapshot2, &ring);
    TEST_ASSERT_EQUAL(RING_ERROR_NULL, int_ring_peek(&ring, NULL));
    ring_equal(&snapshot2, &ring);

    TEST_ASSERT_EQUAL(RING_OK, int_ring_push(&ring, 20));
    TEST_ASSERT_EQUAL(RING_OK, int_ring_push(&ring, 10)); 
    TEST_ASSERT_EQUAL(RING_OK, int_ring_push(&ring, 20));
    TEST_ASSERT_EQUAL(RING_OK, int_ring_push(&ring, 10)); 
    TEST_ASSERT_EQUAL(RING_OK, int_ring_push(&ring, 20));
    TEST_ASSERT_EQUAL(RING_OK, int_ring_push(&ring, 10)); 
    TEST_ASSERT_EQUAL(RING_OK, int_ring_push(&ring, 20));

    IntRing snapshot3 = ring;

    TEST_ASSERT_EQUAL(RING_ERROR_FULL, int_ring_push(&ring, 10));
    ring_equal(&snapshot3, &ring);
}

void test_corrupted_size(void){
    int value;
    ring.size = INT_RING_CAPACITY+1;
    TEST_ASSERT_EQUAL(RING_ERROR_CORRUPT, int_ring_validate(&ring));
    TEST_ASSERT_EQUAL(RING_ERROR_CORRUPT, int_ring_push(&ring, 20));
    TEST_ASSERT_EQUAL(RING_ERROR_CORRUPT, int_ring_pop(&ring, &value));
    TEST_ASSERT_EQUAL(RING_ERROR_CORRUPT, int_ring_peek(&ring, &value));
}

void test_corrupted_head(void){
    int value;
    ring.head = INT_RING_CAPACITY+1;
    TEST_ASSERT_EQUAL(RING_ERROR_CORRUPT, int_ring_validate(&ring));
    TEST_ASSERT_EQUAL(RING_ERROR_CORRUPT, int_ring_push(&ring, 20));
    TEST_ASSERT_EQUAL(RING_ERROR_CORRUPT, int_ring_pop(&ring, &value));
    TEST_ASSERT_EQUAL(RING_ERROR_CORRUPT, int_ring_peek(&ring, &value));
}

void test_corrupted_tail(void){
    int value;
    ring.tail = INT_RING_CAPACITY+1;
    TEST_ASSERT_EQUAL(RING_ERROR_CORRUPT, int_ring_validate(&ring));
    TEST_ASSERT_EQUAL(RING_ERROR_CORRUPT, int_ring_push(&ring, 20));
    TEST_ASSERT_EQUAL(RING_ERROR_CORRUPT, int_ring_pop(&ring, &value));
    TEST_ASSERT_EQUAL(RING_ERROR_CORRUPT, int_ring_peek(&ring, &value));
}

void test_strings(void){
    const char* string;

    string = ring_result_string(RING_OK);
    TEST_ASSERT_EQUAL_STRING("RING_OK", string);
    string = ring_result_string(RING_ERROR_NULL);
    TEST_ASSERT_EQUAL_STRING("RING_ERROR_NULL", string);
    string = ring_result_string(RING_ERROR_EMPTY);
    TEST_ASSERT_EQUAL_STRING("RING_ERROR_EMPTY", string);
    string = ring_result_string(RING_ERROR_FULL);
    TEST_ASSERT_EQUAL_STRING("RING_ERROR_FULL", string);
    string = ring_result_string(RING_ERROR_CORRUPT);
    TEST_ASSERT_EQUAL_STRING("RING_ERROR_CORRUPT", string);
}

void test_unknown_result(void){
    const char* string;

    string = ring_result_string(RING_ERROR_CORRUPT+1);
    TEST_ASSERT_EQUAL_STRING("Unknown", string);
}

int main(void){
    UNITY_BEGIN();
    RUN_TEST(test_null_pointer);
    RUN_TEST(test_output_null_pointer);
    RUN_TEST(test_output_unchanged);
    RUN_TEST(test_state_unchanged);
    RUN_TEST(test_corrupted_size);
    RUN_TEST(test_corrupted_head);
    RUN_TEST(test_corrupted_tail);
    RUN_TEST(test_strings);
    RUN_TEST(test_unknown_result);
    return UNITY_END();
}

