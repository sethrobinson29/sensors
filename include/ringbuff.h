#pragma once
#include <array>
#include <mutex>
#include <optional>

template<typename T, size_t N>
class RingBuffer {
    std::array<T, N> buf_;
    size_t head_  = 0;
    size_t count_ = 0;
    mutable std::mutex mtx_;

public:
    bool push(const T& item) {
        std::lock_guard<std::mutex> lock(mtx_);
        if (count_ == N) return false;
        buf_[(head_ + count_) % N] = item;
        ++count_;
        return true;
    }

    std::optional<T> pop() {
        std::lock_guard<std::mutex> lock(mtx_);
        if (count_ == 0) return std::nullopt;
        T item = buf_[head_];
        head_ = (head_ + 1) % N;
        --count_;
        return item;
    }

    size_t size() const {
        std::lock_guard<std::mutex> lock(mtx_);
        return count_;
    }

    bool empty() const {
        std::lock_guard<std::mutex> lock(mtx_);
        return count_ == 0;
    }

    bool full() const {
        std::lock_guard<std::mutex> lock(mtx_);
        return count_ == N;
    }
};
