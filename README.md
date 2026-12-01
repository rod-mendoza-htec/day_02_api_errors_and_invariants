# Day 2 — Error Handling, Contracts, and Invariant Checking
Turn Day 1 container into a defensive library with explicit error results.

## Compilation
```bash
cmake -S . -B build
cmake --build build
```

## Tests
```bash
ctest --test-dir build --output-on-failure -V
```

## List Tests
```bash
ctest --test-dir build --N
```

## Index
- `head`: index of the oldest element in the buffer. This is the element removed when a pop occurs.
- `tail`: index where a new element (push) will be stored.

## Invariants

- `size` <= INT_RING_CAPACITY: there won't be more elements stored than its capacity.
- `head` < INT_RING_CAPACITY: read index always points to a valid position
- `tail` < INT_RING_CAPACITY: write index always points to a valid position

## Questions

1. **Which conditions are expected runtime states, and which indicate
caller or internal programming errors?**
- Expected runtime states: EMPTY, FULL, OK
- Internal error: CORRUPT
- Caller error: NULL
2. **Why is an output parameter useful for a pop operation that can
fail?**
- pop takes out an int value from the ring, and there isn't a value that can represent the failure.

3. **Why must a failure leave both the ring and output value unchanged?**
- In case the program needs to use the same ring and avoid garbage values in the output.
4. **When would an assertion be preferable to returning an error code?**
- Whenever the failure is due to something that should never happen if the code is correct, for example, an internal invariant violation. 

5. **What are the disadvantages of exposing all structure fields in the
public header?**
- Like in the corrupt tests, the user is able to corrupt the ring.
- Whenever the structure changes, the code that uses it will break.