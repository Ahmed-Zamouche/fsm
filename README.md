# FSM - Lightweight Finite State Machine for Embedded Systems

FSM is a lightweight, C-based Finite State Machine engine designed for embedded systems and resource-constrained environments. It features an efficient transition table architecture, a lock-free capable event queue, and supports bare-metal platforms with zero dynamic memory allocation.

## Features

- **Transition Tables**: Efficient, structured transition tables replace complex, error-prone guard functions.
- **Embedded-Ready**: 
    - Strictly static allocation (ROM-able for Flash memory).
    - Lock-free SPSC ring buffer for efficient, thread-safe event queuing.
    - Automatic POSIX environment detection (removes `stdio.h` dependency on bare metal).
- **Transition Actions**: Support for executing logic directly *during* a transition.
- **Visualization**: Built-in support to export FSM structures as PlantUML diagrams.
- **Verified**: Full unit test suite using Googletest and integrated Bazel build system.

## Quick Start

### Prerequisites

- C compiler (GCC, Clang, or C99-compliant embedded toolchains)
- Bazel (for building and testing)

### Embedded-Specific Considerations

1. **Memory Configuration**: Configure internal queue size for your RAM constraints:
   ```c
   #define FSM_EVENT_QUEUE_SIZE 8 // Adjust for your memory budget
   #include "fsm.h"
   ```

2. **Locking Implementation**: For multi-producer or multi-consumer scenarios, define your critical section macros before including `fsm.h`:
   ```c
   #define QUEUE_LOCK_HDR "my_locking.h"  // Header with queue_lock/queue_unlock macros
   #define queue_lock(q)   my_disable_interrupts()
   #define queue_unlock(q) my_enable_interrupts()
   #include "fsm.h"
   ```
   For single-producer single-consumer (SPSC) scenarios, the built-in atomic operations (when `FSM_USE_STDATOMIC=1`) provide sufficient synchronization without additional locking.

3. **Bare-Metal Logging**: FSM automatically uses `stderr` on POSIX systems. On bare metal, you can override the logging mechanism:
   ```c
   #define FSM_LOG(...) my_uart_printf(__VA_ARGS__)
   #include "fsm.h"
   ```

### Basic Usage

#### Traditional Approach
```c
#include "fsm.h"

// Define a transition action
static void my_action(void) { /* ... */ }

// Define transition tables per state
static const transition_t s0_transitions[] = {
    FSM_TRANSITION(EVENT_1, &states[STATE_1], my_action, NULL),
};

static const fsm_state_t states[] = {
    {
        .id = 0,
        .name = "State_0",
        .transition_count = ARRAY_SIZE(s0_transitions),
        .transitions = s0_transitions,
    },
};
```

#### Simplified Approach (using macros for clarity)
```c
#include "fsm_ex.h"  // Includes the simplified macros

// Declare events and states (creates enum constants)
DECLARE_FSM_EVENTS(
    EVENT_0 = 0,
    EVENT_1,
    EVENT_2
)

DECLARE_FSM_STATES(
    STATE_0 = 0,
    STATE_1,
    STATE_2
)

// Define callbacks
static void my_action(void) { /* ... */ }
static void state0_entry(void) { /* ... */ }

// Forward declare states array for self-references
static const fsm_state_t states[3]; // Use _FSM_STATE_COUNT if your compiler supports it

// Define events
static const fsm_event_t events[] = {
    { .id = EVENT_0, .name = "Event0" },
    { .id = EVENT_1, .name = "Event1" },
    { .id = EVENT_2, .name = "Event2" },
};

// Define states with inline transitions
static const fsm_state_t states[] = {
    {
        .id = STATE_0,
        .name = "State0",
        .on_entry = state0_entry,
        .on_exit = NULL,
        .transition_count = 1,
        .transitions = (const transition_t[]){
            { .event_id = EVENT_1, .next_state = &states[STATE_1], 
              .action = my_action, .guard = NULL }
        }
    },
    {
        .id = STATE_1,
        .name = "State1",
        .on_entry = NULL,
        .on_exit = NULL,
        .transition_count = 1,
        .transitions = (const transition_t[]){
            { .event_id = EVENT_2, .next_state = &states[STATE_2], 
              .action = NULL, .guard = NULL }
        }
    },
    {
        .id = STATE_2,
        .name = "State2",
        .on_entry = NULL,
        .on_exit = NULL,
        .transition_count = 1,
        .transitions = (const transition_t[]){
            { .event_id = EVENT_0, .next_state = &states[STATE_0], 
              .action = NULL, .guard = NULL }
        }
    },
};

// Create event and state lists
const fsm_event_list_t event_list = {ARRAY_SIZE(events), events};
const fsm_state_list_t state_list = {ARRAY_SIZE(states), states};
```

**Note:** The `DEFINE_EVENT`, `DEFINE_STATE`, and `TRANSITION` macros are provided for documentation purposes. Some compilers may have issues with compound literals in static initializers. In such cases, use the traditional initializer syntax as shown above.

## Configuration

The library is configured via preprocessor definitions before including `fsm.h`:

| Macro | Default | Description |
|-------|---------|-------------|
| `FSM_EVENT_QUEUE_SIZE` | `8` | Size of the internal event buffer |
| `FSM_LOG` | `fprintf(stderr,...)` | Logging macro (conditional on platform) |
| `FSM_DISABLE_STDIO` | Not defined | If defined, disables all stdio dependencies even on POSIX systems |
| `FSM_USE_STDATOMIC` | `1` | Use C11 atomic operations when available |

## Building

### Using Bazel (Recommended)

```bash
# Build the library
bazel build //src:fsm

# Run tests
bazel test //src/...

# Build and run the example
bazel run //example:example
```

## Project Structure

```
.
├── example/              # Example applications
│   ├── main.c            # Main program demonstrating features
│   └── fsm_ex.c          # Example FSM definition
├── src/                  # Core library and tests
│   ├── fsm.c             # Core FSM engine
│   ├── fsm.h             # Public API
│   ├── queue.c           # Lock-free SPSC ring buffer
│   ├── test_fsm.cpp      # Unit tests for FSM
│   └── test_queue.cpp    # Unit tests for queue
├── third-party/          # Dependencies (Googletest)
└── BUILD                 # Bazel build configuration
```

## Testing

Comprehensive unit tests are provided using Googletest:

```bash
# Run all unit tests
bazel test //src/...
```

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.
