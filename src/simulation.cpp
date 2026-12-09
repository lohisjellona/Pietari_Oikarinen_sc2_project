#include "simulation.h"
#include <iostream>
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

void Simulation::add_rectangle(Rec rect){
    bool is_not_overlapping = true;
    for (int i=0; i < m_recs.size(); i++){
        if (!rect.is_not_overlapping(m_recs[i])){
            is_not_overlapping = false;
        }
    }
    if (is_not_overlapping){
        m_recs.push_back(rect);
    }
    else {
        std::cout << "Rectangle this size not allowed here\n";
    }
}

bool Simulation::add_rectangle_by_coords(double x_0, double y_0, double w, double h){
    Rec rect(x_0, y_0, w, h);
    bool is_not_overlapping = true;
    for (int i=0; i < m_recs.size(); i++){
        if (!rect.is_not_overlapping(m_recs[i])){
            is_not_overlapping = false;
        }
    }
    if (is_not_overlapping){
        m_recs.push_back(rect);
        return true;
    }
    else {
        return false;
    }
}

void Simulation::add_random_rectangle(double max_size){
    double minimum = -max_size/2;
    double maximum = max_size/2;
    bool is_added = false;
    int i = 0;
    while ((!is_added)&&(i < 1000)){
        std::mt19937 generator;
        std::uniform_real_distribution<double> distribution(minimum,maximum);
        generator.seed(std::chrono::system_clock::now().time_since_epoch().count());
        double x = distribution(generator);
        double y = distribution(generator);
        double w = distribution(generator);
        double h = distribution(generator);
        if ((add_rectangle_by_coords(x,y,w,h))&&(x+w<maximum)&&(y-h>minimum)){
            is_added = true;
        }
    }



}
