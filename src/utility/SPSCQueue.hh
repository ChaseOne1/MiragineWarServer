#pragma once
#include <atomic>

namespace utility {
template <typename T, std::size_t Capacity>
class SPSCQueue
{
private:
    static constexpr std::size_t msc_size = Capacity;
    static_assert((msc_size & (msc_size - 1)) == 0, "Capacity must be power of two");

    std::array<T, msc_size> m_buffer; // ring buffer
    // not index, but n % size == index
    std::atomic_size_t m_buffer_head = 0u;
    std::atomic_size_t m_buffer_tail = 0u;

public:
    bool Enqueue(const T& item)
    {
        if (m_buffer_head.load(std::memory_order_relaxed) - m_buffer_tail.load(std::memory_order_acquire)
            >= msc_size)
            return false;

        m_buffer[m_buffer_head.load(std::memory_order_relaxed) % msc_size] = item;
        m_buffer_head.fetch_add(1, std::memory_order_release);

        return true;
    }

    bool Dequeue(T& item)
    {
        if (m_buffer_head.load(std::memory_order_acquire) == m_buffer_tail.load(std::memory_order_relaxed))
            return false;

        item = m_buffer[m_buffer_tail.load(std::memory_order_relaxed) % msc_size];
        m_buffer_tail.fetch_add(1, std::memory_order_release);

        return true;
    }

    // we dont know which thread will call them, so the acquire order is specificed
    bool Empty() const noexcept
    {
        return m_buffer_head.load(std::memory_order_acquire) == m_buffer_tail.load(std::memory_order_acquire);
    }

    bool Full() const noexcept
    {
        return m_buffer_head.load(std::memory_order_acquire) - m_buffer_tail.load(std::memory_order_acquire)
            >= msc_size;
    }

    std::size_t Size() const noexcept
    {
        return m_buffer_head.load(std::memory_order_acquire) - m_buffer_tail.load(std::memory_order_acquire);
    }
};
}
