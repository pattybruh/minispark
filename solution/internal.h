#ifndef __INTERNAL_H__
#define __INTERNAL_H__

#include "minispark.h"

struct ListNode {
    ListNode *next;
    void *data;
};

struct List {
    ListNode *head;
    ListNode *tail;
    int size;
};

struct ListIt {
    ListNode *curr;
};

List* list_init();
void list_add_elem(List* list, void* data);
void list_free(List* list);

ListIt list_it_create(const List* list);
void* list_it_next(ListIt* it);

typedef struct Queue {
    ListNode *head;
    ListNode *tail;
    pthread_mutex_t head_lock;
    pthread_mutex_t tail_lock;
} Queue;

Queue* queue_init();
void queue_push(Queue* q, Task* task);
void queue_free(Queue* q);

typedef struct ThreadPool {
    pthread_t* workers;
    int pool_sz;
} ThreadPool;
#endif