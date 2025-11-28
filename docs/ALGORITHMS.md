# Scheduling Algorithms

## 1. FIFO (First In, First Out)
- **Logic:** Sorts processes by `arrival_time`. Executes them to completion.
- **Pros:** Simple, no starvation.
- **Cons:** Convoy effect (short jobs wait for long jobs).

## 2. SJF (Shortest Job First)
- **Logic:** Non-preemptive. Among available processes, picks the one with the smallest `burst_time`.
- **Pros:** Minimizes average waiting time.
- **Cons:** Potential starvation for long jobs.

## 3. STCF (Shortest Time to Completion First)
- **Logic:** Preemptive SJF. Checks at every time step (or arrival) if a new process has a shorter remaining time than the current one.
- **Pros:** Optimal for Turnaround Time.
- **Cons:** High overhead due to frequent context switches.

## 4. Round Robin
- **Logic:** Preemptive. Each process runs for a time slice (`quantum`). If not finished, it goes to the back of the queue.
- **Pros:** Fair, good response time.
- **Cons:** Performance depends heavily on quantum size.

## 5. MLFQ (Multi-Level Feedback Queue)
- **Logic:** 1. Multiple queues with different priorities.
    2. High priority queues have short quantums (interactive).
    3. Low priority queues have long quantums (CPU bound).
    4. Processes degrade priority if they use their CPU allotment.
    5. **Priority Boost:** Periodically move all jobs to the top queue to prevent starvation.