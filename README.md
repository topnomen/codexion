*This project has been created as part of the 42 curriculum by topnomen.*

## Description

Codexion is a POSIX-threaded C simulation of coders sharing USB dongles around a circular hub. Each coder repeatedly compiles, debugs, and refactors while respecting dongle cooldowns and a burnout deadline. The program supports FIFO and earliest-deadline-first scheduling through a dedicated binary min-heap for every dongle.

## Instructions

Compile the mandatory part with:

```sh
make
```

Run the program with all eight mandatory arguments:

```sh
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug time_to_refactor number_of_compiles_required dongle_cooldown fifo|edf
```

For example:

```sh
./codexion 5 800 200 100 100 7 10 edf
```

Use `make clean` to remove object files, `make fclean` to also remove the executable, and `make re` to rebuild everything.

## Blocking cases handled

- **Deadlock prevention:** every coder acquires the lower-index dongle first. This global resource order removes circular wait, one of the Coffman conditions. A coder holding one dongle releases it if the second acquisition cannot complete.
- **Starvation prevention:** each dongle owns a binary min-heap. FIFO uses a synchronized arrival sequence; EDF uses `last_compile_start + time_to_burnout`, with the coder number as a deterministic tie-breaker.
- **Cooldown handling:** a released dongle records its next available instant. A leading waiter uses an absolute timed condition wait, so the cooldown expires even without another acquisition or release.
- **Single-coder case:** left and right refer to the same dongle, which is acquired and released exactly once per compilation.
- **Burnout detection:** a separate monitor checks synchronized compile timestamps every millisecond. It validates the deadline again while holding the stop and coder-state mutexes before reporting burnout.
- **Log serialization:** a dedicated log mutex protects complete line writes. The stop mutex prevents new state messages after termination, while permitting the burnout message itself.
- **Termination:** stop broadcasts on every condition variable, preventing blocked coders from keeping the main thread stuck in `pthread_join`.

## Thread synchronization mechanisms

Each `t_dongle` combines a `pthread_mutex_t`, a `pthread_cond_t`, and a custom heap. The mutex protects availability, cooldown, and heap operations. Condition waits release the mutex atomically; broadcasts make all waiters compare their priority with the current heap root again.

Each `t_coder` has a `pthread_mutex_t` protecting `last_compile_start` and `compile_count`. Consequently, the monitor never reads a compile timestamp while its owner modifies it. The completion path holds the stop mutex while updating the final count and checking all coders, which resolves the race between successful completion and burnout.

Two global mutexes protect the stop flag and output separately. Another global mutex increments the arrival sequence, giving FIFO requests unique ordering values. No global variables are used: all synchronization primitives belong to `t_simulation`, `t_coder`, or `t_dongle`.

For example, a waiter cannot acquire a dongle merely after receiving a signal. It must hold the dongle mutex, observe an available dongle outside cooldown, and find its own coder number at the heap root. This combination prevents races, duplicate acquisition, and unfair overtaking.

## Resources

- POSIX Threads Programming, Lawrence Livermore National Laboratory: https://hpc.llnl.gov/documentation/tutorials/posix-threads-programming
- `pthread_mutex_lock`, `pthread_cond_wait`, and `pthread_cond_timedwait` manual pages.
- *The Little Book of Semaphores*, Allen B. Downey, for concurrency and synchronization patterns.
- The Codexion subject, version 1.5, for simulation rules and output requirements.

AI assistance was used to generate an initial implementation structure, identify synchronization edge cases, and prepare compilation and runtime checks. The scheduling, cleanup, and monitor logic must be reviewed and explained by the project author during evaluation.
