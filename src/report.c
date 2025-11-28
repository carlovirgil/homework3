#include "scheduler.h"

void generate_report(const char *filename, process_t *processes, int n, metrics_t *m, const char *algo_name) {
    FILE *f = fopen(filename, "w");
    if (!f) return;

    fprintf(f, "# Scheduler Report: %s\n\n", algo_name);
    fprintf(f, "## Process Details\n");
    fprintf(f, "| PID | Arrival | Burst | Priority | Start | Finish | TAT | WT | RT |\n");
    fprintf(f, "|-----|---------|-------|----------|-------|--------|-----|----|----|\n");
    
    for(int i=0; i<n; i++) {
        fprintf(f, "| %d | %d | %d | %d | %d | %d | %d | %d | %d |\n",
            processes[i].pid, processes[i].arrival_time, processes[i].burst_time,
            processes[i].priority, processes[i].start_time, processes[i].completion_time,
            processes[i].turnaround_time, processes[i].waiting_time, processes[i].response_time);
    }

    fprintf(f, "\n## Metrics\n");
    fprintf(f, "- **Avg Turnaround Time:** %.2f\n", m->avg_turnaround_time);
    fprintf(f, "- **Avg Waiting Time:** %.2f\n", m->avg_waiting_time);
    fprintf(f, "- **Avg Response Time:** %.2f\n", m->avg_response_time);
    fprintf(f, "- **CPU Utilization:** %.2f%%\n", m->cpu_utilization);
    fprintf(f, "- **Throughput:** %.4f processes/unit\n", m->throughput);
    fprintf(f, "- **Jain's Fairness:** %.4f\n", m->fairness_index);

    fclose(f);
    printf("Reporte generado en %s\n", filename);
}