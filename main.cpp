#include <iostream>
#include "include/Variant.h"

//alignment -> where the address starts, the address has to be divisable by the alignment of the object
//in this case 1 which means any address can be used
//if int was used -> only addresses that are divisable by 4 can be used
//reason -> if object missaligned -> undefined behaviour, c++ requires correct alignment -> 
//else object can be constructed
//cpu's easy access, cache line (64b) -> if object is in between cachelines, 
//a second one needs to be retreived -> reason why sequential memory access is prefered
//size of object -> starts from the address it was aligned on till result of sizeof();
struct A{
    char data;
};

struct B{
    double a;
};

struct C{
    int t;
};

int main(){
    Variant<A, B, C> value;
    std::cout << alignof(decltype(value)) << '\n';
    std::cout << sizeof(value) << '\n';
}