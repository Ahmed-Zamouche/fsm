/**
 * @file fsm_ex.h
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
#ifndef _FSM_EX_H
#define _FSM_EX_H

#ifdef __cplusplus
extern "C" {
#endif

#include "fsm.h"

extern const fsm_event_list_t ex_event_list;
extern const fsm_state_list_t ex_state_list;

/* Helper macros for simplified FSM creation */
/* First, declare the enum constants */
#define DECLARE_FSM_EVENTS(...) \
    enum { __VA_ARGS__, _FSM_EVENT_COUNT }

#define DECLARE_FSM_STATES(...) \
    enum { __VA_ARGS__, _FSM_STATE_COUNT }

/* Note: The macros below are for documentation and example purposes.
 * In practice, you may need to use traditional initializers if your compiler
 * has issues with compound literals in static initializers.
 */
#define DEFINE_EVENT(id, name) { .id = (id), .name = (name) }
#define DEFINE_STATE(id, name, entry_cb, exit_cb, ...) \
    { .id = (id), .name = (name), .on_entry = (entry_cb), .on_exit = (exit_cb), \
      .transition_count = sizeof((transition_t[]){__VA_ARGS__}) / sizeof(transition_t), \
      .transitions = (transition_t[]){__VA_ARGS__} }

#define TRANSITION(event_id, next_state, action_cb, guard_cb) \
    { .event_id = (event_id), .next_state = (next_state), \
      .action = (action_cb), .guard = (guard_cb) }

#define SIMPLE_TRANSITION(event_id, next_state) \
    TRANSITION(event_id, next_state, NULL, NULL)

#define TRANSITION_WITH_ACTION(event_id, next_state, action_cb) \
    TRANSITION(event_id, next_state, action_cb, NULL)

#define TRANSITION_WITH_GUARD(event_id, next_state, guard_cb) \
    TRANSITION(event_id, next_state, NULL, guard_cb)

#ifdef __cplusplus
}
#endif

#endif /* _FSM_EX_H */
