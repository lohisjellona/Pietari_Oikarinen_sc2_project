#include<iostream>
#include "simulation.h"
#include <string> 
#include <fstream>
#include <vector>
#include <cmath>

int main(int argc, char *argv[]){

    std::vector<std::string> params {"10","3","10","5","0.5","0.95","100"};

    if (argc > 1){
        std::string filename = argv[1];
        std::fstream file;
        file.open(filename);
        std::string i;
        int n = 0;
        while (file >> i){
            if (n >= params.size()){
                break;
            }
            params[n] = i;
            n++;
        }
        file.close();
    }


    int n_of_rects = std::stoi(params[0]);
    double max_size_of_rects = std::stod(params[1]);
    double max_size_of_start_square = std::stod(params[2]);
    double c_0 = std::stod(params[3]);
    double c_min = std::stod(params[4]);
    double alpha = std::stod(params[5]);
    double i_max = std::stoi(params[6]);

    Simulation sim;
    for (int i = 0; i<n_of_rects; i++){
        sim.add_random_rectangle(max_size_of_start_square,max_size_of_rects);
    }
    std::fstream rects_out;
    rects_out.open("../run/output_rects.dat",std::fstream::trunc | std::fstream::out);

    rects_out << max_size_of_start_square << "\n";
    sim.print_all(rects_out);
    

    std::uniform_int_distribution<> distribution_index(0,sim.n_of_rects()-1);
    std::uniform_int_distribution<> distribution_move(1,3);
    std::uniform_int_distribution<> distribution_direction(0,3);
    std::uniform_real_distribution<> distribution_xi(0,1);

    double c = c_0;
    int i_resets = 0;

    std::fstream f_out;
    f_out.open("../run/output_f.dat",std::fstream::trunc | std::fstream::out);

    while (c > c_min){
        for (int i = 0; i < i_max; i++){
            double f = sim.footprint();
            int random_rec1_index = distribution_index(sim.generator);
            int move = distribution_move(sim.generator);
            bool move_accepted = false;
            bool f_accepted = false;
            int direction = distribution_direction(sim.generator);
            int random_rec2_index = distribution_index(sim.generator);

            if (move == 1){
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

            if (move_accepted){
                double delta_f = sim.footprint() - f;
                double xi = distribution_xi(sim.generator);
                if (xi < std::exp(-delta_f/c)){
                    f_accepted = true;
                }
            }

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
            f_out << i + i_resets*i_max << "\t" << sim.footprint() << "\t" << c << "\n";

        }
    c *= alpha;
    i_resets += 1;
    }

    sim.print_all(rects_out);
    rects_out.close();
    f_out.close();
    
}