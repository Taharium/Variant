#include <iostream>

//alignment -> where the address starts, the address has to be divisable by the alignment of the object
//in this case 1 which means any address can be used
//if int was used -> only addresses that are divisable by 4 can be used
//reason -> cpu's easy access, cache line (64b) -> if object is in between cachelines, 
//a second one needs to be retreived -> reason why sequential memory access is prefered
//size of object -> starts from the address it was aligned on till result of sizeof();
struct A{
    char data[32];
};

int main(){
    std::cout << alignof(A) << '\n';
    std::cout << sizeof(A) << '\n';
}