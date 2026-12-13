# LRU Cache in C

A **Least Recently Used (LRU) cache** written in pure C, using only the standard library.

> **Status:** work in progress. See [Known limitations](#known-limitations).

## About the project

A personal challenge: build an LRU cache from the theory alone, **without copying code, watching tutorials or using AI** to write it.

## How it works

- **Doubly linked list:** keeps the usage order. The most recently used node is at the `head`, the least recently used at the `tail`.
- **Hash table with chaining:** finds a node in O(1) on average.

When a new entry exceeds `CAPACITY` (default: 3), the node at the `tail` is evicted.

The cache stores generic `void *` pointers, so it can reference data of any type. **The pointer itself is the key:** two different addresses holding equal content are different entries. The cache does not copy or free the data, so it must stay valid while cached. `NULL` is not accepted.

## Functions

| Function | Description |
|---|---|
| `put(cache, data)` | Inserts a pointer at the head, evicting the tail if the cache is full. |
| `get(cache, data)` | Returns the pointer and marks it as most recently used, or `NULL` if absent. |
| `update(cache, old, new)` | Meant to replace one entry with another. |
| `peek()` | Prints the cached addresses from most to least recently used. |

## Usage

The code currently lives in a single file, so to try this example, replace the body of `main` in `main.c`:

```c
Cache *cache = calloc(1, sizeof(Cache)); /* buckets must start as NULL */
int a = 1, b = 2, c = 3, d = 4;

put(cache, &a);
put(cache, &b);
put(cache, &c);
get(cache, &a);   /* order: a, c, b */
put(cache, &d);   /* evicts b: d, a, c */

printf("%d\n", get(cache, &b) == NULL);   /* 1 */
printf("%d\n", *(int *)get(cache, &a));   /* 1 */
```

## Build and run

```bash
gcc -Wall -Wextra main.c -o main
./main
```

The bundled `main` is a small demo that inserts three addresses and prints the cache before and after a `get`.

## Author

Bruno Bonassi Montico ([@BrunoBmontico](https://github.com/BrunoBmontico))
