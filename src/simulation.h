#include "rec.h"
#include <vector>
#include <chrono>
#include <random>

class Simulation{
    public:
        std::vector<Rec> m_recs {};
        std::mt19937 generator;
        Simulation(): generator(std::chrono::system_clock::now().time_since_epoch().count()) {}
        double footprint();
        int n_of_rects();
        void print_all() const;
        bool overlaps_with_none(Rec& rect);
        void add_random_rectangle(double max_size_of_start, double max_size_of_rects);
        void add_rectangle(Rec rect);
        void add_rectangle_by_coords(double x_0, double y_0, double w, double h);
        bool translation(int index_of_rect, int direction, double movement);
        bool swap(int index_of_rect1, int index_of_rect2);
        bool rotation(int index_of_rect);
};