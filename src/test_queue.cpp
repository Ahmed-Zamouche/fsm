#include <gtest/gtest.h>
extern "C" {
#include "queue.h"
}

TEST(QueueTest, BasicOps) {
    queue_t q;
    int buf[4];
    queue_wrap(&q, buf, 4);
    
    EXPECT_TRUE(queue_is_empty(&q));
    EXPECT_FALSE(queue_is_full(&q));
    EXPECT_EQ(queue_capacity(&q), 3); // Ring buffer capacity is cap-1
    EXPECT_EQ(queue_size(&q), 0);
    
    EXPECT_EQ(queue_put(&q, 10), 0);
    EXPECT_EQ(queue_put(&q, 20), 0);
    EXPECT_EQ(queue_size(&q), 2);
    
    int val;
    EXPECT_EQ(queue_peek(&q, &val), 0);
    EXPECT_EQ(val, 10);
    
    EXPECT_EQ(queue_get(&q, &val), 0);
    EXPECT_EQ(val, 10);
    EXPECT_EQ(queue_get(&q, &val), 0);
    EXPECT_EQ(val, 20);
    EXPECT_TRUE(queue_is_empty(&q));
}

TEST(QueueTest, Overflow) {
    queue_t q;
    int buf[3];
    queue_wrap(&q, buf, 3);
    
    EXPECT_EQ(queue_put(&q, 1), 0);
    EXPECT_EQ(queue_put(&q, 2), 0);
    EXPECT_EQ(queue_put(&q, 3), -1); // Full (cap-1 = 2)
}

TEST(QueueTest, WrapAround) {
    queue_t q;
    int buf[3];
    queue_wrap(&q, buf, 3);
    
    // Fill
    queue_put(&q, 1);
    queue_put(&q, 2);
    
    // Empty
    int val;
    queue_get(&q, &val); // rd becomes 1
    
    // Put again (wraps wr to 0)
    EXPECT_EQ(queue_put(&q, 3), 0);
    EXPECT_TRUE(queue_is_full(&q));
    
    queue_get(&q, &val); // val = 2, rd becomes 2
    queue_get(&q, &val); // val = 3, rd becomes 0
    EXPECT_TRUE(queue_is_empty(&q));
}
