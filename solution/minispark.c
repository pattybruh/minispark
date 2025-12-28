#define _GNU_SOURCE
#include <sched.h>
#include "minispark.h"
#include "internal.h"
#include <stdarg.h>


Threadpool g_threadpool;

// Working with metrics...
// Recording the current time in a `struct timespec`:
//    clock_gettime(CLOCK_MONOTONIC, &metric->created);
// Getting the elapsed time in microseconds between two timespecs:
//    duration = TIME_DIFF_MICROS(metric->created, metric->scheduled);
// Use `print_formatted_metric(...)` to write a metric to the logfile.
void print_formatted_metric(TaskMetric *metric, FILE *fp) {
    fprintf(fp, "RDD %p Part %d Trans %d -- creation %10jd.%06ld, scheduled %10jd.%06ld, execution (usec) %ld\n",
            metric->rdd, metric->pnum, metric->rdd->trans,
            metric->created.tv_sec, metric->created.tv_nsec / 1000,
            metric->scheduled.tv_sec, metric->scheduled.tv_nsec / 1000,
            metric->duration);
}

int max(int a, int b) {
    return a > b ? a : b;
}

RDD *create_rdd(int numdeps, Transform t, void *fn, ...) {
    RDD *rdd = malloc(sizeof(RDD));
    if(!rdd) {
        printf("error mallocing new rdd\n");
        exit(1);
    }

    va_list args;
    va_start(args, fn);

    int maxpartitions = 0;
    for(int i = 0; i < numdeps; i++) {
        RDD *dep = va_arg(args, RDD *);
        rdd->dependencies[i] = dep;
        maxpartitions = max(maxpartitions, dep->partitions->size);
    }
    va_end(args);

    rdd->numdependencies = numdeps;
    rdd->trans = t;
    rdd->fn = fn;
    rdd->partitions = NULL;
    return rdd;
}

/* RDD constructors */
RDD *map(RDD *dep, Mapper fn) {
    return create_rdd(1, MAP, fn, dep);
}

RDD *filter(RDD *dep, Filter fn, void *ctx) {
    RDD *rdd = create_rdd(1, FILTER, fn, dep);
    rdd->ctx = ctx;
    return rdd;
}

RDD *partitionBy(RDD *dep, Partitioner fn, int numpartitions, void *ctx) {
    RDD *rdd = create_rdd(1, PARTITIONBY, fn, dep);
    //rdd->partitions = list_init(numpartitions);
    rdd->numpartitions = numpartitions;
    rdd->ctx = ctx;
    return rdd;
}

RDD *join(RDD *dep1, RDD *dep2, Joiner fn, void *ctx) {
    RDD *rdd = create_rdd(2, JOIN, fn, dep1, dep2);
    rdd->ctx = ctx;
    return rdd;
}

/* A special mapper */
void *identity(void *arg) {
    return arg;
}

/* Special RDD constructor.
 * By convention, this is how we read from input files. */
RDD *RDDFromFiles(char **filenames, int numfiles) {
    RDD *rdd = malloc(sizeof(RDD));
    CHECK_MALL(rdd, "RDDFromFiles malloc");
    rdd->numpartitions = numfiles;
    rdd->partitions = malloc(numfiles * sizeof(List));
    CHECK_MALL(rdd->partitions, "RDDFromFiles partition malloc");

    for(int i = 0; i < numfiles; i++) {
        FILE *fp = fopen(filenames[i], "r");
        if(!fp) {
            perror("fopen");
            exit(1);
        }
        list_init(&rdd->partitions[i]);
        list_add_elem(&rdd->partitions[i], fp);
    }

    rdd->numdependencies = 0;
    rdd->trans = MAP;
    rdd->fn = (void *)identity;
    return rdd;
}

// traverse backward to leaf nodes
void execute(RDD *rdd) {
    if(!rdd) return;

    if(rdd->numdependencies == 0 || rdd->trans == FILE_BACKED){
        // TODO
        // add to queue
        return;
    }
    for(int i=0; i < rdd->numdependencies; i++){
        execute(rdd->dependencies[i]);
    }
}

void* run_task(void* arg) {
    return NULL;
}

void MS_Run() {
    cpu_set_t set;
    CPU_ZERO(&set);
    if (sched_getaffinity(0, sizeof(set), &set) == -1) {
        perror("sched_getaffinity");
        exit(1);
    }

    queue_init(&g_threadpool.queue);
    g_threadpool.size = CPU_COUNT(&set);
    g_threadpool.workers = malloc(g_threadpool.size * sizeof(pthread_t));
    CHECK_MALL(g_threadpool.workers, "tp init");

    for(int i=0; i<g_threadpool.size; i++) {
        pthread_create(&g_threadpool.workers[i], NULL, run_task, NULL);
    }
}

void MS_TearDown() {
    queue_free(&g_threadpool.queue);
    for(int i=0; i<g_threadpool.size; i++) {
        // TODO
    }
    g_threadpool.size = 0;
}

int count(RDD *rdd) {
    execute(rdd);

    int count = 0;
    // count all the items in rdd
    return count;
}

void print(RDD *rdd, Printer p) {
    execute(rdd);

    // print all the items in rdd
    // aka... `p(item)` for all items in rdd
}
