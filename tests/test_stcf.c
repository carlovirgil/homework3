#include <stdio.h>
#include <assert.h>
#include "../include/scheduler.h"
#include "../include/algorithms.h"

int main() {
    printf("Running STCF (Preemptive) Test...\n");
    process_t p[2];
    
    // P1 llega en 0, dura 10
    p[0] = (process_t){1, 0, 10, 0, 10, .remaining_time=10}; 
    // P2 llega en 2, dura 2 (Es más corto, debe expropiar a P1)
    p[1] = (process_t){2, 2, 2, 0, 2, .remaining_time=2};
    
    timeline_t tl = {0};
    schedule_stcf(p, 2, &tl);
    
    // P1 corre 0-2 (restan 8). Llega P2 (dura 2). P2 corre 2-4. P1 corre 4-12.
    assert(p[1].completion_time == 4);
    assert(p[0].completion_time == 12);
    
    printf("STCF Test Passed!\n");
    return 0;
}