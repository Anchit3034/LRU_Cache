#include <stdio.h>
#include <stdlib.h>

#define HASH_SIZE 10

typedef struct Node {
    int key;
    int value;
    
    // Pointers for the global LRU Doubly Linked List
    struct Node* lru_prev;
    struct Node* lru_next;
    
    // Pointer for the Hash Table collision chain (Singly Linked List)
    struct Node* hash_next;
} Node;

typedef struct {
    int capacity;
    int current_size;
    
    Node* hash_table[HASH_SIZE]; // Array of pointers for the buckets
    
    // Dummy nodes to simplify LRU pointer logic
    Node* lru_head;
    Node* lru_tail;
} LRUCache;

// --- Helper Functions for LRU List (Doubly Linked) ---

static void remove_from_lru(Node* node) {
    node->lru_prev->lru_next = node->lru_next;
    node->lru_next->lru_prev = node->lru_prev;
}

static void insert_front_lru(LRUCache* cache, Node* node) {
    node->lru_next = cache->lru_head->lru_next;
    node->lru_prev = cache->lru_head;
    
    cache->lru_head->lru_next->lru_prev = node;
    cache->lru_head->lru_next = node;
}

// --- Helper Function for Hash Table (Singly Linked) ---

static void remove_from_hash(LRUCache* cache, Node* target) {
    int bucket = target->key % HASH_SIZE;
    Node* curr = cache->hash_table[bucket];
    Node* prev = NULL;
    
    while (curr != NULL) {
        if (curr == target) {
            if (prev == NULL) {
                // Target is the first node in the hash bucket
                cache->hash_table[bucket] = curr->hash_next;
            } else {
                // Target is further down the chain
                prev->hash_next = curr->hash_next;
            }
            target->hash_next = NULL;
            return;
        }
        prev = curr;
        curr = curr->hash_next;
    }
}

// --- Core API ---

LRUCache* create_cache(int capacity) {
    LRUCache* cache = (LRUCache*)malloc(sizeof(LRUCache));
    cache->capacity = capacity;
    cache->current_size = 0;
    
    for (int i = 0; i < HASH_SIZE; i++) {
        cache->hash_table[i] = NULL;
    }
    
    cache->lru_head = (Node*)malloc(sizeof(Node));
    cache->lru_tail = (Node*)malloc(sizeof(Node));
    
    cache->lru_head->key = 0; cache->lru_head->value = 0;
    cache->lru_tail->key = 0; cache->lru_tail->value = 0;
    
    cache->lru_head->lru_prev = NULL;
    cache->lru_head->lru_next = cache->lru_tail;
    cache->lru_tail->lru_prev = cache->lru_head;
    cache->lru_tail->lru_next = NULL;
    
    return cache;
}

int get(LRUCache* cache, int key) {
    int bucket = key % HASH_SIZE;
    Node* curr = cache->hash_table[bucket];
    
    // Traverse the hash collision chain
    while (curr != NULL) {
        if (curr->key == key) {
            // Cache hit: Update LRU position
            remove_from_lru(curr);
            insert_front_lru(cache, curr);
            return curr->value;
        }
        curr = curr->hash_next;
    }
    
    return -1; // Cache miss
}

void put(LRUCache* cache, int key, int value) {
    int bucket = key % HASH_SIZE;
    Node* curr = cache->hash_table[bucket];
    
    // Check if key already exists
    while (curr != NULL) {
        if (curr->key == key) {
            // Update value and move to front of LRU
            curr->value = value;
            remove_from_lru(curr);
            insert_front_lru(cache, curr);
            return;
        }
        curr = curr->hash_next;
    }
    
    // Key does not exist, we need to insert a new node.
    // First, check for capacity eviction
    if (cache->current_size == cache->capacity) {
        Node* evicted = cache->lru_tail->lru_prev;
        
        remove_from_lru(evicted);
        remove_from_hash(cache, evicted);
        
        free(evicted);
        cache->current_size--;
    }
    
    // Allocate and initialize new node
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->key = key;
    new_node->value = value;
    
    // 1. Insert into global LRU tracking (front)
    insert_front_lru(cache, new_node);
    
    // 2. Insert into Hash Table bucket (head of the singly linked list)
    new_node->hash_next = cache->hash_table[bucket];
    cache->hash_table[bucket] = new_node;
    
    cache->current_size++;
}

// Memory cleanup
void free_cache(LRUCache* cache) {
    Node* curr = cache->lru_head;
    while (curr != NULL) {
        Node* next = curr->lru_next;
        free(curr);
        curr = next;
    }
    free(cache);
}
