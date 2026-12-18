// this file contains the functionality for the class Rec

#include "rec.h"
#include <iostream>

Rec::Rec(double x_0, double y_0, double w, double h): // constructor
    // saving the given values
    m_x_0 { x_0 }, 
    m_y_0 { y_0 },
    m_w { w },
    m_h { h }
{
}

// below methods return the value their name says
double Rec::max_x() const{
    return m_x_0 + m_w; // since x_0 is the leftmost x coordinate 
}

double Rec::max_y() const{
    return m_y_0; // y_0 already the topmost y value
}

double Rec::min_x() const{
    return m_x_0; // x_0 already leftmost x value
}

double Rec::min_y() const{
    return m_y_0 - m_h; 
}

// prints out values in the order: leftmost x, topmost y, width, height (important to know this order for later)
void Rec::print() const{
    std::cout << m_x_0 << "\t" << m_y_0 << "\t" << m_w << "\t" << m_h << "\n"; 
}

// first movement, rotation
void Rec::rotate(){
    m_y_0 -= m_w/2.0 - m_h/2.0; // shifts the topmost y-coordinate by half of the height minus half of the width
    m_x_0 += m_h/2.0 - m_w/2.0; // shifts the leftmost x-coordinate by half of the height minus hald of the width
    // these work for both cases: if height >= width or if width > height

    // swapping width and height
    double new_h = m_w;
    m_w = m_h;
    m_h = new_h;

}

// vertical movement by a given amount
void Rec::move_vertical(int direction, double amount){
    // direction given as an integer, so it is also important to know which direction is which for testing
    // in the actual simulation, the direction is chosen randomly and so it does no matter which integer
    // corresponds to which direction
    if (direction == 0){ // left
        m_x_0 -= amount;
    }
    else if (direction == 1){ // up
        m_y_0 += amount;
    }
    else if (direction == 2){ // right
        m_x_0 += amount;
    }
    else if (direction == 3){ // down
        m_y_0 -= amount;
    }
}

// swapping two rectangles, here using pass-by-reference since we need the other rectangle to swap the coordinates
// and this is easiest to do if we can treat the other rectangle also as a Rec-class object
void Rec::swap(Rec& other){
    // temporary variables for swapping
    double new_x_0 = other.m_x_0;
    double new_y_0 = other.m_y_0;
    double new_w = other.m_w;
    double new_h = other.m_h;

    // setting the new coordinates for the other rectanle
    other.m_x_0 = m_x_0;
    other.m_y_0 = m_y_0;
    other.m_w = m_w;
    other.m_h = m_h;

    // moving the rectangle itself into the position of the other
    m_x_0 = new_x_0;
    m_y_0 = new_y_0;
    m_w = new_w;
    m_h = new_h;
}

// checking whether the rectangle overlaps with another, given, rectangle
// here again using pass-by-reference since again it's easier to compare the values if both rectangles are 
// Rec-class objects
bool Rec::is_not_overlapping(Rec& other){
    // first checking if the rectangle is itself, this is important for later when we have a vector containing rectangles
    // and want to check whether one of the rectangles overlaps with any other rectangle 
    if (&other == this){
        return true; 
        // and this of course returns true since otherwise for a list containing the rectangle itself, it would 
        // always return false
    }

    // then checking if the rectangle is completely on one side of the other rectangle
    else if (max_x() < other.min_x()){ 
        return true;
        // completely on left
    }
    else if (min_x() > other.max_x()){
        return true;
        // completely on right
    }
    else if (min_y() > other.max_y()){
        return true;
        // completely above
    }
    else if (max_y() < other.min_y()){
        return true;
        // completely below
    }
    else {
        return false;
        // if the rectangle is not completely on one side of the other one, they must overlap
    }
}