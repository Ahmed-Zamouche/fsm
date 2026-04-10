/**
 * @file fsm_ex.c
 * @author Ahmed Zamouche (ahmed.zamouche@gmail.com)
 * @brief Example FSM implementation showcasing transition tables, actions, and guards.
 * @version 0.3
 * @date 2026-04-11
 *
 *  @copyright Copyright (c) 2026
 */
#include "fsm_ex.h"

#include <stddef.h>

/* --- Simplified FSM Definition --- */

/* Declare events and states using traditional enum */
enum {
    EX_FSM_EVENT_0 = 0,
    EX_FSM_EVENT_1,
    EX_FSM_EVENT_2,
    EX_FSM_EVENT_3,
    _FSM_EVENT_COUNT
};

enum {
    EX_FSM_STATE_0 = 0,
    EX_FSM_STATE_1,
    EX_FSM_STATE_2,
    EX_FSM_STATE_3,
    _FSM_STATE_COUNT
};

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

/* Forward declaration of states array */
static const fsm_state_t ex_states[_FSM_STATE_COUNT];

/* Define events */
static const fsm_event_t ex_events[] = {
    { .id = EX_FSM_EVENT_0, .name = "Event_0" },
    { .id = EX_FSM_EVENT_1, .name = "Event_1" },
    { .id = EX_FSM_EVENT_2, .name = "Event_2" },
    { .id = EX_FSM_EVENT_3, .name = "Event_3" },
};

/* Define states with inline transition tables */
static const fsm_state_t ex_states[] = {
    {
        .id = EX_FSM_STATE_0,
        .name = "State_0",
        .on_entry = ex_s0_on_entry,
        .on_exit = ex_s0_on_exit,
        .transition_count = 1,
        .transitions = (const transition_t[]){
            { .event_id = EX_FSM_EVENT_1, .next_state = &ex_states[EX_FSM_STATE_1], 
              .action = ex_on_transition, .guard = NULL }
        }
    },
    {
        .id = EX_FSM_STATE_1,
        .name = "State_1",
        .on_entry = ex_s1_on_entry,
        .on_exit = ex_s1_on_exit,
        .transition_count = 3,
        .transitions = (const transition_t[]){
            { .event_id = EX_FSM_EVENT_2, .next_state = &ex_states[EX_FSM_STATE_2], 
              .action = ex_on_transition, .guard = NULL },
            { .event_id = EX_FSM_EVENT_2, .next_state = &ex_states[EX_FSM_STATE_2], 
              .action = NULL, .guard = ex_guard_even_only },
            { .event_id = EX_FSM_EVENT_1, .next_state = &ex_states[EX_FSM_STATE_1], 
              .action = NULL, .guard = NULL }
        }
    },
    {
        .id = EX_FSM_STATE_2,
        .name = "State_2",
        .on_entry = ex_s2_on_entry,
        .on_exit = ex_s2_on_exit,
        .transition_count = 1,
        .transitions = (const transition_t[]){
            { .event_id = EX_FSM_EVENT_3, .next_state = &ex_states[EX_FSM_STATE_3], 
              .action = NULL, .guard = NULL }
        }
    },
    {
        .id = EX_FSM_STATE_3,
        .name = "State_3",
        .on_entry = ex_s3_on_entry,
        .on_exit = ex_s3_on_exit,
        .transition_count = 2,
        .transitions = (const transition_t[]){
            { .event_id = EX_FSM_EVENT_0, .next_state = &ex_states[EX_FSM_STATE_0], 
              .action = NULL, .guard = NULL },
            { .event_id = EX_FSM_EVENT_2, .next_state = (const fsm_state_t *)&FSM_TERMINATE_STATE, 
              .action = NULL, .guard = NULL }
        }
    },
};

/* --- Event and State Lists --- */

const fsm_event_list_t ex_event_list = {
    .length = ARRAY_SIZE(ex_events),
    .events = ex_events
};

const fsm_state_list_t ex_state_list = {
    .length = ARRAY_SIZE(ex_states),
    .states = ex_states
};
