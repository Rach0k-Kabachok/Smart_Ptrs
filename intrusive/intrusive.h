#pragma once

#include <cstddef>  // for std::nullptr_t
#include <utility>  // for std::exchange / std::swap

class SimpleCounter {
public:
    size_t IncRef() {
        return ++count_;
    }
    size_t DecRef() {
        return --count_;
    }
    size_t RefCount() const {
        return count_;
    }

private:
    size_t count_ = 0;
};

struct DefaultDelete {
    template <typename T>
    static void Destroy(T* object) {
        delete object;
    }
};

template <typename Derived, typename Counter, typename Deleter>
class RefCounted {
public:
    RefCounted() = default;
    ~RefCounted() = default;

    RefCounted(const RefCounted&) noexcept : counter_{} {
    }
    RefCounted& operator=(const RefCounted&) noexcept {
        return *this;
    }

    RefCounted(RefCounted&&) noexcept : counter_{} {
    }
    RefCounted& operator=(RefCounted&&) noexcept {
        return *this;
    }

    // Increase reference counter.
    void IncRef() {
        counter_.IncRef();
    }

    // Decrease reference counter.
    // Destroy object using Deleter when the last instance dies.
    void DecRef() {
        counter_.DecRef();
        if (counter_.RefCount() == 0) {
            Deleter::Destroy(static_cast<Derived*>(this));
        }
    }

    // Get current counter value (the number of strong references).
    size_t RefCount() const {
        return counter_.RefCount();
    }

private:
    Counter counter_;
};

template <typename Derived, typename D = DefaultDelete>
using SimpleRefCounted = RefCounted<Derived, SimpleCounter, D>;

template <typename T>
class IntrusivePtr {
    template <typename Y>
    friend class IntrusivePtr;

public:
    // Constructors
    IntrusivePtr() {
        ptr_ = nullptr;
    }
    IntrusivePtr(std::nullptr_t) {
        ptr_ = nullptr;
    }
    IntrusivePtr(T* ptr) {
        ptr_ = ptr;
        IncreaseRef();
    }

    template <typename Y>
    IntrusivePtr(const IntrusivePtr<Y>& other) {
        Reset(other.ptr_);
    }

    template <typename Y>
    IntrusivePtr(IntrusivePtr<Y>&& other) noexcept {
        Reset(other.ptr_);
        other.Reset();
    }

    IntrusivePtr(const IntrusivePtr& other) {
        Reset(other.ptr_);
    }

    IntrusivePtr(IntrusivePtr&& other) noexcept {
        Reset(other.ptr_);
        other.Reset();
    }

    // `operator=`-s
    IntrusivePtr& operator=(const IntrusivePtr& other) {
        if (ptr_ != other.ptr_) {
            Reset(other.ptr_);
        }
        return *this;
    }
    IntrusivePtr& operator=(IntrusivePtr&& other) noexcept {
        if (ptr_ != other.ptr_) {
            Reset(other.ptr_);
            other.Reset();
        }
        return *this;
    }

    // Destructor
    ~IntrusivePtr() {
        Reset();
    }

    // Modifiers
    void Reset() {
        DecreaseRef();
        ptr_ = nullptr;
    }

    void Reset(T* ptr) {
        if (ptr) {
            ptr->IncRef();
        }
        DecreaseRef();
        ptr_ = ptr;
    }

    template <typename Y>
    void Swap(IntrusivePtr<Y>& other) {
        std::swap(ptr_, other.ptr_);
    }

    // Observers
    T* Get() const {
        return ptr_;
    }

    T& operator*() const {
        return *ptr_;
    }

    T* operator->() const {
        return ptr_;
    }
    size_t UseCount() const {
        return ReferenceCount();
    }

    explicit operator bool() const {
        return ptr_ != nullptr;
    }

private:
    void IncreaseRef() {
        if (ptr_) {
            ptr_->IncRef();
        }
    }

    void DecreaseRef() {
        if (ptr_) {
            ptr_->DecRef();
        }
    }

    size_t ReferenceCount() const {
        if (ptr_) {
            return ptr_->RefCount();
        }
        return 0;
    }

    T* ptr_ = nullptr;
};

template <typename T, typename... Args>
IntrusivePtr<T> MakeIntrusive(Args&&... args) {
    return IntrusivePtr<T>(new T(std::forward<Args>(args)...));
}
