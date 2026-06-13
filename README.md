# Assignment: LRU Cache System Design

## Overview
This document outlines the design and implementation of a Least Recently Used (LRU) Cache. 

**Note on Problem 2 (Event Scheduler):** I have opted not to complete the Event Scheduler problem. I do not know much about the specific algorithmic requirements for that problem, and rather than submitting a subpar answer, I decided to focus entirely on the LRU Cache. Building this cache in pure C allows me to demonstrate a strong grasp of pointer manipulation, memory layouts, and low-level system design—which is where my engineering focus truly lies.

---

## What is an LRU Cache?
A cache stores data so that future requests for that data can be served faster. Because a cache operates in fast memory (like RAM), it has a strictly limited capacity. 

The **Least Recently Used (LRU)** policy dictates how the system behaves when it runs out of space:
1. **Fast Access:** Retrieving a value `get(key)` or adding a value `put(key, value)` must happen in constant time, `O(1)`.
2. **Usage Tracking:** Every time an item is accessed or added, it is marked as the "most recently used" item.
3. **Eviction:** When the cache hits its maximum capacity, the system must identify and delete the "least recently used" item (the oldest accessed data) to make room for the new entry, also in `O(1)` time.

---

## Initial Architecture Thoughts: The `arr[10][struct dll]` Approach

My first thought for achieving `O(1)` performance was to build a custom hash table from scratch using an array and doubly linked lists. 

**The Concept:**
* I would use an array of 10 buckets: `Node* arr[10]`.
* A hashing function `key % 10` would determine which bucket a key belongs to.
* To handle collisions (when two keys hash to the same bucket), each bucket would act as the head of a **Doubly Linked List (DLL)**. 

**The Flaw:**
While this approach successfully creates a hash table with separate chaining—guaranteeing `O(1)` lookup times within the buckets—it fails the LRU eviction requirement. 

If the cache reaches capacity, the system needs to find the absolute oldest node to evict. Because the nodes are isolated inside 10 separate, independent linked lists, there is no global chronology. The program would have to scan the tails of all 10 buckets and compare timestamps to figure out which one is the oldest. That requires an `O(N)` scan, destroying the `O(1)` constraint.

---

## The Final Solution: Dual-Pointer Structs

To maintain `O(1)` performance for both lookups and evictions, the nodes must exist in **two data structures simultaneously**. 

I redesigned the `Node` struct to hold two distinct sets of pointers:

```c
struct Node {
    int key;
    int value;
    
    // Pointers for the global LRU Doubly Linked List
    struct Node* lru_prev;
    struct Node* lru_next;
    
    // Pointer for the Hash Table collision chain
    struct Node* hash_next; 
};
# Assignment: LRU Cache System Design

## Overview
This document outlines the design and implementation of a Least Recently Used (LRU) Cache. 

**Note on Problem 2 (Event Scheduler):** I have opted not to complete the Event Scheduler problem. I do not know much about the specific algorithmic requirements for that problem, and rather than submitting a subpar answer, I decided to focus entirely on the LRU Cache. Building this cache in pure C allows me to demonstrate a strong grasp of pointer manipulation, memory layouts, and low-level system design—which is where my engineering focus truly lies.

---

## What is an LRU Cache?
A cache stores data so that future requests for that data can be served faster. Because a cache operates in fast memory (like RAM), it has a strictly limited capacity. 

The **Least Recently Used (LRU)** policy dictates how the system behaves when it runs out of space:
1. **Fast Access:** Retrieving a value `get(key)` or adding a value `put(key, value)` must happen in constant time, `O(1)`.
2. **Usage Tracking:** Every time an item is accessed or added, it is marked as the "most recently used" item.
3. **Eviction:** When the cache hits its maximum capacity, the system must identify and delete the "least recently used" item (the oldest accessed data) to make room for the new entry, also in `O(1)` time.

---

## Initial Architecture Thoughts: The `arr[10][struct dll]` Approach

My first thought for achieving `O(1)` performance was to build a custom hash table from scratch using an array and doubly linked lists. 

**The Concept:**
* I would use an array of 10 buckets: `Node* arr[10]`.
* A hashing function `key % 10` would determine which bucket a key belongs to.
* To handle collisions (when two keys hash to the same bucket), each bucket would act as the head of a **Doubly Linked List (DLL)**. 

**The Flaw:**
While this approach successfully creates a hash table with separate chaining—guaranteeing `O(1)` lookup times within the buckets—it fails the LRU eviction requirement. 

If the cache reaches capacity, the system needs to find the absolute oldest node to evict. Because the nodes are isolated inside 10 separate, independent linked lists, there is no global chronology. The program would have to scan the tails of all 10 buckets and compare timestamps to figure out which one is the oldest. That requires an `O(N)` scan, destroying the `O(1)` constraint.

---

## The Final Solution: Dual-Pointer Structs

To maintain `O(1)` performance for both lookups and evictions, the nodes must exist in **two data structures simultaneously**. 

I redesigned the `Node` struct to hold two distinct sets of pointers:

```c
struct Node {
    int key;
    int value;
    
