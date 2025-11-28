#include <stdio.h>
#include <assert.h>
#include "../include/scheduler.h"
#include "../include/algorithms.h"

int main() {
    printf("Running RR Test...\n");
    process_t p[2];
    
    p[0] = (process_t){1, 0, 6, 0, 6, .remaining_time=6}; 
    p[1] = (process_t){2, 0, 6, 0, 6, .remaining_time=6};
    
    timeline_t tl = {0};
    // Quantum de 2
    schedule_rr(p, 2, 2, &tl);
    
    // Orden esperado (aprox): P1(2), P2(2), P1(2), P2(2), P1(2), P2(2)
    // P1 termina en 10, P2 termina en 12
    assert(p[0].completion_time == 10);
    assert(p[1].completion_time == 12);
    
    printf("RR Test Passed!\n");
    return 0;
}