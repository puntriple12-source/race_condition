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
![Header Files and Shared Variable Declaration (bank_race.c)](./images/Image-01.png)

Above code contains a code snippet where the global variable `bank_balance` is defined with the amoutn **1000**. 

![ Creating and Joining the Depositor and Withdrawer Threads](./images/Image-02.png)

Inside main(), two thread handles, a and b, are declared. pthread_create() creates two threads: one runs the depositor function and the other runs the withdrawer function. If either thread cannot be created, an error message is printed and the program exits. pthread_join() then makes main() wait for both threads to finish before continuing.

![Depositor Thread Function](./images/Image-03.png)

It runs a thread loop that adds `10` to the shared `bank_balance` `ITERATIONS` times without any lock, which triggers a race condition when paired with `withdrawer()`.

![Withdrawer Thread Function](./images/Image-04.png)

It runs a thread loop that subtracts `10` from the shared `bank_balance` `ITERATIONS` times without a lock, which triggers a race condition when paired with `depositor()`.

![Creating and Joining Threads and Printing the Balance](./images/Image-05.png)

It creates the `depositor` and `withdrawer` threads (exiting on failure), waits for both to finish with `pthread_join()`, and prints the expected (`1000`) versus actual final `bank_balance` before returning `0`.

##compile, run and output 

![Compilation and Output of bank_race.c](./images/Image-06.png)

The program was compiled with the -pthread option and executed. The final balance is 1000, which matches the expected balance, so no lost updates were visible in this run. This does not mean the program is safe. Both threads update bank_balance without synchronization, so the result can differ between runs. A mutex lock can be used to prevent this.


##Task B : Shared log buffer corruption

![Declaration of Global Shared Variables (log_race.c)](./images/Image-07.png)

In this step, the required header files are included, and the number of threads (3) and writes per thread (5) are defined. A global character array log_buffer[50] and a global integer log_index = 0 are declared. Since they are global, all threads share them, which can cause a race condition when the threads access them without synchronization. log_index is declared volatile so the compiler reads it from memory when accessed, but this does not prevent the race condition.

![Declaration of Thread Handles and Thread IDs in main()](./images/Image-08.png)

Inside main(), an array t of type pthread_t is declared to hold the handles of the three threads. A character array ids stores the IDs '1', '2' and '3'. Each thread is given one of these IDs, which it writes into the shared log_buffer.

![Thread Function logger() Showing the Race Condition](./images/Image-09.png)

The logger() function is run by each of the three threads. Each thread gets its ID from the argument and loops 5 times. In each iteration, it reads log_index into a local variable idx, writes its ID into log_buffer[idx], and then sets log_index to idx + 1. The usleep(100) call adds a short delay between reading and writing, which makes the race condition much more likely. Several threads can read the same index and overwrite each other's entries, so some log entries are lost and the final log_index is usually less than the expected 15.

![main() Function for Thread Creation, Joining and Output](./images/Image-10.png)

The main() function declares three thread handles and the IDs '1', '2' and '3'. The first loop creates the three threads using pthread_create(), each running logger() with its own ID, and the program exits with an error if creation fails. The second loop uses pthread_join() to make main() wait until all threads finish. Finally, the program prints the contents of log_buffer and the final value of log_index, along with the expected value of 15.

##output

![ Compilation and Output Showing Log Buffer Corruption](./images/Image-11.png)

The program was compiled using gcc with the -pthread option and then executed. Although three threads performed 5 writes each (15 in total), the log buffer contains only 222223 and the final log_index is 6. This means 9 log entries were lost. It happened because multiple threads read the same value of log_index before it was updated, so they wrote to the same position and overwrote each other's data. In this run, no entry from Thread 1 survived. This demonstrates a race condition caused by unsynchronized access to shared variables, which can be prevented using a mutex lock.

##Observation
Question 1. The final balance changed on every run. Across five runs it ranged from -196200 to 436350, far from the expected 1000. The task sheet predicts a value close to 1000, but the error can be large when many updates are lost.

Question 2. log_index ended at 5 instead of 15 in all five runs, so 10 log entries were lost. A short usleep(100) between reading and using the index widens the race window so the problem shows up reliably.

volatile makes the compiler read and write memory each time. It does not provide atomicity or thread safety. Strictly, these data races are undefined behaviour in C, which is why this code is for demonstration only.

##Discussion Questions
1. Why would these races not occur with fork()?

fork() creates a new process with its own address space. The child gets a logical copy of the parent's data section (usually implemented with copy-on-write). When one process writes to bank_balance, log_buffer or log_index, only its own copy changes, so it cannot overwrite the other's updates.

This also means the processes would not produce a combined result. For Question 1, if one child deposits and another withdraws, the parent still prints 1000 because its copy never changed. For Question 2, the parent's buffer stays empty and its index stays 0. Sharing results would need inter-process communication such as pipes or shared memory, and explicit shared memory can have race conditions too.

2. The three CPU steps and the context switch

bank_balance++ (or bank_balance += 10) consists of:

Load the value from memory into a register.
Modify the value in the register.
Store the register back to memory.
Example of a lost update, starting at 1000:

Step 	Thread A (+10)	Thread B (-10)	 Balance in memory
1	    Loads 1000		1000
2	   (switched out)	Loads 1000	     1000
3	   Computes 990,    stores it	     990
4	   Computes 1010,   stores it		 1010

The result should be 1000 but is 1010, so B's withdrawal is lost. On a multi-core CPU this can also happen without a context switch, because both threads run at the same time.

About registers: threads do not share registers. Each thread has its own register set, program counter and stack. They share the code section, data section, heap and OS resources. On a context switch, the OS saves the outgoing thread's registers and restores them later. Thread A therefore resumes with its old value (1000) and overwrites B's newer value in shared memory. Private registers holding stale copies of shared data are what cause the error.

##Conclusion

Threads make sharing data easy, but unsynchronized access to shared data gives unpredictable and wrong results. Both programs lost updates. In real programs, the critical section (the whole read-modify-write) should be protected with a mutex, or C11 atomic operations should be used where suitable.

##Author

Triple pun magar (250652)
