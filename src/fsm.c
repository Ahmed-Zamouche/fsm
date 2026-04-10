/**
 * @file fsm.c
 * @author Ahmed Zamouche (ahmed.zamouche@gmail.com)
 * @brief
 * @version 0.1
 * @date 2019-12-01
 *
 *  @copyright Copyright (c) 2019
 *
 * MIT License
 *
 * Copyright (c) 2019 Ahmed Zamouche
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
#include "fsm.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const fsm_pseudo_state_t FSM_INITIAL_STATE = {
    .id = -1,
    .name = "Initial",
};
const fsm_pseudo_state_t FSM_TERMINATE_STATE = {
    .id = -1,
    .name = "Terminate",
};

/**
 * @brief default final state callback function if none is registred
 *
 */
static void fsm_final_state_default_cb(void) {}

#if FSM_HAS_STDIO
void fsm_print(const fsm_t *fsm, FILE *stream) {

  fprintf(stream, "@startuml\r\n");
  fprintf(stream, "    title `%s` Finite State Machine\r\n", fsm->name);
  fprintf(stream, "    [*] -> %s\r\n", fsm->init_state->name);

  for (size_t i = 0; i < fsm->state_list->length; i++) {
    const fsm_state_t *state = &fsm->state_list->states[i];

    for (size_t j = 0; j < state->transition_count; j++) {
      const transition_t *transition = &state->transitions[j];
      const char *event_name = "any";

      if (transition->event_id != -1) {
        if ((size_t)transition->event_id < fsm->event_list->length) {
          event_name = fsm->event_list->events[transition->event_id].name;
        } else {
          event_name = "unknown";
        }
      }

      if (transition->next_state == (const fsm_state_t *)&FSM_TERMINATE_STATE) {
        fprintf(stream, "   %s --> [*]: %s", state->name, event_name);
        if (transition->guard) fprintf(stream, " [Guard]");
        if (transition->action) fprintf(stream, " /Action");
        fprintf(stream, "\r\n");
      } else if (transition->next_state) {
        fprintf(stream, "    %s --> %s : %s", state->name,
                transition->next_state->name, event_name);
        if (transition->guard) fprintf(stream, " [Guard]");
        if (transition->action) fprintf(stream, " /Action");
        fprintf(stream, "\r\n");
      }
    }
  }

  fprintf(stream, "@enduml\r\n");
}
#endif

int fsm_event_put(fsm_t *fsm, const fsm_event_t *event) {
  return queue_put(&fsm->queue, event->id) ? -1 : event->id;
}

void fsm_register_final_state_callback(fsm_t *fsm,
                                       void (*final_state_cb)(void)) {
  fsm->final_state_cb =
      final_state_cb ? final_state_cb : fsm_final_state_default_cb;
}

void fsm_mainloop(fsm_t *fsm) {

  int event_id;

  if (fsm->cur_state == (const fsm_state_t *)&FSM_INITIAL_STATE) {
    FSM_LOG("info: fsm `%s`, %s state\r\n", fsm->name,
            FSM_INITIAL_STATE.name);
    fsm->cur_state = fsm->init_state;
    if (fsm->cur_state->on_entry) {
      fsm->cur_state->on_entry();
    }
  }

  while (!queue_get(&fsm->queue, &event_id)) {

    if ((size_t)event_id >= fsm->event_list->length) {
      FSM_LOG("warning: fsm `%s`, unknown event id %d\r\n", fsm->name,
              event_id);
      continue;
    }

    const fsm_event_t *event = &fsm->event_list->events[event_id];

    FSM_LOG("info: fsm `%s`, received event `%s`\r\n", fsm->name,
            event->name);

    if (fsm->cur_state == (const fsm_state_t *)&FSM_TERMINATE_STATE) {
      return;
    }

    const fsm_state_t *nxt_state = NULL;
    void (*transition_action)(void) = NULL;

    for (size_t i = 0; i < fsm->cur_state->transition_count; i++) {
      const transition_t *transition = &fsm->cur_state->transitions[i];

      if (transition->event_id == -1 || transition->event_id == event->id) {
        if (transition->guard == NULL || transition->guard(event)) {
          nxt_state = transition->next_state;
          transition_action = transition->action;
          break;
        }
      }
    }

    if (nxt_state == NULL) {
      continue;
    }

    FSM_LOG("info: fsm `%s`, %s -[%s]-> %s\r\n", fsm->name,
            fsm->cur_state->name, event->name, nxt_state->name);

    if (fsm->cur_state->on_exit) {
      fsm->cur_state->on_exit();
    }

    if (transition_action) {
      transition_action();
    }

    fsm->cur_state = nxt_state;

    if (fsm->cur_state == (const fsm_state_t *)&FSM_TERMINATE_STATE) {
      FSM_LOG("info: fsm `%s`, %s state\r\n", fsm->name,
              FSM_TERMINATE_STATE.name);
      fsm->final_state_cb();
      return;
    }

    if (fsm->cur_state->on_entry) {
      fsm->cur_state->on_entry();
    }
  }
}

void fsm_init(fsm_t *fsm, const char *name, const fsm_state_list_t *state_list,
              const fsm_state_t *init_state,
              const fsm_event_list_t *event_list,
              int *queue_buf, size_t queue_size) {
  
  // Validate input parameters
  if (fsm == NULL || state_list == NULL || event_list == NULL || queue_buf == NULL) {
    FSM_LOG("error: fsm_init received NULL parameter(s)\r\n");
    return;
  }
  
  if (queue_size < 2) {
    FSM_LOG("error: queue_size must be at least 2\r\n");
    return;
  }
  
  if (state_list->length == 0) {
    FSM_LOG("error: state_list must contain at least one state\r\n");
    return;
  }
  
  if (event_list->length == 0) {
    FSM_LOG("warning: event_list is empty\r\n");
  }

  fsm->name = name;

  fsm->cur_state = (const fsm_state_t *)&FSM_INITIAL_STATE;

  // Validate init_state if provided, otherwise use first state
  if (init_state != NULL) {
    // Check if init_state is in state_list
    bool found = false;
    for (size_t i = 0; i < state_list->length; i++) {
      if (&state_list->states[i] == init_state) {
        found = true;
        break;
      }
    }
    if (!found) {
      FSM_LOG("warning: init_state not found in state_list, using first state\r\n");
      fsm->init_state = &state_list->states[0];
    } else {
      fsm->init_state = init_state;
    }
  } else {
    fsm->init_state = &state_list->states[0];
  }

  fsm->state_list = state_list;

  fsm->event_list = event_list;

  fsm->final_state_cb = fsm_final_state_default_cb;

  queue_wrap(&fsm->queue, queue_buf, queue_size);
}
