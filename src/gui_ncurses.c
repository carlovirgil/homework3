#include <ncurses.h>
#include "scheduler.h"
#include <string.h>

#define MAX_PROCESSES 10

process_t processes[MAX_PROCESSES];
int num_processes = 0;
timeline_t timeline;
metrics_t metrics;
char status_msg[100] = "Ready.";

void init_colors() {
    start_color();
    init_pair(1, COLOR_WHITE, COLOR_BLUE);  // Header
    init_pair(2, COLOR_BLACK, COLOR_CYAN);  // Process Bar 1
    init_pair(3, COLOR_BLACK, COLOR_GREEN); // Process Bar 2
    init_pair(4, COLOR_BLACK, COLOR_YELLOW);// Process Bar 3
    init_pair(5, COLOR_WHITE, COLOR_RED);   // Error/Status
}

void draw_table(WINDOW *win) {
    box(win, 0, 0);
    mvwprintw(win, 1, 2, "PID  Arrival  Burst  Priority");
    mvwprintw(win, 2, 1, "--------------------------------");
    for(int i=0; i<num_processes; i++) {
        mvwprintw(win, 3+i, 2, "%-4d %-8d %-6d %-8d", 
            processes[i].pid, processes[i].arrival_time, 
            processes[i].burst_time, processes[i].priority);
    }
    wrefresh(win);
}

void draw_gantt(WINDOW *win) {
    box(win, 0, 0);
    mvwprintw(win, 0, 2, " Gantt Chart ");
    
    int x_start = 2;
    int scale = 2; // Pixeles por unidad de tiempo
    
    if (timeline.count == 0) return;

    // Dibujar barras
    for(int i=0; i<timeline.count; i++) {
        int duration = timeline.events[i].duration;
        int pid = timeline.events[i].pid;
        int color = (pid % 3) + 2; // Ciclar colores 2, 3, 4
        
        wattron(win, COLOR_PAIR(color));
        for(int k=0; k<duration * scale; k++) {
             mvwprintw(win, 2, x_start++, " ");
        }
        wattroff(win, COLOR_PAIR(color));
        
        // Etiqueta PID
        mvwprintw(win, 3, x_start - (duration*scale)/2 - 1, "P%d", pid);
        mvwprintw(win, 4, x_start - (duration*scale), "%d", timeline.events[i].time);
    }
    // Tiempo final
    int last_time = timeline.events[timeline.count-1].time + timeline.events[timeline.count-1].duration;
    mvwprintw(win, 4, x_start, "%d", last_time);
    
    wrefresh(win);
}

void draw_metrics(WINDOW *win) {
    box(win, 0, 0);
    mvwprintw(win, 0, 2, " Metrics ");
    mvwprintw(win, 2, 2, "Avg TAT: %.2f", metrics.avg_turnaround_time);
    mvwprintw(win, 3, 2, "Avg WT:  %.2f", metrics.avg_waiting_time);
    mvwprintw(win, 4, 2, "Avg RT:  %.2f", metrics.avg_response_time);
    mvwprintw(win, 5, 2, "CPU Util: %.2f%%", metrics.cpu_utilization);
    mvwprintw(win, 6, 2, "Fairness: %.4f", metrics.fairness_index);
    wrefresh(win);
}

void add_process_dialog() {
    if(num_processes >= MAX_PROCESSES) {
        strcpy(status_msg, "Error: Max processes reached.");
        return;
    }
    
    echo();
    WINDOW *dlg = newwin(10, 40, 5, 10);
    box(dlg, 0, 0);
    mvwprintw(dlg, 1, 2, "Add Process");
    
    int at, bt, pri;
    mvwprintw(dlg, 3, 2, "Arrival Time: "); wscanw(dlg, "%d", &at);
    mvwprintw(dlg, 4, 2, "Burst Time:   "); wscanw(dlg, "%d", &bt);
    mvwprintw(dlg, 5, 2, "Priority:     "); wscanw(dlg, "%d", &pri);
    
    processes[num_processes].pid = num_processes + 1;
    processes[num_processes].arrival_time = at;
    processes[num_processes].burst_time = bt;
    processes[num_processes].priority = pri;
    processes[num_processes].remaining_time = bt;
    processes[num_processes].started = false;
    
    num_processes++;
    delwin(dlg);
    noecho();
    strcpy(status_msg, "Process added.");
}

int main() {
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    init_colors();
    keypad(stdscr, TRUE);

    WINDOW *header = newwin(3, 80, 0, 0);
    WINDOW *proc_table = newwin(15, 35, 3, 0);
    WINDOW *metrics_win = newwin(15, 45, 3, 35);
    WINDOW *gantt_win = newwin(8, 80, 18, 0);
    WINDOW *footer = newwin(3, 80, 26, 0);

    wbkgd(header, COLOR_PAIR(1));
    mvwprintw(header, 1, 25, "CPU SCHEDULER SIMULATOR v1.0");
    wrefresh(header);

    int ch;
    int selected_algo = 0; // 0=FIFO, 1=SJF, 2=STCF, 3=RR, 4=MLFQ
    char *algos[] = {"FIFO", "SJF", "STCF", "Round Robin", "MLFQ"};

    while(1) {
        // Redibujar
        draw_table(proc_table);
        draw_metrics(metrics_win);
        draw_gantt(gantt_win);

        // Footer instructions
        werase(footer);
        box(footer, 0, 0);
        mvwprintw(footer, 1, 2, "[A]dd  [R]un  [1-5]Select Algo (%s)  [S]ave Report  [Q]uit  | Status: %s", algos[selected_algo], status_msg);
        wrefresh(footer);

        ch = getch();
        
        if (ch == 'q' || ch == 'Q') break;
        if (ch == 'a' || ch == 'A') add_process_dialog();
        
        if (ch >= '1' && ch <= '5') selected_algo = ch - '1';
        
        if (ch == 'r' || ch == 'R') {
            if (num_processes == 0) {
                strcpy(status_msg, "No processes to run.");
                continue;
            }
            
            reset_processes(processes, num_processes);
            timeline.count = 0;
            
            // Copia local para no destruir datos originales si se quiere correr de nuevo
            process_t p_copy[MAX_PROCESSES];
            memcpy(p_copy, processes, sizeof(process_t) * num_processes);

            if (selected_algo == 0) schedule_fifo(p_copy, num_processes, &timeline);
            else if (selected_algo == 1) schedule_sjf(p_copy, num_processes, &timeline);
            else if (selected_algo == 2) schedule_stcf(p_copy, num_processes, &timeline);
            else if (selected_algo == 3) schedule_rr(p_copy, num_processes, 3, &timeline); // Quantum 3 fijo por demo
            else if (selected_algo == 4) {
                int quants[] = {2, 4, 8};
                mlfq_config_t cfg = {3, quants, 10};
                schedule_mlfq(p_copy, num_processes, &cfg, &timeline);
            }

            int last_time = 0;
            if(timeline.count > 0) 
                last_time = timeline.events[timeline.count-1].time + timeline.events[timeline.count-1].duration;

            calculate_metrics(p_copy, num_processes, last_time, &metrics);
            
            // Actualizar datos de display con los calculados
            memcpy(processes, p_copy, sizeof(process_t) * num_processes);
            
            strcpy(status_msg, "Simulation complete.");
        }

        if (ch == 's' || ch == 'S') {
             generate_report("report.md", processes, num_processes, &metrics, algos[selected_algo]);
             strcpy(status_msg, "Report saved to report.md");
        }
    }

    endwin();
    return 0;
}