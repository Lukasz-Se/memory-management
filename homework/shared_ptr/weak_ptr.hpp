#pragma once
#include "shared_ptr.hpp"
#include <utility>

namespace my
{
template <typename T>
class weak_ptr
{
public:
    weak_ptr();
    weak_ptr(shared_ptr<T> &ptr);
    weak_ptr(weak_ptr<T> &ptr);
    weak_ptr(weak_ptr<T> &&ptr);
    ~weak_ptr();
    long use_count() const noexcept;
    shared_ptr<T> lock() const noexcept;
    void reset() noexcept;
    bool expired() const noexcept;

    weak_ptr<T> &operator=(const shared_ptr<T> &other) noexcept;
    weak_ptr<T> &operator=(const weak_ptr<T> &other) noexcept;
    weak_ptr<T> &operator=(weak_ptr<T> &&other) noexcept;

private:
    T *m_ptr = nullptr;
    shared_ptr<T>::controlBlock *m_controlBlock = nullptr;

    void Release();
};

template <typename T>
inline weak_ptr<T>::weak_ptr()
{
    m_controlBlock = new shared_ptr<T>::controlBlock;
}

template <typename T>
inline weak_ptr<T>::weak_ptr(shared_ptr<T> &ptr)
{
    m_ptr = ptr.m_ptr;
    m_controlBlock = ptr.m_controlBlock;
    m_controlBlock->m_weak_refs_count++;
}

template <typename T>
inline weak_ptr<T>::weak_ptr(weak_ptr<T> &ptr)
{
    Release();

    m_ptr = ptr.m_ptr;
    m_controlBlock = ptr.m_controlBlock;
}

template <typename T>
inline weak_ptr<T>::weak_ptr(weak_ptr<T> &&ptr)
{
    m_controlBlock = new shared_ptr<T>::controlBlock;
    std::swap(m_ptr, ptr.m_ptr);
    std::swap(m_controlBlock, ptr.m_controlBlock);
}

template <typename T>
inline weak_ptr<T>::~weak_ptr()
{
    Release();
}

template <typename T>
inline long weak_ptr<T>::use_count() const noexcept
{
    return static_cast<long>(m_controlBlock->m_shared_refs_count);
}

template <typename T>
inline shared_ptr<T> weak_ptr<T>::lock() const noexcept
{
    if (m_controlBlock && !expired())
    {
        m_controlBlock->m_shared_refs_count++;
        shared_ptr<T> output(m_ptr, m_controlBlock);
        return output;
    }

    return shared_ptr<T>();
}

template <typename T>
inline void weak_ptr<T>::reset() noexcept
{
    Release();

    m_ptr = nullptr;
    m_controlBlock = new shared_ptr<T>::controlBlock;
}

template <typename T>
inline bool weak_ptr<T>::expired() const noexcept
{
    if (use_count())
        return false;

    return true;
}

template <typename T>
inline weak_ptr<T> &weak_ptr<T>::operator=(const shared_ptr<T> &other) noexcept
{
    if (this->m_ptr != other.m_ptr)
    {
        this->Release();
        this->m_ptr = other.m_ptr;
        this->m_controlBlock = other.m_controlBlock;
        this->m_controlBlock->m_weak_refs_count++;
    }
    return *this;
}

template <typename T>
inline weak_ptr<T> &weak_ptr<T>::operator=(const weak_ptr<T> &other) noexcept
{
    if (this->m_ptr != other.m_ptr)
    {
        this->Release();
        this->m_ptr = other.m_ptr;
        this->m_controlBlock = other.m_controlBlock;
        this->m_controlBlock->m_weak_refs_count++;
    }
    return *this;
}

template <typename T>
inline weak_ptr<T> &weak_ptr<T>::operator=(weak_ptr<T> &&other) noexcept
{
    if (this->m_ptr != other.m_ptr)
    {
        this->Release();
        std::swap(this->m_ptr, other.m_ptr);
        std::swap(this->m_controlBlock, other.m_controlBlock);
        other.m_controlBlock = new shared_ptr<T>::controlBlock;
    }

    return *this;
}

template <typename T>
inline void weak_ptr<T>::Release()
{
    if (m_controlBlock)
    {
        if (m_controlBlock->m_weak_refs_count)
            m_controlBlock->m_weak_refs_count--;
        if (m_controlBlock->m_weak_refs_count == 0 && m_controlBlock->m_shared_refs_count == 0)
            delete m_controlBlock;
    }
}

} // namespace my