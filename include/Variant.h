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
    //std::foward enables copying and moving
    template<typename T>
        requires(std::is_same_v<std::remove_cvref_t<T>, Types> || ...)
    Variant(T&& object){
        static_assert(AreUnique<Types...>::value && "No dupplicates allowed!");
        using U = std::remove_cvref_t<T>;
        if constexpr (std::is_same_v<U, Types> || ...){
                
            std::construct_at(
                reinterpret_cast<U*>(m_storage), 
                    std::forward<T>(object)
                );
                
                findIndex<U>(std::index_sequence_for<Types...>{});
            }
        }   
               
        ~Variant(){
            if(s_npos != m_index){
                destroyF[m_index](m_storage);
            }
        }
                
    private:
        //AreUnique receives an empty list -> return true
        template<typename... Types>
        struct AreUnique : std::true_type{};

        //partial specialization -> if AreUnique receives a type, use this implementation
        //AreUnique inherits form bool_constant which we can access its memeber by using ::value
        //by accessing its memeber with types still existing we engter the condition of bool_constant again
        //until there are no more types, then we us ethe first definition and return plain true,
        //now the bools get combined and can be accessed with ::value
        template<typename T, typename... Rest>
        struct AreUnique<T, Rest...> :
            std::bool_constant<
                (!std::is_same_v<T, Rest> && ...) &&
                AreUnique<Rest...>::value
            >{};

        //immediately invoked lambda expression
        template<typename T, std::size_t... I>
        void findIndex(std::index_sequence<I...>){
            ([&]{
                if constexpr (std::is_same_v<T, Types>){
                    m_index = I;
                }
            }(), ...);
        }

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
        std::size_t m_index = s_npos;
        
        alignas(s_alignmentSize) std::byte m_storage[s_storageSize];
};