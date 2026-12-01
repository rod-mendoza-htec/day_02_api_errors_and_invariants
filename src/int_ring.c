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
    RingResult result = int_ring_validate(ring); 
    if (result != RING_OK){
        return result; 
    }
    if (int_ring_is_full(ring)){
        return RING_ERROR_FULL;
    }

    ring->data[ring->tail] = value;
    ring->tail = (ring->tail + 1) % INT_RING_CAPACITY;
    ring->size++;
    return RING_OK;
}

RingResult int_ring_pop(IntRing* ring, int* value){
    RingResult result = int_ring_validate(ring); 
    if (result != RING_OK){
        return result; 
    }
    if (value == NULL){
        return RING_ERROR_NULL;
    }
    if(int_ring_is_empty(ring)){
        return RING_ERROR_EMPTY;
    }
   
    
    *value = ring->data[ring->head];
    ring->head = (ring->head + 1) % INT_RING_CAPACITY;
    ring->size--;
    return RING_OK;
}
RingResult int_ring_peek(const IntRing* ring, int* value){
    RingResult result = int_ring_validate(ring); 
    if (result != RING_OK){
        return result; 
    }
    if (value == NULL){
        return RING_ERROR_NULL;
    }
    if(int_ring_is_empty(ring)){
        return RING_ERROR_EMPTY;
    }
    *value = ring->data[ring->head];
    return RING_OK;
}

RingResult int_ring_validate(const IntRing* ring){
    if (ring == NULL){
        return RING_ERROR_NULL;
    }

    if (ring->size > INT_RING_CAPACITY ||
        ring->head > INT_RING_CAPACITY ||
        ring->tail > INT_RING_CAPACITY){

            return RING_ERROR_CORRUPT;
        }
       
    return RING_OK;
}

const char* ring_result_string(RingResult result){
    switch(result){
        case RING_OK:               return "RING_OK";
        case RING_ERROR_NULL:       return "RING_ERROR_NULL";
        case RING_ERROR_EMPTY:      return "RING_ERROR_EMPTY";    
        case RING_ERROR_FULL:       return "RING_ERROR_FULL";
        case RING_ERROR_CORRUPT:    return "RING_ERROR_CORRUPT";   
        default:                    return "Unknown";
    }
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