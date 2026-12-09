#include<iostream>
#include "rec.h"


int main(){
    Rec test1(2,1,4,2);
    Rec test2(10,1,4,2);
    if (test1.is_not_overlapping(test2)){
        std::cout << "moi\n";
    }
    return 0;
}