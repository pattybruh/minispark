#include "internal.h"
#include <stdlib.h>
#include <stdio.h>

List *list_init() {
    List *list = malloc(sizeof(List));
    if(!list) {
        perror("malloc");
        exit(1);
    }
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    return list;
}

void list_add_elem(List *list, void *data) {
    ListNode *node = malloc(sizeof(ListNode));
    if(!node) {
        perror("malloc");
        exit(1);
    }
    node->next = NULL;
    node->data = data;
    ++list->size;
    if(!list->head) {
        list->head = node;
        list->tail = node;
        return;
    }
    list->tail->next = node;
    list->tail = node;
}

void list_free(List *list) {
    ListNode *curr = list->head;
    while(curr) {
        ListNode *next = curr->next;

        //TODO: free ListNode->data

        free(curr);
        curr = next;
    }
    free(list);
}

ListIt list_it_create(const List* list) {
    ListIt it;
    it.curr = list->head;
    return it;
}

void *list_it_next(ListIt *it) {
    if(!it->curr) {
        return NULL;
    }
    void *data = it->curr->data;
    it->curr = it->curr->next;
    return data;
}

Queue* queue_init() {
    Queue* q = malloc(sizeof(Queue));
    ListNode* dummy = malloc(sizeof(ListNode));
    if(!q || !dummy) {
        perror("queue malloc");
        exit(1);
    }
    dummy->next = NULL;
    dummy->data = NULL;
    q->head = dummy;
    q->tail = dummy;
    pthread_mutex_init(&q->head_lock, NULL);
    pthread_mutex_init(&q->tail_lock, NULL);
    return q;
}

void queue_push(Queue* q, Task* task) {
    ListNode* node = malloc(sizeof(ListNode));
    if(!node) {
        perror("enqueue malloc");
        exit(1);
    }
    node->next = NULL;
    node->data = (void*)task;
    pthread_mutex_lock(&q->tail_lock);
    q->tail->next = node;
    q->tail = node;
    pthread_mutex_unlock(&q->tail_lock);
}

void queue_free(Queue* q) {
    pthread_mutex_lock(&q->head_lock);
    ListNode* curr = q->head;
    // first node is dummy
    ListNode* next = curr->next;
    free(curr);
    curr = next;
    while(curr) {
        next = curr->next;
        free(curr->data);
        free(curr);
        curr = next;
    }
    pthread_mutex_unlock(&q->head_lock);
    free(q);
}
