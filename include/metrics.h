#ifndef METRICS_H
#define METRICS_H

#include "scheduler.h"

typedef struct {
    double avg_turnaround_time;
    double avg_waiting_time;
    double avg_response_time;
    double cpu_utilization;
    double throughput;
    double fairness_index;
} metrics_t;

void calculate_metrics(process_t *processes, int n, int total_time, metrics_t *metrics);
void generate_report(const char *filename, process_t *processes, int n, metrics_t *m, const char *algo_name);

#endif