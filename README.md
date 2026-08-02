# JerryBoree — Generic Data Structures in C

A management system built on top of a full set of **generic data structures implemented from scratch in C** — no external libraries. Written for the Advanced Programming course at Ben-Gurion University (Assignment 3).

The interesting part of this project is not the application, it is the data-structure layer underneath it.

## The data structures

All three are fully generic: they store `void*` elements and receive function pointers for copying, freeing, comparing and printing, so the same implementation works for any element type.

| Structure | Notes |
|---|---|
| `LinkedList` | Generic linked list with element-agnostic copy/free/compare/print behaviour, plus search by key |
| `KeyValuePair` | Generic pair that owns both its key and its value, with independent destructors for each |
| `HashTable` | Generic hash table with chaining — each bucket is a `LinkedList` of `KeyValuePair`s; takes a caller-supplied hash function and transform |
| `MultiValueHashTable` | Built on top of `HashTable`, mapping one key to a list of values — used to index characters by planet and by characteristic |

Each structure ships with its own dedicated test program (`LinkedListTests`, `KeyValuePairTests`, `HashTableTests`) so it can be validated in isolation from the application.

## The application

JerryBoree is a day-care for characters. It loads its world from a configuration file and then supports:

- Admitting and releasing characters
- Indexing characters by planet and by physical characteristic through the multi-value hash table
- Range queries and similarity search over characteristics
- Full formatted reports of the current state

## Design notes

- **Polymorphism through function pointers** — the containers know nothing about the types they hold, which is what makes the same hash table usable for characters, planets and characteristics alike.
- **Ownership is explicit** — every structure owns and frees exactly what it allocated, verified against the reference output.
- **Layered on itself** — `MultiValueHashTable` is built from `HashTable`, which is built from `LinkedList` and `KeyValuePair`.

## Build and run

```bash
make                    # builds JerryBoree and the three test binaries
./JerryBoree <hash_table_size> <configuration_file.txt>
```

Regression check against the reference output:

```bash
bash run_with_bsh.sh
diff my_output.txt inputAndOutputToCompare.txt
```

`ReadMe.txt` contains the original Hebrew submission notes.
