#ifndef __INTERNAL_H__
#define __INTERNAL_H__

#include "minispark.h"
#include <stdlib.h>
#include <stdio.h>

#define CHECK_MALL(ptr, msg) \
    do { \
        if (!(ptr)) { \
            fprintf(stderr, "MALLOC ERROR at %s:%d: ", __FILE__, __LINE__); \
            perror(msg); \
            exit(1); \
        } \
    } while (0)


/*
 * Lists are not thread safe
 * just regular singly linked list
 */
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

void list_init(List* list);
void list_add_elem(List* list, void* data);
void* list_pop(List* list);
void list_free(List* list);

ListIt list_it_create(const List* list);
void* list_it_next(ListIt* it);

typedef struct Queue {
    List* list;
    pthread_mutex_t guard;
    pthread_cond_t cond;
} Queue;

void queue_init(Queue* q);
void queue_push(Queue* q, Task* task);
void queue_free(Queue* q);

typedef struct Threadpool {
    Queue queue;
    pthread_t* workers;
    int size;
} Threadpool;
#endif