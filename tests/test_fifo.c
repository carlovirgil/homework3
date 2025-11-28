#include <stdio.h>
#include <assert.h>
#include "../include/scheduler.h"
#include "../include/algorithms.h"

int main() {
    printf("Running FIFO Test...\n");
    
    process_t p[3];
    // Config: PID, Arrival, Burst, Priority
    p[0] = (process_t){1, 0, 10, 0, 10}; 
    p[1] = (process_t){2, 0, 5, 0, 5};
    
    timeline_t tl = {0};
    
    schedule_fifo(p, 2, &tl);
    
    // P1 llega en 0 y dura 10. Debe terminar en 10.
    assert(p[0].completion_time == 10);
    // P2 espera a P1. Inicia en 10, dura 5. Termina en 15.
    assert(p[1].completion_time == 15);
    
    printf("FIFO Test Passed!\n");
    return 0;
}