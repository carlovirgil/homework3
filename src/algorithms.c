#include "scheduler.h"
#include <limits.h>

void add_timeline_event(timeline_t *tl, int time, int pid, int duration) {
    if (tl->count < 1000 && duration > 0) {
        // Si el último evento fue del mismo PID, simplemente extendemos la duración
        if (tl->count > 0 && tl->events[tl->count - 1].pid == pid && 
            (tl->events[tl->count - 1].time + tl->events[tl->count - 1].duration == time)) {
            tl->events[tl->count - 1].duration += duration;
        } else {
            tl->events[tl->count].time = time;
            tl->events[tl->count].pid = pid;
            tl->events[tl->count].duration = duration;
            tl->count++;
        }
    }
}

// Comparador para qsort (por llegada)
int compare_arrival(const void *a, const void *b) {
    process_t *p1 = (process_t *)a;
    process_t *p2 = (process_t *)b;
    if (p1->arrival_time != p2->arrival_time)
        return p1->arrival_time - p2->arrival_time;
    return p1->pid - p2->pid;
}

// 1. FIFO
void schedule_fifo(process_t *processes, int n, timeline_t *timeline) {
    qsort(processes, n, sizeof(process_t), compare_arrival);
    int current_time = 0;

    for (int i = 0; i < n; i++) {
        if (current_time < processes[i].arrival_time)
            current_time = processes[i].arrival_time;

        processes[i].start_time = current_time;
        processes[i].completion_time = current_time + processes[i].burst_time;
        
        add_timeline_event(timeline, current_time, processes[i].pid, processes[i].burst_time);
        
        current_time += processes[i].burst_time;
        processes[i].remaining_time = 0;
    }
}

// 2. SJF (Non-preemptive)
void schedule_sjf(process_t *processes, int n, timeline_t *timeline) {
    int current_time = 0;
    int completed = 0;
    bool *is_completed = calloc(n, sizeof(bool));

    while (completed < n) {
        int idx = -1;
        int min_burst = INT_MAX;

        // Buscar proceso disponible con menor burst
        for (int i = 0; i < n; i++) {
            if (processes[i].arrival_time <= current_time && !is_completed[i]) {
                if (processes[i].burst_time < min_burst) {
                    min_burst = processes[i].burst_time;
                    idx = i;
                }
            }
        }

        if (idx != -1) {
            processes[idx].start_time = current_time;
            add_timeline_event(timeline, current_time, processes[idx].pid, processes[idx].burst_time);
            current_time += processes[idx].burst_time;
            processes[idx].completion_time = current_time;
            processes[idx].remaining_time = 0;
            is_completed[idx] = true;
            completed++;
        } else {
            current_time++; // Tiempo ocioso
        }
    }
    free(is_completed);
}

// 3. STCF (Preemptive SJF)
void schedule_stcf(process_t *processes, int n, timeline_t *timeline) {
    int current_time = 0;
    int completed = 0;
    int last_pid = -1;

    while (completed < n) {
        int idx = -1;
        int min_remaining = INT_MAX;

        // Buscar proceso con menor tiempo restante
        for (int i = 0; i < n; i++) {
            if (processes[i].arrival_time <= current_time && processes[i].remaining_time > 0) {
                if (processes[i].remaining_time < min_remaining) {
                    min_remaining = processes[i].remaining_time;
                    idx = i;
                }
            }
        }

        if (idx != -1) {
            if (!processes[idx].started) {
                processes[idx].start_time = current_time;
                processes[idx].started = true;
            }
            
            add_timeline_event(timeline, current_time, processes[idx].pid, 1);
            
            processes[idx].remaining_time--;
            current_time++;

            if (processes[idx].remaining_time == 0) {
                processes[idx].completion_time = current_time;
                completed++;
            }
        } else {
            current_time++;
        }
    }
}

