#include <iostream>
#include "String.hpp"
int main(){
    try{
        std::cout << "Enter string:\n";
        kibirev::String st("hello");
        kibirev::String b;
        std::cin >> b;
        std::cout << (st == b);
    } catch(const std::out_of_range& e){
        std::cerr << e.what() << '\n';
    } catch(const std::invalid_argument& e){
        std::cerr << e.what() << '\n';
    }
}