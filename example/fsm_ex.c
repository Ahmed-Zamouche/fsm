/**
 * @file fsm_ex.c
 * @author Ahmed Zamouche (ahmed.zamouche@gmail.com)
 * @brief Example FSM implementation showcasing transition tables, actions, and guards.
 * @version 0.2
 * @date 2026-04-10
 *
 *  @copyright Copyright (c) 2026
 */
#include "fsm_ex.h"

#include <stddef.h>

typedef enum ex_fsm_event_e {
  EX_FSM_EVENT_0 = 0,
  EX_FSM_EVENT_1,
  EX_FSM_EVENT_2,
  EX_FSM_EVENT_3,

  EX_FSM_EVENT_NUM,
} ex_fsm_event_t;

typedef enum ex_fsm_state_e {
  EX_FSM_STATE_0 = 0,
  EX_FSM_STATE_1,
  EX_FSM_STATE_2,
  EX_FSM_STATE_3,

  EX_FSM_STATE_NUM,
} ex_fsm_state_t;

static const fsm_event_t ex_events[EX_FSM_EVENT_NUM];
static const fsm_state_t ex_states[EX_FSM_STATE_NUM];

/* --- Callbacks --- */

static void ex_log_entry(const char* name) { FSM_LOG("  [Entry] %s\n", name); }
static void ex_log_exit(const char* name) { FSM_LOG("  [Exit]  %s\n", name); }

static void ex_s0_on_entry(void) { ex_log_entry("State_0"); }
static void ex_s0_on_exit(void) { ex_log_exit("State_0"); }

static void ex_s1_on_entry(void) { ex_log_entry("State_1"); }
static void ex_s1_on_exit(void) { ex_log_exit("State_1"); }

static void ex_s2_on_entry(void) { ex_log_entry("State_2"); }
static void ex_s2_on_exit(void) { ex_log_exit("State_2"); }

static void ex_s3_on_entry(void) { ex_log_entry("State_3"); }
static void ex_s3_on_exit(void) { ex_log_exit("State_3"); }

/* --- Transition Action --- */
static void ex_on_transition(void) {
    FSM_LOG("  [Action] Executing logic during transition...\n");
}

/* --- Guard Condition --- */
static bool ex_guard_even_only(const fsm_event_t *event) {
    bool is_even = (event->id % 2 == 0);
    FSM_LOG("  [Guard] Checking if event %d is even: %s\n", event->id, is_even ? "Yes" : "No");
    return is_even;
}

/* --- Transition Tables --- */

static const transition_t s0_transitions[] = {
    /* Transition from S0 to S1 on EVENT_1 */
    FSM_TRANSITION(EX_FSM_EVENT_1, &ex_states[EX_FSM_STATE_1], ex_on_transition, NULL),
};

static const transition_t s1_transitions[] = {
    /* Transition from S1 to S2 only if event ID is EVEN (will fail for EVENT_1, succeed for EVENT_2) */
    FSM_TRANSITION(EX_FSM_EVENT_2, &ex_states[EX_FSM_STATE_2], ex_on_transition, ex_guard_even_only),
    FSM_TRANSITION(EX_FSM_EVENT_1, &ex_states[EX_FSM_STATE_1], NULL, NULL),
};

static const transition_t s2_transitions[] = {
    FSM_TRANSITION(EX_FSM_EVENT_3, &ex_states[EX_FSM_STATE_3], NULL, NULL),
};

static const transition_t s3_transitions[] = {
    FSM_TRANSITION(EX_FSM_EVENT_0, &ex_states[EX_FSM_STATE_0], NULL, NULL),
    FSM_TRANSITION(EX_FSM_EVENT_2, (const fsm_state_t *)&FSM_TERMINATE_STATE, NULL, NULL),
};

/* --- Event Definitions --- */

static const fsm_event_t ex_events[] = {
    {.id = EX_FSM_EVENT_0, .name = "Event_0"},
    {.id = EX_FSM_EVENT_1, .name = "Event_1"},
    {.id = EX_FSM_EVENT_2, .name = "Event_2"},
    {.id = EX_FSM_EVENT_3, .name = "Event_3"},
};

const fsm_event_list_t ex_event_list = {
    .length = ARRAY_SIZE(ex_events),
    .events = ex_events
};

/* --- State Definitions --- */

static const fsm_state_t ex_states[EX_FSM_STATE_NUM] = {
    {
        .id = EX_FSM_STATE_0,
        .name = "State_0",
        .on_entry = ex_s0_on_entry,
        .on_exit = ex_s0_on_exit,
        .transition_count = ARRAY_SIZE(s0_transitions),
        .transitions = s0_transitions,
    },
    {
        .id = EX_FSM_STATE_1,
        .name = "State_1",
        .on_entry = ex_s1_on_entry,
        .on_exit = ex_s1_on_exit,
        .transition_count = ARRAY_SIZE(s1_transitions),
        .transitions = s1_transitions,
    },
    {
        .id = EX_FSM_STATE_2,
        .name = "State_2",
        .on_entry = ex_s2_on_entry,
        .on_exit = ex_s2_on_exit,
        .transition_count = ARRAY_SIZE(s2_transitions),
        .transitions = s2_transitions,
    },
    {
        .id = EX_FSM_STATE_3,
        .name = "State_3",
        .on_entry = ex_s3_on_entry,
        .on_exit = ex_s3_on_exit,
        .transition_count = ARRAY_SIZE(s3_transitions),
        .transitions = s3_transitions,
    },
};

const fsm_state_list_t ex_state_list = {
    .length = ARRAY_SIZE(ex_states),
    .states = ex_states
};
