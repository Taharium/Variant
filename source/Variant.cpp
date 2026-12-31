#include "../include/Variant.h"

template<typename T>
void destroy(void* ptr){
    std::destroy_at(reinterpret_cast<T*>(ptr));
}

template<typename... Types>
Variant<Types...>::~Variant(){
    if(s_npos != m_index){
        destroyF[m_index](m_storage);
    }
}

