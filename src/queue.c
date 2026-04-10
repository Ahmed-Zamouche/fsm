/**
 * @file queue.c
 * @author Ahmed Zamouche (ahmed.zamouche@gmail.com)
 * @brief Simple ring buffer queue with optional thread safety.
 * 
 * @note Thread safety:
 * - By default, the queue is NOT thread-safe (queue_lock/queue_unlock are no-ops)
 * - To make it thread-safe, define QUEUE_LOCK_HDR with a header file that provides
 *   queue_lock(queue) and queue_unlock(queue) macros that implement proper locking
 * - For single-producer single-consumer (SPSC) scenarios, the atomic operations
 *   provide sufficient synchronization when FSM_USE_STDATOMIC=1
 * - For multi-producer or multi-consumer scenarios, proper locking is required
 * 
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
/**
 * @brief Default no-op lock macro
 * @note Define queue_lock and queue_unlock macros before including queue.h
 *       to implement proper locking for thread safety
 */
#define queue_lock(queue)
#endif

#ifndef queue_unlock
/**
 * @brief Default no-op unlock macro
 * @note Define queue_lock and queue_unlock macros before including queue.h
 *       to implement proper locking for thread safety
 */
#define queue_unlock(queue)
#endif

#if FSM_USE_STDATOMIC
/**
 * @brief Atomic load with relaxed ordering
 * @note These atomic operations provide memory ordering guarantees
 *       when FSM_USE_STDATOMIC=1, which is suitable for SPSC scenarios
 */
#define ATOMIC_LOAD(ptr) __atomic_load_n(ptr, __ATOMIC_RELAXED)
#define ATOMIC_STORE(ptr, val) __atomic_store_n(ptr, val, __ATOMIC_RELAXED)
/**
 * @brief Atomic load with acquire semantics (for consumer)
 */
#define ATOMIC_LOAD_ACQ(ptr) __atomic_load_n(ptr, __ATOMIC_ACQUIRE)
/**
 * @brief Atomic store with release semantics (for producer)
 */
#define ATOMIC_STORE_REL(ptr, val) __atomic_store_n(ptr, val, __ATOMIC_RELEASE)
#else
/**
 * @brief Non-atomic fallbacks (use with caution in multi-threaded environments)
 * @note Without atomics, proper external synchronization is required
 */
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
  } else {
    // Queue is full
    // Note: In multi-producer scenarios, this check-then-act race condition
    // is prevented by the queue_lock macro when proper locking is implemented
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
  } else {
    // Queue is empty
    // Note: In multi-consumer scenarios, this check-then-act race condition
    // is prevented by the queue_lock macro when proper locking is implemented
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
