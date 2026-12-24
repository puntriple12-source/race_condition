##LAb -Thread Creation and Race Conditions


##Overview
This lab uses POSIX threads (pthreads) in C to demonstrate race conditions. Threads in one process share the data section, so when they change shared data without synchronization, the result depends on how their execution is interleaved. No mutexes or other synchronization primitives are used, on purpose.

##Learning Objectives:
Create and join threads with pthread_create() and pthread_join().
Observe lost updates on a shared global variable.
Observe lost and overwritten entries in a shared buffer.
Explain why + and - updates on shared data are not atomic.
Compare the memory behaviour of threads and fork() processes.

##Task A : Bank Account Race Condition
![image of first few lines of code](./images/Image-1.png)

Above code contains a code snippet where the global variable `bank_balance` is defined with the amoutn **1000**. 

![image of thread_create_join](./images/Image-2.png)

In this code, main() already creates the depositor and withdrawer threads and waits for both with pthread_join(), so the expected and final bank_balance (and return 0), while optionally splitting the pthread_create() checks so a failed second thread still joins the first.

![image of itteration](./images/Image-3.png)

It runs a thread loop that adds `10` to the shared `bank_balance` `ITERATIONS` times without any lock, which triggers a race condition when paired with `withdrawer()`.

![image of itteration without lock](./images/Image-4.png)

It runs a thread loop that subtracts `10` from the shared `bank_balance` `ITERATIONS` times without a lock, which triggers a race condition when paired with `depositor()`.

![image of thread creatiuon join output](./images/Image%20-5.png)


It creates the `depositor` and `withdrawer` threads (exiting on failure), waits for both to finish with `pthread_join()`, and prints the expected (`1000`) versus actual final `bank_balance` before returning `0`.

##compile, run and output 


![image of compile,run and output](./images/Image-6.png)



##Task B : Shared log buffer corruption
