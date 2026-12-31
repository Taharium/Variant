#pragma once
#include <cstddef>
#include <algorithm>
#include <memory>
#include <limits>

template<typename... Types>
class Variant{
    public:
        ~Variant();

    private:
        using DestroyFunction = void(*)(void*);
        
        template<typename T>
        static void destroy(void* ptr){
            std::destroy_at(reinterpret_cast<T*>(ptr));
        }
        
        static constexpr DestroyFunction destroyF[] = {
            &destroy<Types>...
        };

        static constexpr size_t s_storageSize = std::max({sizeof(Types)...});
        static constexpr size_t s_alignmentSize = std::max({alignof(Types)...});
        
        static constexpr size_t s_npos = std::numeric_limits<size_t>::max();
        size_t m_index = s_npos;
        
        alignas(s_alignmentSize) std::byte m_storage[s_storageSize];
};

#include "../source/Variant.cpp"