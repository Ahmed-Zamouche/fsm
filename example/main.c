/**
 * @file main.c
 * @author Ahmed Zamouche (ahmed.zamouche@gmail.com)
 * @brief
 * @version 0.2
 * @date 2026-04-11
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
#include "fsm_ex.h"

// To completely disable stdio, define FSM_DISABLE_STDIO before including fsm.h
// #define FSM_DISABLE_STDIO 1

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef WIN32
#include <windows.h>
#elif _POSIX_C_SOURCE >= 199309L
#include <time.h> // for nanosleep
#else
#include <unistd.h> // for usleep
#endif

static fsm_t fsm;
static int fsm_queue_buf[FSM_EVENT_QUEUE_SIZE];

void sleep_ms(int milliseconds) // cross-platform sleep function
{
#ifdef WIN32
  Sleep(milliseconds);
#elif _POSIX_C_SOURCE >= 199309L
  struct timespec ts;
  ts.tv_sec = milliseconds / 1000;
  ts.tv_nsec = (milliseconds % 1000) * 1000000;
  nanosleep(&ts, NULL);
#else
  usleep(milliseconds * 1000);
#endif
}

static void fsm_final_state_cb(void) { exit(0); }

int main(int argc, char **argv) {

  (void)argc;
  (void)argv;

  /* 
   * Example of simplified FSM initialization using the new macros:
   * 1. Use DECLARE_FSM_EVENTS and DECLARE_FSM_STATES to define enums
   * 2. Use DEFINE_EVENT to create event definitions
   * 3. Use DEFINE_STATE with TRANSITION macros to define states inline
   * 4. Initialize the FSM as usual
   */
  
  fsm_init(&fsm, (const char *)"ex", &ex_state_list, NULL, &ex_event_list,
           fsm_queue_buf, ARRAY_SIZE(fsm_queue_buf));

  fsm_register_final_state_callback(&fsm, fsm_final_state_cb);

  FILE *pFile;
  pFile = fopen("example/fsm_ex_dia.plantuml", "w");

  fsm_print(&fsm, pFile);

  srand(time(NULL));

  while (1) {

    int event_id = rand() % ex_event_list.length;

    fsm_event_put(&fsm, &ex_event_list.events[event_id]);

    fsm_mainloop(&fsm);

    sleep_ms(100);
  }
  return 0;
}
