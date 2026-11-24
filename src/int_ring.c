#include <stdbool.h>
#include <stddef.h>
#include "../include/int_ring.h"

RingResult int_ring_init(IntRing* ring){
    if(ring != NULL){
        ring->head = 0;
        ring->tail = 0;
        ring->size = 0;
        return RING_OK;
    }
    return RING_ERROR_NULL;
}

RingResult int_ring_push(IntRing* ring, int value){
    if (ring == NULL || int_ring_is_full(ring)){
        return false;
    }
    ring->data[ring->tail] = value;
    ring->tail = (ring->tail + 1) % INT_RING_CAPACITY;
    ring->size++;
    return true;
}

RingResult int_ring_pop(IntRing* ring, int* value){
    if (ring == NULL || int_ring_is_empty(ring)){
        return false;
    }
    *value = ring->data[ring->head];
    ring->head = (ring->head + 1) % INT_RING_CAPACITY;
    ring->size--;
    return true;
}
RingResult int_ring_peek(const IntRing* ring, int* value){
    if (ring == NULL || int_ring_is_empty(ring)){
        return false;
    }
    *value = ring->data[ring->head];
    return true;
}

bool int_ring_is_empty(const IntRing* ring){
    if(ring == NULL){
        return false;
    }
    return ring->size == 0;
}
bool int_ring_is_full(const IntRing* ring){
    if(ring == NULL){
        return false;
    }
    return ring->size == INT_RING_CAPACITY;
}
size_t int_ring_size(const IntRing* ring){
    if(ring == NULL){
        return false;
    }
    return ring->size;
}