    // Pointers for the global LRU Doubly Linked List
    struct Node* lru_prev;
    struct Node* lru_next;
    
    // Pointer for the Hash Table collision chain
    struct Node* hash_next; 
};
# Assignment: LRU Cache System Design

## Overview
This document outlines the design and implementation of a Least Recently Used (LRU) Cache. 

**Note on Problem 2 (Event Scheduler):** I have opted not to complete the Event Scheduler problem. I do not know much about the specific algorithmic requirements for that problem, and rather than submitting a subpar answer, I decided to focus entirely on the LRU Cache. Building this cache in pure C allows me to demonstrate a strong grasp of pointer manipulation, memory layouts, and low-level system design—which is where my engineering focus truly lies.

---

## What is an LRU Cache?
A cache stores data so that future requests for that data can be served faster. Because a cache operates in fast memory (like RAM), it has a strictly limited capacity. 

The **Least Recently Used (LRU)** policy dictates how the system behaves when it runs out of space:
1. **Fast Access:** Retrieving a value `get(key)` or adding a value `put(key, value)` must happen in constant time, `O(1)`.
2. **Usage Tracking:** Every time an item is accessed or added, it is marked as the "most recently used" item.
3. **Eviction:** When the cache hits its maximum capacity, the system must identify and delete the "least recently used" item (the oldest accessed data) to make room for the new entry, also in `O(1)` time.

---

## Initial Architecture Thoughts: The `arr[10][struct dll]` Approach

My first thought for achieving `O(1)` performance was to build a custom hash table from scratch using an array and doubly linked lists. 

**The Concept:**
* I would use an array of 10 buckets: `Node* arr[10]`.
* A hashing function `key % 10` would determine which bucket a key belongs to.
* To handle collisions (when two keys hash to the same bucket), each bucket would act as the head of a **Doubly Linked List (DLL)**. 

**The Flaw:**
While this approach successfully creates a hash table with separate chaining—guaranteeing `O(1)` lookup times within the buckets—it fails the LRU eviction requirement. 

If the cache reaches capacity, the system needs to find the absolute oldest node to evict. Because the nodes are isolated inside 10 separate, independent linked lists, there is no global chronology. The program would have to scan the tails of all 10 buckets and compare timestamps to figure out which one is the oldest. That requires an `O(N)` scan, destroying the `O(1)` constraint.

---

## The Final Solution: Dual-Pointer Structs

To maintain `O(1)` performance for both lookups and evictions, the nodes must exist in **two data structures simultaneously**. 

I redesigned the `Node` struct to hold two distinct sets of pointers:

