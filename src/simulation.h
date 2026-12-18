// this is now the class for the simulation, meaning it contains the logic behind a group of rectangles, not the algorithm

#include "rec.h"
#include <vector>
#include <chrono>
#include <random>

class Simulation{
    public:
        // a vector that keeps all the rectangles as Rec-class objects
        std::vector<Rec> m_recs {};

        // the generator for random numbers, it is inside the Simulation-class so that for instance of the class, the seed 
        // is the same every time new random numbers are calculated 
        std::mt19937 generator;
        // using the time now as the seed
        Simulation(): generator(std::chrono::system_clock::now().time_since_epoch().count()) {}

        double footprint(); // method for calculating the footprint of the rectangles (f)

        int n_of_rects(); // number of rectangles (so length of the vector m_recs)

        // averages for x and y, this comes in handy later when we want to draw the rectangles, since 
        // we can move them to the original centre again (without these they seem to travel to another direction)
        double average_x() const;
        double average_y() const;

        // prints the coordinates of all the rectangles according to the way described in the Rec-class
        void print_all(std::ostream& out) const;

        // checks whether a rectangle overlaps with any of the other rectangles saved in the class
        bool overlaps_with_none(Rec& rect); 

        // methods for adding rectangles in different ways
        void add_random_rectangle(double max_size_of_start, double max_size_of_rects);
        void add_rectangle(Rec rect);
        void add_rectangle_by_coords(double x_0, double y_0, double w, double h);

        // methods for moving a rectangle (at a given index)
        bool translation(int index_of_rect, int direction, double movement);
        bool swap(int index_of_rect1, int index_of_rect2);
        bool rotation(int index_of_rect);

};