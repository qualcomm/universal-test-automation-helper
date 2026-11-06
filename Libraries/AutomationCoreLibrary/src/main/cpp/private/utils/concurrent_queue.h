/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#pragma once

#include <mutex>
#include <optional>
#include <queue>

namespace qualcomm::automation_core_library
{

    /**
     * Simple thread-safe fifo queue.
     * It ensures any access to the internal implementation locks the mutex.
     */
    template <typename T>
    class ConcurrentQueue
    {
    public:
        /**
         * Push a copy of the element at the end of the queue.
         * @param value    Element to copy into the queue.
         */
        void Push(const T& value)
        {
            std::lock_guard<std::mutex> lock(mutex_);
            queue_.push(value);
        }

        /**
         * Push an element at the end of the queue.
         * @param value    Element to move into the queue.
         */
        void Push(T&& value)
        {
            std::lock_guard<std::mutex> lock(mutex_);
            queue_.push(std::move(value));
        }

        /**
         * Pops out the first element of the queue if any.
         * @return The first element or unset if no elements left.
         */
        std::optional<T> TryPop()
        {
            std::lock_guard<std::mutex> lock(mutex_);
            if (queue_.empty())
            {
                return std::nullopt;
            }
            std::optional<T> item = std::move(queue_.front());
            queue_.pop();
            return std::move(item);
        }

        /**
         * Checks if the queue is empty.
         * @return True if there are no elements on the queue.
         */
        bool IsEmpty() const
        {
            std::lock_guard<std::mutex> lock(mutex_);
            return queue_.empty();
        }

        /**
         * Returns the number of elements in the queue.
         * @return The number of elements in the queue.
         */
        size_t GetSize() const
        {
            std::lock_guard<std::mutex> lock(mutex_);
            return queue_.size();
        }

    private:
        std::queue<T> queue_;
        mutable std::mutex mutex_;
    };

}