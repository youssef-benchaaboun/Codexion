*This project has been created as part of the 42 curriculum by yoben-ch.*

# Codexion

## Description

Codexion is a POSIX-thread simulation in which coders share pairs of USB dongles.
Each coder alternates between compiling, debugging, and refactoring while a monitor
stops the simulation on burnout or after every coder reaches the required number
of compiles. Dongles enforce a cooldown and arbitrate waiting requests with either
FIFO or earliest-deadline-first (EDF) scheduling.

## Instructions

Build the program with:

```sh
make
```

Run it with eight mandatory arguments:

```sh
./codexion number_of_coders time_to_burnout time_to_compile \
  time_to_debug time_to_refactor number_of_compiles_required \
  dongle_cooldown fifo
```

The seven numeric values must be positive integers. The final argument must be
exactly `fifo` or `edf`. Example:

```sh
./codexion 5 800 200 100 100 3 20 edf
```

## Blocking cases handled

- Deadlock is prevented with one global dongle acquisition order. This removes
  circular wait, one of Coffman's four necessary deadlock conditions.
- Starvation is addressed by an explicit binary-heap waiting queue on every
  dongle. FIFO preserves arrival order; EDF serves the closest burnout deadline.
- Equal EDF deadlines are resolved deterministically by arrival order and coder ID.
- A released dongle remains unavailable until its cooldown timestamp is reached.
- The one-coder case takes its only dongle once and waits for the monitor instead
  of attempting to lock that dongle twice.
- A dedicated monitor checks deadlines every millisecond, and output locking keeps
  complete log lines from interleaving.

## Thread synchronization mechanisms

Every dongle owns a `pthread_mutex_t` protecting its availability, cooldown, and
priority heap. Its `pthread_cond_t` sleeps waiters without busy-waiting and wakes
them on release, queue changes, cooldown expiry, or simulation shutdown. A coder
may take a dongle only when it is available and its request is the heap root.

The simulation state mutex protects the stop flag, compile counters, and last
compile timestamps. The monitor reads those fields under the same mutex used by
coders when updating them, preventing data races. A separate print mutex serializes
all state messages. Shutdown broadcasts each dongle condition so blocked coder
threads can observe the stop flag and exit cleanly.

## Resources

- POSIX Threads Programming, LLNL tutorial
- Linux manual pages for `pthread_mutex_*`, `pthread_cond_*`, and `clock_gettime`
- *Introduction to Algorithms* (binary heaps and priority queues)
- Coffman et al., *System Deadlocks* (deadlock conditions)

AI was used to review the subject requirements, help design parser edge-case tests,
and review the custom FIFO/EDF heap and synchronization paths. The implementation
was compiled, norm-checked, and exercised with invalid-input, completion, cooldown,
single-coder, FIFO, and EDF scenarios.

## UML workflow

```mermaid
flowchart TD
    A[main: parse arguments] --> B[Initialize simulation]
    B --> C[Create one thread per coder]
    C --> D[Create monitor thread]
    D --> E{Coder finished?}
    E -- No --> F[Queue for two dongles]
    F --> G{FIFO or EDF priority}
    G --> H[Acquire dongles]
    H --> I[Compile]
    I --> J[Release dongles into cooldown]
    J --> K[Debug]
    K --> L[Refactor]
    L --> E
    D --> M{Monitor check}
    M -- Burnout --> N[Stop simulation]
    M -- All required compiles done --> N
    M -- Continue --> M
    N --> O[Wake waiting threads]
    O --> P[Join threads and destroy resources]
```

The coder loop owns the normal work path. Each dongle mutex protects its priority
queue and cooldown state, while the simulation state mutex protects burnout and
completion data. The monitor is the only component that decides when all threads
must stop.
