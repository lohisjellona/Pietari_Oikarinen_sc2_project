#include<iostream>
#include "simulation.h"

int main(int argc, char *argv[]){

    int n_of_rects = std::stoi(argv[1]);
    double max_size_of_rects = std::stod(argv[2]);
    double max_size_of_start_square = std::stod(argv[3]);
    int n_of_steps = std::stoi(argv[4]);
    double c_0 = std::stod(argv[5]);
    //double alpha = std::stod(argv[6]);

    std::cout << max_size_of_start_square << "\n";

    Simulation sim;
    for (int i = 0; i<n_of_rects; i++){
        sim.add_random_rectangle(max_size_of_start_square,max_size_of_rects);
    }

    sim.print_all();

    std::uniform_int_distribution<> distribution_index(0,sim.n_of_rects()-1);
    std::uniform_int_distribution<> distribution_move(1,3);
    std::uniform_int_distribution<> distribution_direction(0,3);

    int accepted = 0;

    for (int i = 0; i < n_of_steps; i++){
        double c = c_0;
        int random_rec1_index = distribution_index(sim.generator);
        int move = distribution_move(sim.generator);
        bool move_accepted = false;

        if (move == 1){
            int direction = distribution_direction(sim.generator);
            if (sim.translation(random_rec1_index,direction,c)){
                move_accepted = true;
                accepted += 1;
            }
        }

        else if (move==2){
            if (sim.rotation(random_rec1_index)){
                move_accepted = true;
                accepted += 1;
            }
        }

        else {
            int random_rec2_index = distribution_index(sim.generator);
            if (sim.swap(random_rec1_index,random_rec2_index)){
                move_accepted = true;
                accepted += 1;
            }
        }

    }
    //std::cout << accepted << "\n";
    sim.print_all();
    
}