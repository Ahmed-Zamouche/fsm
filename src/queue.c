/**
 * @file queue.c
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
#include "queue.h"

#ifdef QUEUE_LOCK_HDR
#include QUEUE_LOCK_HDR
#endif

#ifndef queue_lock
#define queue_lock(queue)
#endif

#ifndef queue_unlock
#define queue_unlock(queue)
#endif

#if FSM_USE_STDATOMIC
#define ATOMIC_LOAD(ptr) __atomic_load_n(ptr, __ATOMIC_RELAXED)
#define ATOMIC_STORE(ptr, val) __atomic_store_n(ptr, val, __ATOMIC_RELAXED)
#define ATOMIC_LOAD_ACQ(ptr) __atomic_load_n(ptr, __ATOMIC_ACQUIRE)
#define ATOMIC_STORE_REL(ptr, val) __atomic_store_n(ptr, val, __ATOMIC_RELEASE)
#else
#define ATOMIC_LOAD(ptr) (*ptr)
#define ATOMIC_STORE(ptr, val) (*ptr = val)
#define ATOMIC_LOAD_ACQ(ptr) (*ptr)
#define ATOMIC_STORE_REL(ptr, val) (*ptr = val)
#endif

static bool _queue_is_empty(const queue_t *const queue) {
  return (ATOMIC_LOAD(&queue->wr_pos) == ATOMIC_LOAD(&queue->rd_pos));
}

bool queue_is_empty(const queue_t *const queue) {
  queue_lock(queue);
  bool is_empty = _queue_is_empty(queue);
  queue_unlock(queue);
  return is_empty;
}

static bool _queue_is_full(const queue_t *const queue) {
  size_t wr = ATOMIC_LOAD(&queue->wr_pos);
  size_t rd = ATOMIC_LOAD(&queue->rd_pos);
  return ((wr + 1) % queue->capacity == rd);
}

bool queue_is_full(const queue_t *const queue) {
  queue_lock(queue);
  bool is_full = _queue_is_full(queue);
  queue_unlock(queue);
  return is_full;
}

size_t queue_size(const queue_t *const queue) {
  size_t wr = ATOMIC_LOAD(&queue->wr_pos);
  size_t rd = ATOMIC_LOAD(&queue->rd_pos);
  if (wr >= rd) {
    return wr - rd;
  }
  return queue->capacity - (rd - wr);
}

size_t queue_capacity(const queue_t *const queue) {
  return queue->capacity > 0 ? queue->capacity - 1 : 0;
}

int queue_put(queue_t *queue, int value) {
  int res = -1;
  queue_lock(queue);

  size_t wr = ATOMIC_LOAD(&queue->wr_pos);
  size_t rd = ATOMIC_LOAD_ACQ(&queue->rd_pos); // Acquire to see up-to-date rd_pos

  if ((wr + 1) % queue->capacity != rd) {
    queue->array[wr] = value;
    ATOMIC_STORE_REL(&queue->wr_pos, (wr + 1) % queue->capacity); // Release for consumer
    res = 0;
  }

  queue_unlock(queue);
  return res;
}

int queue_get(queue_t *queue, int *pValue) {
  int res = -1;
  queue_lock(queue);

  size_t rd = ATOMIC_LOAD(&queue->rd_pos);
  size_t wr = ATOMIC_LOAD_ACQ(&queue->wr_pos); // Acquire to see up-to-date wr_pos

  if (rd != wr) {
    *pValue = queue->array[rd];
    ATOMIC_STORE_REL(&queue->rd_pos, (rd + 1) % queue->capacity); // Release for producer
    res = 0;
  }

  queue_unlock(queue);
  return res;
}

int queue_peek(queue_t *queue, int *pValue) {
  int res = -1;
  queue_lock(queue);

  size_t rd = ATOMIC_LOAD(&queue->rd_pos);
  size_t wr = ATOMIC_LOAD_ACQ(&queue->wr_pos);

  if (rd != wr) {
    *pValue = queue->array[rd];
    res = 0;
  }

  queue_unlock(queue);
  return res;
}

void queue_wrap(queue_t *queue, int *array, size_t capacity) {
  queue->array = array;
  queue->capacity = capacity;
  ATOMIC_STORE(&queue->wr_pos, 0);
  ATOMIC_STORE(&queue->rd_pos, 0);
}