```c
struct Node {
    int key;
    int value;
    
    // Pointers for the global LRU Doubly Linked List
    struct Node* lru_prev;
    struct Node* lru_next;
    
    // Pointer for the Hash Table collision chain
    struct Node* hash_next; 
};

How It Works

    The Hash Table (For O(1) Lookup): We still use an array of 10 pointers (hash_table[10]). The hash_next pointer creates a singly linked list inside each bucket to resolve collisions. When get(key) is called, we hash the key, jump to the bucket, and traverse the hash_next chain to find the value instantly.

    The Global DLL (For O(1) Eviction): Independent of the hash buckets, every node is simultaneously strung together in one giant Doubly Linked List using lru_prev and lru_next.

        The lru_head points to the most recently used item.

        The lru_tail points directly to the least recently used item.

Operation Flow

    Cache Hit: When an item is accessed via the hash table, we use its lru pointers to detach it from its current place in the global list and instantly re-attach it directly behind lru_head.

    Capacity Eviction: When full, we look directly at lru_tail->lru_prev to find the exact node to evict. We remove it from the global list, calculate its hash bucket (key % 10), and remove it from its specific collision chain. Both operations happen in O(1) time without scanning.

Complexity Analysis

    Time Complexity: * get(key): O(1) average time.

        put(key, value): O(1) average time.

    Space Complexity: O(capacity). Memory is dynamically allocated strictly up to the defined limit, plus a negligible constant overhead for the bucket array and dummy nodes# Assignment: LRU Cache System Design

## Overview
This document outlines the design and implementation of a Least Recently Used (LRU) Cache. 

**Note on Problem 2 (Event Scheduler):** I have opted not to complete the Event Scheduler problem. I do not know much about the specific algorithmic requirements for that problem, and rather than submitting a subpar answer, I decided to focus entirely on the LRU Cache. Building this cache in pure C allows me to demonstrate a strong grasp of pointer manipulation, memory layouts, and low-level system design—which is where my engineering focus truly lies.

---

## What is an LRU Cache?
A cache stores data so that future requests for that data can be served faster. Because a cache operates in fast memory (like RAM), it has a strictly limited capacity. 

The **Least Recently Used (LRU)** policy dictates how the system behaves when it runs out of space:
1. **Fast Access:** Retrieving a value `get(key)` or adding a value `put(key, value)` must happen in constant time, `O(1)`.
2. **Usage Tracking:** Every time an item is accessed or added, it is marked as the "most recently used" item.
3. **Eviction:** When the cache hits its maximum capacity, the system must identify and delete the "least recently used" item (the oldest accessed data) to make room for the new entry, also in `O(1)` time.

---

## Initial Architecture Thoughts: The `arr[10][struct dll]` Approach

My first thought for achieving `O(1)` performance was to build a custom hash table from scratch using an array and doubly linked lists. 

**The Concept:**
* I would use an array of 10 buckets: `Node* arr[10]`.
* A hashing function `key % 10` would determine which bucket a key belongs to.
* To handle collisions (when two keys hash to the same bucket), each bucket would act as the head of a **Doubly Linked List (DLL)**. 

**The Flaw:**
While this approach successfully creates a hash table with separate chaining—guaranteeing `O(1)` lookup times within the buckets—it fails the LRU eviction requirement. 

If the cache reaches capacity, the system needs to find the absolute oldest node to evict. Because the nodes are isolated inside 10 separate, independent linked lists, there is no global chronology. The program would have to scan the tails of all 10 buckets and compare timestamps to figure out which one is the oldest. That requires an `O(N)` scan, destroying the `O(1)` constraint.

---

## The Final Solution: Dual-Pointer Structs

To maintain `O(1)` performance for both lookups and evictions, the nodes must exist in **two data structures simultaneously**. 

I redesigned the `Node` struct to hold two distinct sets of pointers:

```c
struct Node {
    int key;
    int value;
    
    // Pointers for the global LRU Doubly Linked List
    struct Node* lru_prev;
    struct Node* lru_next;
    
    // Pointer for the Hash Table collision chain
    struct Node* hash_next; 
};
'''

## How It Works

    The Hash Table (For O(1) Lookup): We still use an array of 10 pointers (hash_table[10]). The hash_next pointer creates a singly linked list inside each bucket to resolve collisions. When get(key) is called, we hash the key, jump to the bucket, and traverse the hash_next chain to find the value instantly.

    The Global DLL (For O(1) Eviction): Independent of the hash buckets, every node is simultaneously strung together in one giant Doubly Linked List using lru_prev and lru_next.

        The lru_head points to the most recently used item.

        The lru_tail points directly to the least recently used item.

## Operation Flow

    Cache Hit: When an item is accessed via the hash table, we use its lru pointers to detach it from its current place in the global list and instantly re-attach it directly behind lru_head.

    Capacity Eviction: When full, we look directly at lru_tail->lru_prev to find the exact node to evict. We remove it from the global list, calculate its hash bucket (key % 10), and remove it from its specific collision chain. Both operations happen in O(1) time without scanning.

## Complexity Analysis

    Time Complexity: * get(key): O(1) average time.

        put(key, value): O(1) average time.

    Space Complexity: O(capacity). Memory is dynamically allocated strictly up to the defined limit, plus a negligible constant overhead for the bucket array and dummy nodes.
How It Works

    The Hash Table (For O(1) Lookup): We still use an array of 10 pointers (hash_table[10]). The hash_next pointer creates a singly linked list inside each bucket to resolve collisions. When get(key) is called, we hash the key, jump to the bucket, and traverse the hash_next chain to find the value instantly.

    The Global DLL (For O(1) Eviction): Independent of the hash buckets, every node is simultaneously strung together in one giant Doubly Linked List using lru_prev and lru_next.

        The lru_head points to the most recently used item.

        The lru_tail points directly to the least recently used item.

## Operation Flow

    Cache Hit: When an item is accessed via the hash table, we use its lru pointers to detach it from its current place in the global list and instantly re-attach it directly behind lru_head.

    Capacity Eviction: When full, we look directly at lru_tail->lru_prev to find the exact node to evict. We remove it from the global list, calculate its hash bucket (key % 10), and remove it from its specific collision chain. Both operations happen in O(1) time without scanning.

## Complexity Analysis

    Time Complexity: * get(key): O(1) average time.

        put(key, value): O(1) average time.

    Space Complexity: O(capacity). Memory is dynamically allocated strictly up to the defined limit, plus a negligible constant overhead for the bucket array and dummy nodes.
How It Works


