#include "simulation.h"
#include <iostream>
#include <iomanip>
#include <cmath>
#include <random>

// average value for x
double Simulation::average_x() const{
    double total_x = 0; // where the average value is saved 

    // going through all the rectangles and adding their leftmost x-coordinate to total_x 
    for (int i = 0; i < m_recs.size(); i++){
        total_x += m_recs[i].m_x_0;
    }

    return total_x/m_recs.size(); // returns the average (total divided by number of rectangles)
}

// this is the same as for x but for y
double Simulation::average_y() const{
    double total_y = 0;
    for (int i = 0; i < m_recs.size(); i++){
        total_y += m_recs[i].m_y_0;
    }
    return total_y/m_recs.size();
}

// prints all the rectangles' coordinates in the same way as described in the Rec-class
void Simulation::print_all(std::ostream& out) const{
    // this also takes as an argument (pass-by-reference) the location where we want to print these values
    // comes in handy later when we want to automatically write the coordinates in a seperate file (and not redirect from the terminal)

    double avg_x = average_x();
    double avg_y = average_y();
    for (int i=0; i < m_recs.size(); i++){
        // here we subtract the average x and y to re-center the rectangles
        out << m_recs[i].m_x_0 - avg_x << "\t" << m_recs[i].m_y_0 - avg_y << "\t" << m_recs[i].m_w << "\t" << m_recs[i].m_h << "\n";
    }
}

// calculates the footprint
double Simulation::footprint() {

    // first saving the maximum and minimum values for the first rectangle so we have something to compare with
    double min_x = m_recs[0].min_x();
    double max_x = m_recs[0].max_x();
    double min_y = m_recs[0].min_y();
    double max_y = m_recs[0].max_y();

    // going through all the rectangles and comparing the minimum and maximum values with the current ones
    // also setting the minimum and maximum values of these compared values as the min/max
    for (int i=0; i < m_recs.size(); i++){
        min_x = std::min(m_recs[i].min_x(), min_x); 
        max_x = std::max(m_recs[i].max_x(), max_x);
        min_y = std::min(m_recs[i].min_y(), min_y);
        max_y = std::max(m_recs[i].max_y(), max_y);
    }

    // returns width*height of the whole footprint
    return std::abs(max_x-min_x)*std::abs(max_y-min_y);
}

// return the number of rectangles saved in the vector i.e. it's size
int Simulation::n_of_rects(){
    return m_recs.size();
}

// this checks whether a given rectangle overlaps with any other rectangle in this Simulation class object
bool Simulation::overlaps_with_none(Rec& rect){
    // taken as pass-by-reference the rectangle so the method is_not_overlapping from the Rec-class knows if the rectangle is itself
    // if this is not taken as pass-by-reference, the method is_not_overlapping will always think the rectangle itself is another rectangle
    // and return false

    // going through all the rectangles
    for (int i=0; i < m_recs.size(); i++){
        // checking if the rectangle overlaps with another one with the method written in the Rec-class
        if (!rect.is_not_overlapping(m_recs[i])){
            return false;
        }
    }
    // if we got this far, the rectangle does not overlap with any other rectangle
    return true;
}

// adding an already Rec-class object
void Simulation::add_rectangle(Rec rect){
    // only add it if it overlaps with none of the rectangles already in the vector (m_recs)
    if (overlaps_with_none(rect)){
        m_recs.push_back(rect);
    }
}

// this one allows one to add rectangle by coordinates (leftmost x, topmost y, width, height)
void Simulation::add_rectangle_by_coords(double x_0, double y_0, double w, double h){

    // creating a Rec-class object with these coordinates
    Rec rect(x_0, y_0, w, h);

    //only add it if it overlaps with none of the existing ones
    if (overlaps_with_none(rect)){
        m_recs.push_back(rect);
    }
}

// a random rectangle adding method
bool Simulation::add_random_rectangle(double max_size_of_start, double max_size_of_rects){
    // takes as arguments the maximum size of the starting square, so it knows where to (try) create the new rectangles
    // also takes as an argument the maximum size for each individual rectangle

    // area centered at (0,0)
    double area_min_xy = -max_size_of_start/2;
    double area_max_xy = max_size_of_start/2;

    bool is_added = false;   // to keep track if the rectangle is added, obviously in the beginning it is not
    int i = 0; // to keep track how many times it has tried to add a rectangle 

    // uniform real distributions for the x and y coordinates and the width and height
    std::uniform_real_distribution<double> distribution_xy(area_min_xy,area_max_xy); // this can give values < 0
    std::uniform_real_distribution<double> distribution_wh(max_size_of_rects/10,max_size_of_rects); // this only gives values > 0
    // two different distributions are used, so that we dont have negative width (or width to another direction) because then
    // (x_0, y_0) would not be the topleft corner anymore

    // a while loop to try to add a random rectangle a thousand times, because sometimes the rectangle might be too big to add 
    // to an existing configuration
    while ((!is_added)&&(i < 1000)){

        // random values for the topleft corner, width and height
        double x_0 = distribution_xy(generator);
        double y_0 = distribution_xy(generator);
        double w = distribution_wh(generator);
        double h = distribution_wh(generator);

        Rec rect(x_0, y_0, w, h); // a Rec-class object from the values

        //adding the rectangle only if it does not overlap with any existing rectangles and it is inside the given starting square
        if ((overlaps_with_none(rect))&&(x_0+w<area_max_xy)&&(y_0-h>area_min_xy)&&(y_0<area_max_xy)&&(x_0>area_min_xy)){
            m_recs.push_back(rect);
            is_added = true; // setting the bool is_added to true to not add anymore rectangles than 1
        }
        i += 1;
    }
    return is_added;
}

// moving a rectangle at a given index in the vector
bool Simulation::translation(int index_of_rect, int direction, double movement){
    m_recs[index_of_rect].move_vertical(direction,movement); // vertical movement

    // if the rectangle does not overlap with any other rectangles in the new position, return true to let the future program
    // know that the move was allowed
    if (overlaps_with_none(m_recs[index_of_rect])){
        return true;
    }
    else {
        // if the move was not allowed, move the rectangle back to where it started from and return false (the move was not allowed)
        m_recs[index_of_rect].move_vertical(direction,-movement);
        return false;
    }
}

// swapping two rectangles
bool Simulation::swap(int index_of_rect1, int index_of_rect2){
    m_recs[index_of_rect1].swap(m_recs[index_of_rect2]); // from Rec-class

    // now checking whether either of the rectangles overlap with any other rectangle
    if ((overlaps_with_none(m_recs[index_of_rect1]))&&(overlaps_with_none(m_recs[index_of_rect2]))){
        // let the future program know that the move was allowed
        return true;
    }
    else {
        // swapping back and return false
        m_recs[index_of_rect1].swap(m_recs[index_of_rect2]);
        return false;
    }
}

// rotational movement by 90-degrees
bool Simulation::rotation(int index_of_rect){
    m_recs[index_of_rect].rotate();
    if (overlaps_with_none(m_recs[index_of_rect])){
        // same as before
        return true;
    }
    else {
        // same here too as before 
        m_recs[index_of_rect].rotate();
        return false;
    }
}




