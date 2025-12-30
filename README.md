### Fixed-Size Memory Pool (C)

A simple fixed-size memory pool allocator written in C for learning and systems-level experimentation.

This allocator uses an embedded free list and provides O(1) allocation and deallocation for objects of a single size.

### Features

- Fixed-size chunk allocation

- Constant-time alloc / free

- No fragmentation

- Embedded free list (no extra metadata allocations)

- Optional debug assertions

- Simple, minimal API

#API

`Pool * init_pool(int16_t chunk_num, int16_t chunk_size);`\
`void * palloc(Pool *p);`\
`void pfree(Pool *p, void *n);`\
`void destroy_pool(Pool *p);`

### Debug Mode

Enable debug checks by compiling with:

`-DPOOL_DEBUG`


Enables:

- bounds checks

- alignment checks

- double-free detection

### Usage Contract (IMPORTANT)

- You may write at most elem_size bytes

- Writing past a chunk corrupts the entire pool

- Double free is undefined behavior (or asserted in debug)

- Pool assumes trusted code

### Example
```c
Pool * p = init_pool(128, sizeof(int));

int *x = palloc(&p);
*x = 42;

pfree(&p, x);
destroy_pool(p);

```
