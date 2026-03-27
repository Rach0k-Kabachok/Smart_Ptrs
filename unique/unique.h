#pragma once

#include "compressed_pair.h"

#include <cstddef>  // std::nullptr_t
#include <functional>

struct Slug {
    template <typename T>
    void operator()(T* ptr) const {
        delete ptr;
    }
};

struct SlugArr {
    template <typename T>
    void operator()(T* ptr) const {
        delete[] ptr;
    }
};

template <typename T, typename Deleter = std::conditional_t<std::is_array_v<T>, SlugArr, Slug>>
class UniquePtr {
public:
    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Constructors

    explicit UniquePtr(T* ptr = nullptr) {
        Get() = ptr;
    }

    UniquePtr(T* ptr, Deleter deleter) {
        Get() = ptr;
        GetDeleter() = std::move(deleter);
    }

    UniquePtr(UniquePtr&& other) noexcept {
        Reset(other.Release());
        GetDeleter() = std::move(other.GetDeleter());
    }

    template <typename U2, typename E2>
    UniquePtr(UniquePtr<U2, E2>&& other) noexcept {
        Reset(other.Release());
        GetDeleter() = std::move(other.GetDeleter());
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // `operator=`-s

    UniquePtr& operator=(UniquePtr&& other) noexcept {
        if (Get() != other.Get()) {
            Reset(other.Release());
            GetDeleter() = std::move(other.GetDeleter());
        }
        return *this;
    }

    UniquePtr& operator=(std::nullptr_t) {
        Reset();
        return *this;
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Destructor

    ~UniquePtr() {
        GetDeleter()(Get());
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Modifiers

    T* Release() {
        T* temp = Get();
        Get() = nullptr;
        return temp;
    }

    void Reset(T* ptr = nullptr) {
        if (Get()) {
            T* temp = Get();
            Get() = ptr;
            GetDeleter()(temp);
        } else {
            Get() = ptr;
        }
    }

    void Swap(UniquePtr& other) {
        std::swap(Get(), other.Get());
        std::swap(GetDeleter(), other.GetDeleter());
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Observers

    T* Get() const {
        return data_.GetFirst();
    }

    T*& Get() {
        return data_.GetFirst();
    }

    Deleter& GetDeleter() {
        return data_.GetSecond();
    }
    const Deleter& GetDeleter() const {
        return data_.GetSecond();
    }

    explicit operator bool() const {
        return Get() != nullptr;
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Single-object dereference operators

    template <typename U = T>
    auto operator*() const noexcept -> std::enable_if_t<!std::is_void_v<U>, U&> {
        return *Get();
    }

    template <typename U = T>
    auto operator->() const noexcept -> std::enable_if_t<!std::is_void_v<U>, U*> {
        return Get();
    }

private:
    CompressedPair<T*, Deleter> data_;
};

// Specialization for arrays
template <typename T, typename Deleter>
class UniquePtr<T[], Deleter> : public UniquePtr<T, Deleter> {
public:
    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Constructors

    explicit UniquePtr(T* ptr = nullptr) {
        Get() = ptr;
    }

    UniquePtr(T* ptr, Deleter deleter) {
        Get() = ptr;
        GetDeleter() = std::move(deleter);
    }

    template <typename U2, typename E2>
    UniquePtr(UniquePtr<U2, E2>&& other) noexcept {
        Reset(other.Release());
        GetDeleter() = std::move(other.GetDeleter());
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // `operator=`-s

    UniquePtr& operator=(UniquePtr&& other) noexcept {
        if (Get() != other.Get()) {
            Reset(other.Release());
            GetDeleter() = std::move(other.GetDeleter());
        }
        return *this;
    }

    UniquePtr& operator=(std::nullptr_t) {
        Reset();
        return *this;
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Destructor

    ~UniquePtr() {
        GetDeleter()(Get());
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Modifiers

    T* Release() {
        T* temp = Get();
        Get() = nullptr;
        return temp;
    }

    void Reset(T* ptr = nullptr) {
        if (Get()) {
            T* temp = Get();
            Get() = ptr;
            GetDeleter()(temp);
        } else {
            Get() = ptr;
        }
    }

    void Swap(UniquePtr& other) {
        std::swap(Get(), other.Get());
        std::swap(GetDeleter(), other.GetDeleter());
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Observers

    T* Get() const {
        return data_.GetFirst();
    }

    T*& Get() {
        return data_.GetFirst();
    }

    Deleter& GetDeleter() {
        return data_.GetSecond();
    }
    const Deleter& GetDeleter() const {
        return data_.GetSecond();
    }

    explicit operator bool() const {
        return Get() != nullptr;
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Multiple-object dereference operators

    template <typename N, typename U = T>
    auto operator[](N num) const noexcept -> std::enable_if_t<!std::is_void_v<U>, U&> {
        return Get()[num];
    }

private:
    CompressedPair<T*, Deleter> data_;
};
