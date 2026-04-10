/**
 * @file fsm.h
 * @author Ahmed Zamouche (ahmed.zamouche@gmail.com)
 * @brief Finite State Machine engine with transition tables and event queue.
 * @version 0.1
 * @date 2019-12-01
 *
 *  @copyright Copyright (c) 2019
 */
#ifndef _FSM_H
#define _FSM_H

#ifdef __cplusplus
extern "C" {
#endif

#include "queue.h"

#include <stdbool.h>

#ifndef FSM_DISABLE_STDIO
#if defined(__unix__) || defined(__APPLE__) || defined(_WIN32)
#include <stdio.h>
#define FSM_HAS_STDIO 1
#else
#define FSM_HAS_STDIO 0
#endif
#else
#define FSM_HAS_STDIO 0
#endif

#ifndef FSM_LOG
#if FSM_HAS_STDIO
#define FSM_LOG(...) fprintf(stderr, __VA_ARGS__)
#else
#define FSM_LOG(...)
#endif
#endif

#ifndef FSM_EVENT_QUEUE_SIZE
#define FSM_EVENT_QUEUE_SIZE (8) /**< Default internal event queue size */
#endif

#ifndef ARRAY_SIZE
#define ARRAY_SIZE(array) (sizeof(array) / sizeof(array[0]))
#endif

/**
 * @brief Helper macro to define a transition in a transition table.
 * @param event The event ID that triggers this transition.
 * @param next Pointer to the target fsm_state_t.
 * @param act Function pointer for the action to perform during transition (can be NULL).
 * @param grd Function pointer for an extra guard condition (can be NULL).
 */
#define FSM_TRANSITION(event, next, act, grd) { .event_id = event, .next_state = next, .action = act, .guard = grd }

/**
 * @brief Structure representing an FSM event.
 */
typedef struct fsm_event_s {
  int id;           /**< Unique identifier for the event */
  const char *name; /**< Human-readable name of the event */
} fsm_event_t;

/**
 * @brief List of events supported by the FSM.
 */
typedef struct fsm_event_list_s {
  size_t length;             /**< Number of events in the list */
  const fsm_event_t *events; /**< Array of events */
} fsm_event_list_t;

/**
 * @brief Forward declaration of the state machine struct.
 */
typedef struct fsm_s fsm_t;

/**
 * @brief Forward declaration of the state struct.
 */
typedef struct fsm_state_s fsm_state_t;

/**
 * @brief Structure representing a state transition.
 */
typedef struct transition_s {
  int event_id;                                     /**< Trigger event id, -1 for any */
  const fsm_state_t *next_state;                    /**< Target state */
  void (*action)(void);                             /**< Action performed during the transition */
  bool (*guard)(const fsm_event_t *);               /**< Optional extra guard condition */
} transition_t;

/**
 * @brief Structure for pseudo-states (Initial, Terminate).
 */
typedef struct fsm_pseudo_state_s {
  int id;           /**< Unique ID */
  const char *name; /**< Name */
} fsm_pseudo_state_t;

/**
 * @brief Structure representing an FSM state.
 */
typedef struct fsm_state_s {
  int id;                 /**< Unique identifier for the state */
  const char *name;       /**< Human-readable name of the state */
  void (*on_entry)(void); /**< Action performed upon entry to the state */
  void (*on_exit)(void);   /**< Action performed upon exit from the state */
  size_t transition_count; /**< Number of transitions in the table */
  const transition_t *transitions; /**< Pointer to the transition table */
} fsm_state_t;

/**
 * @brief List of all states in the FSM.
 */
typedef struct fsm_state_list_s {
  size_t length;             /**< Number of states in the list */
  const fsm_state_t *states; /**< Array of states */
} fsm_state_list_t;

/**
 * @brief The Finite State Machine control structure.
 */
struct fsm_s {
  const char *name;                    /**< Name of the FSM */
  const fsm_state_t *cur_state;        /**< Current active state */
  const fsm_state_t *init_state;       /**< Initial state to start from */
  const fsm_state_list_t *state_list;  /**< List of all possible states */
  const fsm_event_list_t *event_list;  /**< List of all possible events */
  void (*final_state_cb)(void);        /**< Callback when Terminate state is reached */
  queue_t queue;                       /**< Internal event queue */
};

/**
 * @brief Pseudo-state representing the termination of the FSM.
 */
extern const fsm_pseudo_state_t FSM_TERMINATE_STATE;

/**
 * @brief Puts an event into the FSM's internal event queue.
 *
 * @param fsm Pointer to the FSM instance.
 * @param event Pointer to the event to queue.
 * @return int The event ID on success, or -1 if the queue is full.
 */
int fsm_event_put(fsm_t *fsm, const fsm_event_t *event);

#if FSM_HAS_STDIO
/**
 * @brief Prints the FSM structure in PlantUML format.
 *
 * @param fsm Pointer to the FSM instance.
 * @param stream FILE stream to print to (e.g., stdout or a file).
 */
void fsm_print(const fsm_t *fsm, FILE *stream);
#endif

/**
 * @brief Registers a callback to be called when the FSM reaches a final state.
 *
 * @param fsm Pointer to the FSM instance.
 * @param final_state_cb Function pointer to the callback.
 */
void fsm_register_final_state_callback(fsm_t *fsm,
                                       void (*final_state_cb)(void));

/**
 * @brief The main execution loop of the FSM. Processes queued events.
 *
 * @param fsm Pointer to the FSM instance.
 */
void fsm_mainloop(fsm_t *fsm);

/**
 * @brief Initializes the FSM instance.
 *
 * @param fsm Pointer to the FSM instance.
 * @param name Name of the FSM.
 * @param state_list List of all states.
 * @param init_state The starting state (if NULL, the first state in state_list is used).
 * @param event_list List of all events.
 * @param queue_buf Pointer to a buffer for the event queue.
 * @param queue_size Size of the queue buffer.
 */
void fsm_init(fsm_t *fsm, const char *name, const fsm_state_list_t *state_list,
              const fsm_state_t *init_state,
              const fsm_event_list_t *event_list,
              int *queue_buf, size_t queue_size);

#ifdef __cplusplus
}
#endif

#endif /* _FSM_H */
