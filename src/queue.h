/**
 * @file queue.h
 * @author Ahmed Zamouche (ahmed.zamouche@gmail.com)
 * @brief Simple ring buffer queue for integer values.
 * @version 0.1
 * @date 2019-12-01
 *
 *  @copyright Copyright (c) 2019
 */
#ifndef UTILS_QUEUE_QUEUE_H_
#define UTILS_QUEUE_QUEUE_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifndef FSM_USE_STDATOMIC
#define FSM_USE_STDATOMIC 1
#endif

/**
 * @brief Queue structure definition.
 * Simplified SPSC-friendly ring buffer. 
 * Note: Capacity is effectively (capacity - 1) to distinguish empty from full.
 */
typedef struct queue_s {
  int *array;      /**< Pointer to the underlying buffer */
  size_t wr_pos;   /**< Write position */
  size_t rd_pos;   /**< Read position */
  size_t capacity; /**< Total capacity of the buffer */
} queue_t;

/**
 * @brief Helper macro to define and initialize a queue.
 * @param name The name of the queue instance.
 * @param capacity The capacity of the queue.
 */
#define QUEUE_DEF(name, capacity)                                              \
  int #name##_array[capacity] = {0};                                           \
  queue_t name = {                                                             \
      .array = #name##_array,                                                  \
      .wr_pos = 0,                                                             \
      .rd_pos = 0,                                                             \
      .capacity = capacity,                                                    \
  };

/**
 * @brief Checks if the queue is empty.
 * @param queue Pointer to the queue instance.
 * @return bool True if empty, false otherwise.
 */
bool queue_is_empty(const queue_t *const queue);

/**
 * @brief Checks if the queue is full.
 * @param queue Pointer to the queue instance.
 * @return bool True if full, false otherwise.
 */
bool queue_is_full(const queue_t *const queue);

/**
 * @brief Gets the current number of elements in the queue.
 * @param queue Pointer to the queue instance.
 * @return size_t Current size.
 */
size_t queue_size(const queue_t *const queue);

/**
 * @brief Gets the total capacity of the queue.
 * @param queue Pointer to the queue instance.
 * @return size_t Capacity.
 */
size_t queue_capacity(const queue_t *const queue);

/**
 * @brief Puts a value into the queue.
 * @param queue Pointer to the queue instance.
 * @param value The integer value to put.
 * @return int 0 on success, -1 if full.
 */
int queue_put(queue_t *queue, int value);

/**
 * @brief Gets a value from the queue.
 * @param queue Pointer to the queue instance.
 * @param pValue Pointer to store the retrieved value.
 * @return int 0 on success, -1 if empty.
 */
int queue_get(queue_t *queue, int *pValue);

/**
 * @brief Peeks at the next value in the queue without removing it.
 * @param queue Pointer to the queue instance.
 * @param pValue Pointer to store the peeked value.
 * @return int 0 on success, -1 if empty.
 */
int queue_peek(queue_t *queue, int *pValue);

/**
 * @brief Wraps an existing buffer into a queue structure.
 * @param queue Pointer to the queue instance.
 * @param array Pointer to the buffer.
 * @param capacity Capacity of the buffer.
 */
void queue_wrap(queue_t *queue, int *array, size_t capacity);

#ifdef __cplusplus
}
#endif

#endif // UTILS_QUEUE_QUEUE_H_
