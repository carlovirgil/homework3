#include <stdio.h>
#include <assert.h>
#include "../include/scheduler.h"
#include "../include/algorithms.h"

int main() {
    printf("Running SJF Test...\n");
    process_t p[2];
    
    // P1 llega en 0, dura 10
    p[0] = (process_t){1, 0, 10, 0, 10}; 
    // P2 llega en 0, dura 2 (SJF debe elegir este primero aunque PID sea mayor)
    p[1] = (process_t){2, 0, 2, 0, 2};
    
    timeline_t tl = {0};
    schedule_sjf(p, 2, &tl);
    
    assert(p[1].completion_time == 2);  // P2 ejecuta primero
    assert(p[0].completion_time == 12); // P1 ejecuta despues
    
    printf("SJF Test Passed!\n");
    return 0;
}