// 4. Round Robin
void schedule_rr(process_t *processes, int n, int quantum, timeline_t *timeline) {
    // Usamos una cola simple simulada iterando
    int current_time = 0;
    int completed = 0;
    
    // Primero ordenamos por llegada para la cola inicial
    qsort(processes, n, sizeof(process_t), compare_arrival);
    
    // Cola circular (simple implementation)
    // En una implementación real usaríamos una estructura Queue
    int *queue = malloc(sizeof(int) * n * 100); 
    int front = 0, rear = 0;
    bool *in_queue = calloc(n, sizeof(bool));
    
    // Añadir primer proceso
    // Chequeo inicial
    while (completed < n) {
        // Añadir procesos recién llegados
        for(int i=0; i<n; i++) {
            if(processes[i].arrival_time <= current_time && processes[i].remaining_time > 0 && !in_queue[i]) {
                // Verificar si ya está en cola no es trivial sin estructura de datos,
                // Simplificamos: RR Tick a Tick es más fácil
            }
        }
        break; // Pasamos a lógica Tick-a-Tick simplificada para RR
    }
    free(queue); free(in_queue);

    // REIMPLEMENTACION RR MÁS ROBUSTA PARA SIMULADOR
    current_time = 0;
    completed = 0;
    int *ready_queue = malloc(sizeof(int) * 1000);
    int q_front = 0, q_rear = 0;
    bool *is_enqueued = calloc(n, sizeof(bool));

    while(completed < n) {
        // Encolar procesos que han llegado
        for(int i=0; i<n; i++) {
            if(processes[i].arrival_time <= current_time && processes[i].remaining_time > 0 && !is_enqueued[i]) {
                ready_queue[q_rear++] = i;
                is_enqueued[i] = true;
            }
        }

        if(q_front < q_rear) {
            int idx = ready_queue[q_front++]; // Pop
            is_enqueued[idx] = false; // Permitir re-encolar después

            if(!processes[idx].started) {
                processes[idx].start_time = current_time;
                processes[idx].started = true;
            }

            int slice = (processes[idx].remaining_time < quantum) ? processes[idx].remaining_time : quantum;
            
            add_timeline_event(timeline, current_time, processes[idx].pid, slice);
            current_time += slice;
            processes[idx].remaining_time -= slice;

            // Verificar nuevas llegadas DURANTE la ejecución (para fairness estricta)
             for(int i=0; i<n; i++) {
                if(processes[i].arrival_time <= current_time && processes[i].remaining_time > 0 && !is_enqueued[i] && i != idx) {
                    ready_queue[q_rear++] = i;
                    is_enqueued[i] = true;
                }
            }

            if(processes[idx].remaining_time > 0) {
                ready_queue[q_rear++] = idx; // Push back
                is_enqueued[idx] = true;
            } else {
                processes[idx].completion_time = current_time;
                completed++;
            }
        } else {
            current_time++;
        }
    }
    free(ready_queue);
    free(is_enqueued);
}

// 5. MLFQ
void schedule_mlfq(process_t *processes, int n, mlfq_config_t *config, timeline_t *timeline) {
    int current_time = 0;
    int completed = 0;
    int time_since_boost = 0;

    // Inicializar colas
    for(int i=0; i<n; i++) {
        processes[i].current_queue = 0; // Highest priority (0)
        processes[i].time_in_queue = 0;
    }

    while(completed < n) {
        // 1. Priority Boost
        if (time_since_boost >= config->boost_interval) {
            for(int i=0; i<n; i++) {
                if(processes[i].remaining_time > 0) {
                    processes[i].current_queue = 0;
                    processes[i].time_in_queue = 0; // Reset budget en esa cola
                }
            }
            time_since_boost = 0;
        }

        // 2. Find Process to run (Highest Priority queue with ready processes)
        int idx = -1;
        int selected_q = -1;

        // Iterar colas de 0 a num_queues-1
        for(int q=0; q < config->num_queues; q++) {
            // Buscar si hay alguien en esta cola listo para ejecutar
            // (Round Robin dentro de la cola se simula tomando el primero que llega en la lista)
            // *Mejora*: Deberíamos mantener el orden de llegada a la cola, aquí simplificamos buscando por orden de lista
            for(int i=0; i<n; i++) {
                if(processes[i].arrival_time <= current_time && 
                   processes[i].remaining_time > 0 && 
                   processes[i].current_queue == q) {
                    idx = i;
                    selected_q = q;
                    break; 
                }
            }
            if(idx != -1) break;
        }

        if(idx != -1) {
            if(!processes[idx].started) {
                processes[idx].start_time = current_time;
                processes[idx].started = true;
            }

            // Ejecutar 1 tick (simplifica la lógica de MLFQ)
            add_timeline_event(timeline, current_time, processes[idx].pid, 1);
            processes[idx].remaining_time--;
            processes[idx].time_in_queue++;
            current_time++;
            time_since_boost++;

            if(processes[idx].remaining_time == 0) {
                processes[idx].completion_time = current_time;
                completed++;
            } else {
                // Check demotion
                if(processes[idx].time_in_queue >= config->quantums[selected_q]) {
                    if(processes[idx].current_queue < config->num_queues - 1) {
                        processes[idx].current_queue++;
                        processes[idx].time_in_queue = 0;
                    }
                }
            }
        } else {
            current_time++;
            time_since_boost++;
        }
    }
}

void reset_processes(process_t *processes, int n) {
    for(int i=0; i<n; i++) {
        processes[i].remaining_time = processes[i].burst_time;
        processes[i].start_time = -1;
        processes[i].completion_time = 0;
        processes[i].started = false;
        processes[i].current_queue = 0;
        processes[i].time_in_queue = 0;
    }
}