#pragma once
#include "shared_ptr.hpp"

namespace my
{
template <typename T>
class weak_ptr
{
public:
    explicit weak_ptr(shared_ptr<T> &ptr);
    long use_count() const noexcept;
   // my::shared_ptr<T> lock() const constexpr;
    // void reset() noexcept;
    // bool expired() const noexcept;

private:
    const T* m_ptr = nullptr;
    shared_ptr<T>::controlBlock* m_controlBlock = nullptr;
};

template <typename T>
inline weak_ptr<T>::weak_ptr(shared_ptr<T> &ptr)
{
    m_ptr = ptr.m_ptr;   
    m_controlBlock = ptr.m_controlBlock;
    m_controlBlock->m_weak_refs_count++;
}

template <typename T>
inline long weak_ptr<T>::use_count() const noexcept
{
    return m_controlBlock->m_shared_refs_count;
}

//template <typename T>
//inline my::shared_ptr<T> weak_ptr<T>::lock() const noexcept
//{
//    return my::shared_ptr<T> output(m_ptr);
//}

} // namespace my