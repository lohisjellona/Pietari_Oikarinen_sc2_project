#include "simulation.h"
#include <iostream>
#include <iomanip>
#include <cmath>
#include <random>
#include <chrono>


void Simulation::print_all() const{
    for (int i=0; i < m_recs.size(); i++){
        std::cout << m_recs[i].m_x_0 << "\t" << m_recs[i].m_y_0 << "\t" << m_recs[i].m_w << "\t" << m_recs[i].m_h << "\n";
    }
}

double Simulation::footprint() {
    double min_x = m_recs[0].min_x();
    double max_x = m_recs[0].max_x();
    double min_y = m_recs[0].min_y();
    double max_y = m_recs[0].max_y();

    for (int i=0; i < m_recs.size(); i++){
        min_x = std::min(m_recs[i].min_x(), min_x);
        max_x = std::max(m_recs[i].max_x(), max_x);
        min_y = std::min(m_recs[i].min_y(), min_y);
        min_y = std::max(m_recs[i].max_y(), min_y);
    }

    return std::abs(max_x-min_x)*std::abs(max_y-min_y);
}

bool Simulation::overlaps_with_none(Rec rect){
    bool is_not_overlapping = true;
    for (int i=0; i < m_recs.size(); i++){
        if (!rect.is_not_overlapping(m_recs[i])){
            is_not_overlapping = false;
        }
    }
    return is_not_overlapping;
}

void Simulation::add_rectangle(Rec rect){
    if (overlaps_with_none(rect)){
        m_recs.push_back(rect);
    }
}

void Simulation::add_rectangle_by_coords(double x_0, double y_0, double w, double h){
    Rec rect(x_0, y_0, w, h);
    if (overlaps_with_none(rect)){
        m_recs.push_back(rect);
    }
}

void Simulation::add_random_rectangle(double max_size){
    double minimum = -max_size/2;
    double maximum = max_size/2;
    bool is_added = false;
    int i = 0;
    while ((!is_added)&&(i < 1000)){
        std::mt19937 generator(std::chrono::system_clock::now().time_since_epoch().count());
        std::uniform_real_distribution<double> distribution(minimum,maximum);
        double x_0 = distribution(generator);
        double y_0 = distribution(generator);
        double w = std::abs(distribution(generator));
        double h = std::abs(distribution(generator));
        Rec rect(x_0, y_0, w, h);
        if (overlaps_with_none(rect)&&(x_0+w<maximum)&&(y_0-h>minimum)){
            m_recs.push_back(rect);
            is_added = true;
        }

    }
}

bool Simulation::move_random(double max_vertical_movement){
    bool has_moved = false;

    std::mt19937 generator(std::chrono::system_clock::now().time_since_epoch().count());
    std::uniform_int_distribution<> distribution_rec(0,m_recs.size()-1);
    std::uniform_int_distribution<> distribution_move(1,3);
    int random_rec1_index = distribution_rec(generator);
    int move = distribution_move(generator);

    if (move == 1){
        std::uniform_int_distribution<> distribution_move_vertical(0,3);
        std::uniform_real_distribution<double> distribution_movement(0,max_vertical_movement);
        int direction = distribution_move_vertical(generator);
        double movement = distribution_movement(generator);
        m_recs[random_rec1_index].move_vertical(direction,movement);
        if (!overlaps_with_none(m_recs[random_rec1_index])){
            has_moved = true;
        }
        else {
            m_recs[random_rec1_index].move_vertical(direction,-movement);
        }
    }

    else if (move == 2){
        m_recs[random_rec1_index].rotate();
        if (overlaps_with_none(m_recs[random_rec1_index])){
            has_moved = true;
        }
        else {
            m_recs[random_rec1_index].rotate();
        }
    }

    else {
        int random_rec2_index = distribution_rec(generator);
        m_recs[random_rec1_index].swap(m_recs[random_rec2_index]);
        if (overlaps_with_none(m_recs[random_rec1_index])){
            has_moved = true;
        }
        else {
            m_recs[random_rec1_index].swap(m_recs[random_rec2_index]);
        }
    }


    return has_moved;
}



