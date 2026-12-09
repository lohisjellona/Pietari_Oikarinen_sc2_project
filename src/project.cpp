#include<iostream>
#include "simulation.h"

int main(int argc, char *argv[]){
    Simulation sim;
    for (int i = 0; i<std::stoi(argv[1]); i++){
        sim.add_random_rectangle(std::stod(argv[2]));
    }

    sim.print_all();

    for (int i = 0; i < 10000; i++){
        sim.move_random(1.0);
    }
    
    sim.print_all();
    
}