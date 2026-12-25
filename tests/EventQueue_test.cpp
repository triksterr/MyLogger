// @file EventQueue_test.cpp
// Unit-тесты неблокирующей SPSC-очереди событий.

#include "EventQueue.h"

#include <atomic>
#include <cstdint>
#include <thread>

#include <gtest/gtest.h>

namespace mylogger
{
namespace
{
struct TestEvent
{
    std::uint32_t id = 0;
    std::uint32_t value = 0;
};

constexpr size_t kSmallCapacity = 4;
constexpr size_t kThreadCapacity = 64;
constexpr std::uint64_t kThreadEventCount = 100000;

// Новая очередь пуста, чтение возвращает false, счётчик потерь равен нулю.
TEST(EventQueueTests, Should_BeEmpty_When_Created)
{
    SpscQueue<TestEvent, kSmallCapacity> queue;
    TestEvent event;

    EXPECT_TRUE(queue.isEmpty());
    EXPECT_FALSE(queue.tryPop(event));
    EXPECT_EQ(queue.droppedCount(), 0u);
    EXPECT_EQ(queue.capacity(), kSmallCapacity);
}

// Очередь сохраняет порядок FIFO для последовательно добавленных событий.
TEST(EventQueueTests, Should_KeepFifoOrder_When_PushedAndPopped)
{
    SpscQueue<TestEvent, kSmallCapacity> queue;
    TestEvent popped;

    for (std::uint32_t i = 0; i < kSmallCapacity; ++i)
    {
        ASSERT_TRUE(queue.tryPush(TestEvent{i, i * 10}));
    }
    EXPECT_FALSE(queue.isEmpty());

    for (std::uint32_t i = 0; i < kSmallCapacity; ++i)
    {
        ASSERT_TRUE(queue.tryPop(popped));
        EXPECT_EQ(popped.id, i);
        EXPECT_EQ(popped.value, i * 10);
    }
    EXPECT_TRUE(queue.isEmpty());
    EXPECT_FALSE(queue.tryPop(popped));
}

// При переполнении новое событие отбрасывается, существующие не затираются, растёт счётчик потерь.
TEST(EventQueueTests, Should_DropNewEventAndCountLoss_When_Full)
{
    SpscQueue<TestEvent, kSmallCapacity> queue;

    for (std::uint32_t i = 0; i < kSmallCapacity; ++i)
    {
        ASSERT_TRUE(queue.tryPush(TestEvent{i, i}));
    }

    EXPECT_FALSE(queue.tryPush(TestEvent{100, 100}));
    EXPECT_FALSE(queue.tryPush(TestEvent{101, 101}));
    EXPECT_EQ(queue.droppedCount(), 2u);

    TestEvent popped;
    for (std::uint32_t i = 0; i < kSmallCapacity; ++i)
    {
        ASSERT_TRUE(queue.tryPop(popped));
        EXPECT_EQ(popped.id, i);
    }
    EXPECT_TRUE(queue.isEmpty());
}

// После извлечения события освободившееся место снова доступно для записи.
TEST(EventQueueTests, Should_AcceptNewEvent_When_SpaceFreedAfterPop)
{
    SpscQueue<TestEvent, kSmallCapacity> queue;
    TestEvent popped;

    for (std::uint32_t i = 0; i < kSmallCapacity; ++i)
    {
        ASSERT_TRUE(queue.tryPush(TestEvent{i, i}));
    }
    ASSERT_TRUE(queue.tryPop(popped));
    EXPECT_EQ(popped.id, 0u);

    EXPECT_TRUE(queue.tryPush(TestEvent{77, 77}));
    EXPECT_EQ(queue.droppedCount(), 0u);

    for (std::uint32_t expected = 1; expected < kSmallCapacity; ++expected)
    {
        ASSERT_TRUE(queue.tryPop(popped));
        EXPECT_EQ(popped.id, expected);
    }
    ASSERT_TRUE(queue.tryPop(popped));
    EXPECT_EQ(popped.id, 77u);
    EXPECT_TRUE(queue.isEmpty());
}

// Многопоточный smoke-тест: производитель и потребитель передают последовательность без потерь и дублей.
TEST(EventQueueTests, Should_PreserveOrder_When_MultiThreadedProducerConsumer)
{
    SpscQueue<std::uint64_t, kThreadCapacity> queue;
    std::atomic<bool> isOrderValid{true};

    std::thread producer([&queue, &isOrderValid]()
    {
        std::uint64_t next = 0;
        while (next < kThreadEventCount)
        {
            if (queue.isFull())
            {
                std::this_thread::yield();
                continue;
            }
            if (!queue.tryPush(next))
            {
                isOrderValid.store(false, std::memory_order_relaxed);
                break;
            }
            ++next;
        }
    });

    std::thread consumer([&queue, &isOrderValid]()
    {
        std::uint64_t expected = 0;
        while (expected < kThreadEventCount)
        {
            std::uint64_t value = 0;
            if (queue.tryPop(value))
            {
                if (value != expected)
                {
                    isOrderValid.store(false, std::memory_order_relaxed);
                }
                ++expected;
            }
            else
            {
                std::this_thread::yield();
            }
        }
    });

    producer.join();
    consumer.join();

    EXPECT_TRUE(isOrderValid.load());
    EXPECT_EQ(queue.droppedCount(), 0u);
    EXPECT_TRUE(queue.isEmpty());
}
}
}
