#pragma once
#include <cstdint>
#include <vector>
#include <string>
#include <iostream>
#include "Macros.h"

template<typename T>
class MemPool final {
private:
  struct ObjectBlock {
    T m_Object;
    bool m_IsFree = true;
  };
  std::vector<ObjectBlock> m_Store;
  size_t m_NextFreeIndex = 0;

public:
  explicit MemPool(size_t numElems):m_Store(numElems,{T(), true})
  {
    ASSERT(reinterpret_cast<const ObjectBlock*>(&(m_Store[0].m_Object)) == &m_Store[0] , "T objectshould be first member of ObjectBlock.");
  }

  MemPool() = delete;
  MemPool(const MemPool&) = delete;
  MemPool(const MemPool&&) = delete;
  MemPool& operator=(const MemPool&) = delete;
  MemPool& operator=(const MemPool&&) = delete;

    template<typename... Args>
    T* Allocate(Args&&... args) noexcept
    {
        ObjectBlock* objBlock = &m_Store[m_NextFreeIndex];

        ASSERT(objBlock->m_IsFree,
        "Expected free ObjectBlock at index: " +
        std::to_string(m_NextFreeIndex));

        T* ret = &objBlock->m_Object;

        // Perfect forwarding + placement new
        ret = new (ret) T(std::forward<Args>(args)...);

        objBlock->m_IsFree = false;

        UpdateNextFreeIndex();

        return ret;
    }

  void UpdateNextFreeIndex() noexcept
  {   
    const size_t initialIndex = m_NextFreeIndex;

    while (!m_Store[m_NextFreeIndex].m_IsFree)
    {
        ++m_NextFreeIndex;

        if (m_NextFreeIndex == m_Store.size())[[unlikely]]
        {
            m_NextFreeIndex = 0;
        }

        if (m_NextFreeIndex == initialIndex)[[unlikely]]
        {
            ASSERT(m_NextFreeIndex != initialIndex , "Memory Pool out of space.");
            return; // Prevent infinite loop in release
        }
    }
  }

  void Deallocate(const T *elem) noexcept 
  {
    const auto elemIndex = (reinterpret_cast<const ObjectBlock*>(elem) - &m_Store[0]);
    ASSERT(elemIndex >= 0 && static_cast<size_t>(elemIndex) < m_Store.size(), "Element being deallocated does not belong to this Memory pool.");
    ASSERT(!m_Store[elemIndex].m_IsFree, "Expected in-use  ObjectBlock at index:" + std::to_string(elemIndex));

    m_Store[elemIndex].m_Object.~T();
    m_Store[elemIndex].m_IsFree = true;
  }
};
