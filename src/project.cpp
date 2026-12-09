#include<iostream>
#include "simulation.h"

int main(){
    Rec test1(2,1,4,2);
    Rec test2(10,1,4,2);
    Simulation sim;
    sim.add_rectangle(test1);
    sim.add_random_rectangle(10);
    sim.add_rectangle(test2);
    sim.add_rectangle_by_coords(8,2,5,1);
    sim.print_all();
}