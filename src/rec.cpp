#include "rec.h"
#include <iostream>
#include <string>

Rec::Rec(double x_0, double y_0, double w, double h):
    m_x_0 { x_0 },
    m_y_0 { y_0 },
    m_w { w },
    m_h { h }
{
}

double Rec::max_x() const{
    return m_x_0 + m_w;
}

double Rec::max_y() const{
    return m_y_0;
}

double Rec::min_x() const{
    return m_x_0;
}

double Rec::min_y() const{
    return m_y_0 - m_h;
}

void Rec::print() const{
    std::cout << m_x_0 << "\t" << m_y_0 << "\t" << m_w << "\t" << m_h << "\n"; 
}

void Rec::rotate(){
    m_y_0 -= m_w/2.0 - m_h/2.0;
    m_x_0 += m_h/2.0 - m_w/2.0;
    double new_h = m_w;
    m_w = m_h;
    m_h = new_h;

}

void Rec::move(std::string direction, double amount){
    if (direction == "left"){
        m_x_0 -= amount;
    }
    else if (direction == "up"){
        m_y_0 += amount;
    }
    else if (direction == "right"){
        m_x_0 += amount;
    }
    else if (direction == "down"){
        m_y_0 -= amount;
    }
}

void Rec::swap(Rec& other){
    double new_x_0 = other.m_x_0;
    double new_y_0 = other.m_y_0;
    double new_w = other.m_w;
    double new_h = other.m_h;

    other.m_x_0 = m_x_0;
    other.m_y_0 = m_y_0;
    other.m_w = m_w;
    other.m_h = m_h;

    m_x_0 = new_x_0;
    m_y_0 = new_y_0;
    m_w = new_w;
    m_h = new_h;
}

bool Rec::is_not_overlapping(Rec& other){
    if (&other == this){
        return false;
    }
    else if (max_x() < other.min_x()){
        return true;
    }
    else if (min_x() > other.max_x()){
        return true;
    }
    else if (min_y() > other.max_y()){
        return true;
    }
    else if (max_y() < other.min_y()){
        return true;
    }
    else {
        return false;
    }
}