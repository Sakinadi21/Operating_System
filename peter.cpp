// #include <iostream>
// #include <thread>   // For std::thread
// #include <vector>
// #include <chrono>   // For simulating delays

// const int N = 2;  // Number of processes
// std::vector<bool> flag(N, false);  // Flag to indicate if process wants to enter critical section
// int turn = 0;  // Variable to control whose turn it is

// void process(int id) {
//     int other = 1 - id;  // Determine the other process
//     while (true) {
//         // Entry section: Express intent to enter critical section
//         flag[id] = true;  
//         turn = other;  // Give priority to the other process
        
//         // Busy wait until it's safe to enter critical section
//         while (flag[other] && turn == other) {
//             std::this_thread::sleep_for(std::chrono::milliseconds(10));  // Simulate waiting
//         }

//         // Critical section: Perform the critical operation
//         std::cout << "Process " << id << " is in critical section.\n";
//         std::this_thread::sleep_for(std::chrono::milliseconds(500));  // Simulate work in critical section

//         // Exit section: Leave the critical section
//         flag[id] = false;
//         std::cout << "Process " << id << " has exited the critical section.\n\n";
        
//         // Remainder section: Do non-critical work
//         std::this_thread::sleep_for(std::chrono::milliseconds(300));  // Simulate work in remainder section
//     }
// }

// int main() {
//     std::cout << "Simulating Peterson's Algorithm (2 Processes):\n\n";
    
//     // Start two threads, each representing one process
//     std::thread t1(process, 0);  // Thread representing Process P0
//     std::thread t2(process, 1);  // Thread representing Process P1

//     // Wait for both threads to finish
//     t1.join();
//     t2.join();

//     return 0;
// }
