# Pluto Utils
[Back to README](../README.md#documentation)

## lru_cache.hpp
A Least Recently Used, key-value based cache with a max capacity. The least recently used record is evicted on insert when the cache is full.

When a key is queried using get, or updated with insert_or_assign, that key will move to the front of the least recently used list and live for longer in the cache.

### lru_cache
Requires template arguments for the key and value. Takes a **std::size_t** for initial max capacity.

#### key_type
The type of the key.

#### value_type
The type of the value.

#### list_type
The type of the least recently used list.

#### map_type
The type of the key-value lookup.

#### size()
Returns a **std::size_t** representing the number of records in the cache.

#### capacity()
1. Returns a **std::size_t** representing the max capacity of the cache.
2. Takes a **std::size_t** and sets this to be the new max capacity of the cache. If this is less than the cache size, it will evict until they are equal. If this new max capacity is 0, then [clear()](#clear) is called instead.

#### empty()
Returns a **bool** representing whether the cache is empty.

#### contains()
Takes a key and returns a **bool** representing whether that key exists in the cache.

#### clear()
Clears the entire cache.

#### insert()
Takes a key and a value and inserts them into the cache. If the key already exists, no action is taken. Returns a **bool** representing whether the key was inserted.
- If the capacity is 0, no insert is done, but **true** is returned.

#### insert_or_assign()
Takes a key and a value and inserts them into the cache. If the key already exists, it is updated with the new value and moved to the front of the least recently used list. Returns a **bool** representing whether the key was inserted.
- If the capacity is 0, no insert is done, but **true** is returned.

#### get()
Takes a key and a modifiable reference to a value.
- If the key exists in the cache, the value is copied to the provided reference, the key is moved to the front of the least recently used list, and the function returns **true**.
- If the key doesn't exist in the cache, the function returns **false**.

#### remove()
Takes a key.
- If the key exists in the cache, the key-value pair is removed, and the function returns **true**.
- If the key doesn't exist in the cache, the function returns **false**.
