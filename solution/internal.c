#include "internal.h"
#include <stdlib.h>
#include <stdio.h>

void list_init(List* list) {
    // dummy node first
    ListNode* dummy = malloc(sizeof(ListNode));
    CHECK_MALL(dummy, "list_init malloc");
    dummy->next = NULL;
    list->head = dummy;
    list->tail = dummy;
    list->size = 0;
}

void list_add_elem(List *list, void *data) {
    ListNode *node = malloc(sizeof(ListNode));
    CHECK_MALL(node, "listadd malloc");
    node->next = NULL;
    node->data = data;
    ++list->size;
    list->tail->next = node;
    list->tail = node;
}

void* list_pop(List* list) {
    ListNode* popnode = list->head->next;
    void* nodedata= popnode->data;
    list->head->next = popnode->next;
    free(popnode);
    --list->size;
    return nodedata;
}

void list_free(List *list) {
    if(!list) {
        return;
    }
    ListNode *curr = list->head;
    ListNode* next = curr->next;
    // dummy node has no data
    free(curr);
    curr = next;
    while(curr) {
        next = curr->next;

        //TODO: free ListNode->data

        free(curr);
        curr = next;
    }
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
}

ListIt list_it_create(const List* list) {
    ListIt it;
    it.curr = list->head->next;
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

void queue_init(Queue* q) {
    q->list = malloc(sizeof(List));
    CHECK_MALL(q->list, "queue init malloc");
    list_init(q->list);
    pthread_mutex_init(&q->guard, NULL);
    pthread_cond_init(&q->cond, NULL);
}

void queue_push(Queue* q, Task* task) {
    pthread_mutex_lock(&q->guard);
    list_add_elem(q->list, task);
    pthread_cond_signal(&q->cond);
    pthread_mutex_unlock(&q->guard);
}

Task* queue_pop(Queue* q) {
    Task* t = NULL;
    pthread_mutex_lock(&q->guard);
    while(q->list->size == 0) {
        pthread_cond_wait(&q->cond, &q->guard);
    }
    if(q->list->size != 0) {
        t = list_pop(q->list);
    }
    pthread_mutex_unlock(&q->guard);
    return t;
}

void queue_free(Queue* q) {
    pthread_mutex_lock(&q->guard);
    list_free(q->list);
    free(q->list);
    pthread_mutex_unlock(&q->guard);
    pthread_mutex_destroy(&q->guard);
    pthread_cond_destroy(&q->cond);
}
