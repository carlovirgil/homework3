#include <stdio.h>
#include <assert.h>
#include "../include/scheduler.h"
#include "../include/algorithms.h"

int main() {
    printf("Running MLFQ Test...\n");
    process_t p[1];
    p[0] = (process_t){1, 0, 10, 0, 10, .remaining_time=10};
    
    timeline_t tl = {0};
    int quants[] = {2, 4, 8};
    mlfq_config_t cfg = {3, quants, 100};
    
    schedule_mlfq(p, 1, &cfg, &tl);
    
    // Solo verificar que termina
    assert(p[0].completion_time == 10);
    
    printf("MLFQ Test Passed!\n");
    return 0;
}