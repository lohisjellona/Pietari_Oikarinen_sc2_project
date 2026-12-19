#include<iostream>
#include "simulation.h"
#include <string> 
#include <fstream>
#include <vector>
#include <cmath>

int main(int argc, char *argv[]){


    // random parameters that will be overriden by the given parameters in input.dat
    std::vector<std::string> params {7, "moi"};

    //setting the parameters
    if (argc > 1){
        std::string filename = argv[1];
        std::fstream file;
        file.open(filename);
        std::string i;
        int n = 0;
        while (file >> i){
            if (n >= params.size()){ // if more parameters are given than are needed
                break;
            }
            params[n] = i;
            n++;
        }
        file.close();
    }

    // setting the default values
    // these default values give a pretty clean result while still running in ~4s on the fuksiläppäri at least
    int n_of_rects = 50;
    double max_size_of_rects = 7.0;
    double max_size_of_start_square = 50.0;
    double c_0 = 2.0;
    double c_min = 0.005;
    double alpha = 0.99;
    int i_max = 1000;

    // updating the parameters
    try{
        // if all the values are valid, they will be updated
        // if any of the given values are negative, they will be converted into positive ones
        n_of_rects = std::abs(std::stoi(params[0]));
        max_size_of_rects = std::abs(std::stod(params[1]));
        max_size_of_start_square = std::abs(std::stod(params[2]));
        c_0 = std::abs(std::stod(params[3]));
        c_min = std::abs(std::stod(params[4]));
        alpha = std::abs(std::stod(params[5]));
        i_max = std::abs(std::stoi(params[6]));
    } catch (std::invalid_argument& e) {
        // if some given values are not valid as parameters (at this point only checking if they are numbers)
        // then using the default ones
        std::cout << "Invalid type input given, using default parameters \n";
    }

    // if given c is zero or if the starting point is less than the stopping condition (since c decreases)
    if (!(c_min>0) | (c_min>c_0)) {
        throw std::runtime_error("Cannot reach c=0 or c cannot increase (c_min>c_0)");
    }

    // if given alpha does not decrease c (is greater than 1)
    if (alpha>=1.0) {
        throw std::invalid_argument("alpha must be less than 1");
    }

    // creating the Simulation-class object
    Simulation sim;

    int added_rects = 0; // to keep track how many rectangles have been added
    for (int i = 0; i<n_of_rects; i++){
        // if a rectangle is added, increase the amount of added rectangles
        if (sim.add_random_rectangle(max_size_of_start_square,max_size_of_rects)){
            added_rects += 1;
        }
    }

    // checking if the given amount of rectangles were added 
    if (added_rects < n_of_rects) {
        // and if the amount of rectangles was not added, print that that amount could not fit in that size square
        std::cout << "Could not add " << n_of_rects << " of maximum size " << max_size_of_rects << " rectangles into a square size " 
        << max_size_of_start_square << " added " << added_rects << " rectangles \n";
    }


    // instruction where to print the coordinates of the rectangles
    std::fstream rects_out;
    rects_out.open("../run/output_rects.dat",std::fstream::trunc | std::fstream::out);

    // printing the size of the starting square (for python plotting)
    // and the initial positions of the rectangles
    rects_out << max_size_of_start_square << "\n";
    sim.print_all(rects_out);
    
    // needed distributions for the generation of the random rectangles and their movement
    std::uniform_int_distribution<> distribution_index(0,sim.n_of_rects()-1);
    std::uniform_int_distribution<> distribution_move(1,3);
    std::uniform_int_distribution<> distribution_direction(0,3);
    std::uniform_real_distribution<> distribution_xi(0,1);

    double c = c_0;
    int i_resets = 0; // to keep track of total i

    // to print the evolution of f onto its own file 
    std::fstream f_out;
    f_out.open("../run/output_f.dat",std::fstream::trunc | std::fstream::out);
    // in both of the 'variable'.open the | std::fstream::out is needed to clear out the data already in the file

    // this is the algorithm
    // it runs until c reaches its (given) minimum value
    while (c > c_min){ 
        // then for each value of c, the algorithm runs for i steps
        for (int i = 0; i < i_max; i++){ 
            double f = sim.footprint(); //the footprint

            // random movement
            int random_rec1_index = distribution_index(sim.generator);
            int move = distribution_move(sim.generator);

            bool move_accepted = false; // from the simulation class if the move itself is accepted

            // this will take into account the random probability that also a move that increases f is accepted
            bool f_accepted = false;
                                     
            // for random movement
            int direction = distribution_direction(sim.generator);
            int random_rec2_index = distribution_index(sim.generator);

            // moving a random rectangle according to the random movement and direction
            if (move == 1){
                // in all of this we only set move_accepted to true if the method from 
                // the Simulation-class tells us that it was accepted
                if (sim.translation(random_rec1_index,direction,c)){
                    move_accepted = true;
                }
            }

            else if (move==2){
                if (sim.rotation(random_rec1_index)){
                    move_accepted = true;
                }
            }

            else {
                if (sim.swap(random_rec1_index,random_rec2_index)){
                    move_accepted = true;
                }
            }

            // here checking if the move is accepted, then we check if the algorithm accepts it
            if (move_accepted){
                double delta_f = sim.footprint() - f;
                double xi = distribution_xi(sim.generator);

                // accepts all movements that decrease f but has a chance to accept movements that increase f also
                if (xi < std::exp(-delta_f/c)){
                    f_accepted = true;
                }
            }

            // if the move is not accepted (by the random chance in accepting according to the one above)
            // we revert the move
            if (!f_accepted){
                if (move == 1){
                    sim.translation(random_rec1_index,direction,-c);
                }
                else if (move==2){
                    sim.rotation(random_rec1_index);
                }
                else {
                    sim.swap(random_rec1_index,random_rec2_index);
                }
            }

            //prints the values of i, f and c into the file output_f.dat
            f_out << i + i_resets*i_max << "\t" << sim.footprint() << "\t" << c << "\n";

        }
    c *= alpha; // decreasing c
    i_resets += 1; // keeping track of total i
    }

    sim.print_all(rects_out); // printing final positions of the rectangles

    // closing both files
    rects_out.close();
    f_out.close();
    
}