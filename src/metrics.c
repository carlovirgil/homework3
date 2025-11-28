#include "scheduler.h"
#include <math.h>

void calculate_metrics(process_t *processes, int n, int total_time, metrics_t *metrics) {
    double total_turnaround = 0;
    double total_waiting = 0;
    double total_response = 0;
    double total_burst = 0;
    double fairness_num = 0; // (Sum xi)^2
    double fairness_den = 0; // n * Sum (xi^2)

    for (int i = 0; i < n; i++) {
        processes[i].turnaround_time = processes[i].completion_time - processes[i].arrival_time;
        processes[i].waiting_time = processes[i].turnaround_time - processes[i].burst_time;
        processes[i].response_time = processes[i].start_time - processes[i].arrival_time;

        total_turnaround += processes[i].turnaround_time;
        total_waiting += processes[i].waiting_time;
        total_response += processes[i].response_time;
        total_burst += processes[i].burst_time;

        fairness_num += processes[i].turnaround_time;
        fairness_den += pow(processes[i].turnaround_time, 2);
    }

    metrics->avg_turnaround_time = total_turnaround / n;
    metrics->avg_waiting_time = total_waiting / n;
    metrics->avg_response_time = total_response / n;
    
    // Si el tiempo total es 0 (error), evitar división por cero
    metrics->cpu_utilization = (total_time > 0) ? (total_burst / total_time) * 100.0 : 0;
    metrics->throughput = (total_time > 0) ? (double)n / total_time : 0;
    
    metrics->fairness_index = pow(fairness_num, 2) / (n * fairness_den);
}