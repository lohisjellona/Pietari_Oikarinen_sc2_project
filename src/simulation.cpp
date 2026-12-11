#include "simulation.h"
#include <iostream>
#include <iomanip>
#include <cmath>
#include <random>


double Simulation::average_x() const{
    double total_x = 0;
    for (int i = 0; i < m_recs.size(); i++){
        total_x += m_recs[i].m_x_0;
    }
    return total_x/m_recs.size();
}

double Simulation::average_y() const{
    double total_y = 0;
    for (int i = 0; i < m_recs.size(); i++){
        total_y += m_recs[i].m_y_0;
    }
    return total_y/m_recs.size();
}

void Simulation::print_all(std::ostream& out) const{
    double avg_x = average_x();
    double avg_y = average_y();
    for (int i=0; i < m_recs.size(); i++){
        out << m_recs[i].m_x_0 - avg_x << "\t" << m_recs[i].m_y_0 - avg_y << "\t" << m_recs[i].m_w << "\t" << m_recs[i].m_h << "\n";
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
        max_y = std::max(m_recs[i].max_y(), max_y);
    }

    return std::abs(max_x-min_x)*std::abs(max_y-min_y);
}

int Simulation::n_of_rects(){
    return m_recs.size();
}

bool Simulation::overlaps_with_none(Rec& rect){
    for (int i=0; i < m_recs.size(); i++){
        if (!rect.is_not_overlapping(m_recs[i])){
            return false;
        }
    }
    return true;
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

void Simulation::add_random_rectangle(double max_size_of_start, double max_size_of_rects){
    double area_min_xy = -max_size_of_start/2;
    double area_max_xy = max_size_of_start/2;
    bool is_added = false;
    int i = 0;
    std::uniform_real_distribution<double> distribution_xy(area_min_xy,area_max_xy);
    std::uniform_real_distribution<double> distribution_wh(max_size_of_rects/20,max_size_of_rects);
    while ((!is_added)&&(i < 1000)){
        double x_0 = distribution_xy(generator);
        double y_0 = distribution_xy(generator);
        double w = distribution_wh(generator);
        double h = distribution_wh(generator);
        Rec rect(x_0, y_0, w, h);
        if (overlaps_with_none(rect)&&(x_0+w<area_max_xy)&&(y_0-h>area_min_xy)){
            m_recs.push_back(rect);
            is_added = true;
        }
    }
}

bool Simulation::translation(int index_of_rect, int direction, double movement){
    m_recs[index_of_rect].move_vertical(direction,movement);
    if (overlaps_with_none(m_recs[index_of_rect])){
        return true;
    }
    else {
        m_recs[index_of_rect].move_vertical(direction,-movement);
        return false;
    }
}

bool Simulation::swap(int index_of_rect1, int index_of_rect2){
    m_recs[index_of_rect1].swap(m_recs[index_of_rect2]);
    if ((overlaps_with_none(m_recs[index_of_rect1]))&&(overlaps_with_none(m_recs[index_of_rect2]))){
        return true;
    }
    else {
        m_recs[index_of_rect1].swap(m_recs[index_of_rect2]);
        return false;
    }
}

bool Simulation::rotation(int index_of_rect){
    m_recs[index_of_rect].rotate();
    if (overlaps_with_none(m_recs[index_of_rect])){
        return true;
    }
    else {
        m_recs[index_of_rect].rotate();
        return false;
    }
}




