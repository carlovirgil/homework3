#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Part 1: Core Data Structures
typedef struct {
    int pid;
    int arrival_time;
    int burst_time;
    int priority;           // Usado en simulacion
    int remaining_time;     // Tiempo restante
    int start_time;         // Primer momento de ejecucion
    int completion_time;    // Cuando termina
    int turnaround_time;    // completion - arrival
    int waiting_time;       // turnaround - burst
    int response_time;      // start - arrival
    
    // Control interno
    int current_queue;      // Para MLFQ
    int time_in_queue;      // Para MLFQ
    bool started;           // Flag para marcar si ya inició
} process_t;

typedef struct {
    int time;               // Inicio del evento
    int pid;                // Proceso ejecutado
    int duration;           // Duración
} timeline_event_t;

// Estructura para almacenar eventos del diagrama de Gantt
typedef struct {
    timeline_event_t events[1000];
    int count;
} timeline_t;

typedef struct {
    int num_queues;
    int *quantums;
    int boost_interval;
} mlfq_config_t;

typedef struct {
    double avg_turnaround_time;
    double avg_waiting_time;
    double avg_response_time;
    double cpu_utilization;
    double throughput;
    double fairness_index;
} metrics_t;

// Prototipos de funciones
void schedule_fifo(process_t *processes, int n, timeline_t *timeline);
void schedule_sjf(process_t *processes, int n, timeline_t *timeline);
void schedule_stcf(process_t *processes, int n, timeline_t *timeline);
void schedule_rr(process_t *processes, int n, int quantum, timeline_t *timeline);
void schedule_mlfq(process_t *processes, int n, mlfq_config_t *config, timeline_t *timeline);

void calculate_metrics(process_t *processes, int n, int total_time, metrics_t *metrics);
void generate_report(const char *filename, process_t *processes, int n, metrics_t *m, const char *algo_name);

// Utilidades
void reset_processes(process_t *processes, int n);
void add_timeline_event(timeline_t *timeline, int time, int pid, int duration);

#endif