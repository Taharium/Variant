#pragma once
#include <cstddef>
#include <algorithm>
#include <memory>
#include <limits>
#include <type_traits>
#include <utility>

template<typename... Types>
class Variant{
    public:
        Variant(){ //... expands a pattern not only agrguments
            m_index = s_npos;
        }

        //fold expression evaluated at compile time
        //unfolds to for example
        //(std::is_same_v<float, int> || std::is_same_v<float, float> || std::is_same_v<float, double>)
        template<typename T>
        Variant(T object){
            if constexpr (std::is_same_v<T, Types> || ...){
                findIndex<T>(std::index_sequence_for<Types...>{});
                std::construct_at(reinterpret_cast<T*>(m_storage), object);
            }
        }

        template<typename T, std::size_t... I>
        void findIndex(std::index_sequence<I...>){
            (compare<T, Types, I>(), ...);
        }

        template<typename T, typename U, std::size_t I>
        void compare(){
            if constexpr (std::is_same_v<T, U>){
                m_index = I;
            } 
        }
        

        ~Variant(){
            if(s_npos != m_index){
                destroyF[m_index](m_storage);
            }
        }

    private:
        using DestroyFunction = void(*)(void*);
        
        template<typename T>
        static void destroy(void* ptr){
            std::destroy_at(reinterpret_cast<T*>(ptr));
        }
        
        static constexpr DestroyFunction destroyF[] = {
            &destroy<Types>...
        };

        static constexpr std::size_t s_storageSize = std::max({sizeof(Types)...});
        static constexpr std::size_t s_alignmentSize = std::max({alignof(Types)...});
        
        static constexpr std::size_t s_npos = std::numeric_limits<std::size_t>::max();
        size_t m_index = s_npos;
        
        alignas(s_alignmentSize) std::byte m_storage[s_storageSize];
};

#include "../source/Variant.cpp"