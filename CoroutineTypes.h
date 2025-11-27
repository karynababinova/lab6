#pragma once
#include <coroutine>

struct Coroutine {
    struct promise_type {
        Coroutine get_return_object() {
            return Coroutine{
                std::coroutine_handle<promise_type>::from_promise(*this)
            };
        }

        std::suspend_always initial_suspend() noexcept { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }

        void return_void() {}
        void unhandled_exception() {
            std::terminate();
        }
    };

    std::coroutine_handle<promise_type> handle;

    explicit Coroutine(std::coroutine_handle<promise_type> h)
        : handle(h) {
    }

    Coroutine(const Coroutine&) = delete;
    Coroutine& operator=(const Coroutine&) = delete;

    Coroutine(Coroutine&& other) noexcept
        : handle(other.handle) {
        other.handle = nullptr;
    }

    Coroutine& operator=(Coroutine&& other) noexcept {
        if (this != &other) {
            if (handle) handle.destroy();
            handle = other.handle;
            other.handle = nullptr;
        }
        return *this;
    }

    ~Coroutine() {
        if (handle) {
            handle.destroy();
        }
    }

    bool resume() {
        if (!handle || handle.done())
            return false;
        handle.resume();
        return !handle.done();
    }

    bool done() const {
        return !handle || handle.done();
    }
};
