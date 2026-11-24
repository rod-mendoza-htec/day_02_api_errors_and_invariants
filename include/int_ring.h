#ifndef INT_RING_H
#define INT_RING_H

#include <stdbool.h>
#include <stddef.h>
#define INT_RING_CAPACITY 8U

typedef struct {
    int data[INT_RING_CAPACITY];
    size_t head;
    size_t tail;
    size_t size;
} IntRing;

typedef enum {
    RING_OK = 0,
    RING_ERROR_NULL,
    RING_ERROR_EMPTY,
    RING_ERROR_FULL,
    RING_ERROR_CORRUPT
} RingResult;

RingResult int_ring_init(IntRing* ring);
RingResult int_ring_push(IntRing* ring, int value);
RingResult int_ring_pop(IntRing* ring, int* value);
RingResult int_ring_peek(const IntRing* ring, int* value);
RingResult int_ring_validate(const IntRing* ring);
const char* ring_result_string(RingResult result);

bool int_ring_is_empty(const IntRing* ring);
bool int_ring_is_full(const IntRing* ring);
size_t int_ring_size(const IntRing* ring);

#endif