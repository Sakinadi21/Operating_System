#include <stdio.h>
#include <stdbool.h>

// ============================================================================
// CONFIGURATION
// ============================================================================

#define MAX_PHILOSOPHERS 10
#define CYCLES_PER_PHILOSOPHER 3

// ============================================================================
// PHILOSOPHER STATES
// ============================================================================

typedef enum {
    THINKING,
    HUNGRY,
    EATING
} State;

// ============================================================================
// GLOBAL STATE
// ============================================================================

typedef struct {
    State state;
    int meals_eaten;
    int left_fork;
    int right_fork;
} Philosopher;

Philosopher philosophers[MAX_PHILOSOPHERS];
bool forks[MAX_PHILOSOPHERS];
int num_philosophers;

// ============================================================================
// UTILITY FUNCTIONS
// ============================================================================

void delay(int milliseconds) {
    long iterations = 50000L * milliseconds;
    for (long i = 0; i < iterations; i++);
}

const char* state_to_string(State s) {
    switch(s) {
        case THINKING: return "THINKING";
        case HUNGRY:   return "HUNGRY";
        case EATING:   return "EATING";
        default:       return "UNKNOWN";
    }
}

void print_separator() {
    printf("----------------------------------------\n");
}

void print_philosopher_status(int id) {
    printf("  Philosopher %d | %-8s | Meals: %d\n", 
           id + 1, 
           state_to_string(philosophers[id].state),
           philosophers[id].meals_eaten);
}

void print_all_status() {
    printf("\n");
    print_separator();
    printf("  CURRENT STATE OF ALL PHILOSOPHERS\n");
    print_separator();
    for (int i = 0; i < num_philosophers; i++) {
        print_philosopher_status(i);
    }
    print_separator();
    printf("\n");
}

// ============================================================================
// FORK MANAGEMENT
// ============================================================================

bool can_pick_forks(int id) {
    int left = philosophers[id].left_fork;
    int right = philosophers[id].right_fork;
    return !forks[left] && !forks[right];
}

void pick_forks(int id) {
    int left = philosophers[id].left_fork;
    int right = philosophers[id].right_fork;
    forks[left] = true;
    forks[right] = true;
    printf("  → Philosopher %d picked up forks %d and %d\n", 
           id + 1, left + 1, right + 1);
}

void put_down_forks(int id) {
    int left = philosophers[id].left_fork;
    int right = philosophers[id].right_fork;
    forks[left] = false;
    forks[right] = false;
    printf("  → Philosopher %d put down forks %d and %d\n", 
           id + 1, left + 1, right + 1);
}

// ============================================================================
// PHILOSOPHER BEHAVIOR
// ============================================================================

void think(int id) {
    philosophers[id].state = THINKING;
    printf("\n🤔 Philosopher %d is thinking...\n", id + 1);
    delay(500);
}

void get_hungry(int id) {
    philosophers[id].state = HUNGRY;
    printf("\n🍴 Philosopher %d is hungry!\n", id + 1);
    delay(200);
}

void eat(int id) {
    philosophers[id].state = EATING;
    philosophers[id].meals_eaten++;
    printf("\n🍝 Philosopher %d is eating (Meal #%d)\n", 
           id + 1, philosophers[id].meals_eaten);
    delay(1000);
    printf("  ✓ Philosopher %d finished eating\n", id + 1);
}

bool philosopher_cycle(int id) {
    if (philosophers[id].meals_eaten >= CYCLES_PER_PHILOSOPHER) {
        return false;
    }

    think(id);
    get_hungry(id);

    if (can_pick_forks(id)) {
        pick_forks(id);
        eat(id);
        put_down_forks(id);
    } else {
        printf("  ⏳ Philosopher %d is waiting for forks...\n", id + 1);
        delay(300);
    }

    return true;
}

// ============================================================================
// INITIALIZATION
// ============================================================================

void initialize(int n) {
    num_philosophers = n;
    
    for (int i = 0; i < n; i++) {
        philosophers[i].state = THINKING;
        philosophers[i].meals_eaten = 0;
        philosophers[i].left_fork = i;
        philosophers[i].right_fork = (i + 1) % n;
        forks[i] = false;
    }
}

// ============================================================================
// SIMULATION
// ============================================================================

void run_simulation() {
    printf("\n");
    printf("╔════════════════════════════════════════╗\n");
    printf("║   DINING PHILOSOPHERS SIMULATION      ║\n");
    printf("╚════════════════════════════════════════╝\n");
    printf("\n  Number of Philosophers: %d\n", num_philosophers);
    printf("  Meals per Philosopher: %d\n", CYCLES_PER_PHILOSOPHER);
    print_separator();

    bool active = true;
    int round = 0;

    while (active) {
        active = false;
        round++;
        
        printf("\n\n═══ ROUND %d ═══\n", round);
        
        for (int i = 0; i < num_philosophers; i++) {
            if (philosopher_cycle(i)) {
                active = true;
            }
        }
        
        print_all_status();
        delay(500);
    }

    printf("\n");
    printf("╔════════════════════════════════════════╗\n");
    printf("║   SIMULATION COMPLETE!                 ║\n");
    printf("╚════════════════════════════════════════╝\n");
    printf("\nAll philosophers have finished eating.\n\n");
}

// ============================================================================
// MAIN
// ============================================================================

int main() {
    int n;
    
    printf("\n╔════════════════════════════════════════╗\n");
    printf("║   THE DINING PHILOSOPHERS PROBLEM     ║\n");
    printf("╚════════════════════════════════════════╝\n\n");
    
    printf("Enter number of philosophers (1-%d): ", MAX_PHILOSOPHERS);
    scanf("%d", &n);
    
    if (n < 1 || n > MAX_PHILOSOPHERS) {
        printf("\n❌ Error: Please enter a number between 1 and %d\n\n", 
               MAX_PHILOSOPHERS);
        return 1;
    }
    
    initialize(n);
    run_simulation();
    
    return 0;
}