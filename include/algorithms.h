#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include "scheduler.h"

void schedule_fifo(process_t *processes, int n, timeline_t *timeline);
void schedule_sjf(process_t *processes, int n, timeline_t *timeline);
void schedule_stcf(process_t *processes, int n, timeline_t *timeline);
void schedule_rr(process_t *processes, int n, int quantum, timeline_t *timeline);
void schedule_mlfq(process_t *processes, int n, mlfq_config_t *config, timeline_t *timeline);

#endif