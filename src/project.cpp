#include<iostream>
#include "rec.h"

int main(){
    Rec test1(0,0,4,2);
    test1.print();
    test1.rotate();
    test1.print();
    return 0;
}