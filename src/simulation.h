#include "rec.h"
#include <vector>

class Simulation{
    public:
        std::vector<Rec> m_recs {};
        double footprint();
        void print_all() const;
        bool overlaps_with_none(Rec rect);
        void add_random_rectangle(double max_size);
        void add_rectangle(Rec rect);
        void add_rectangle_by_coords(double x_0, double y_0, double w, double h);
        bool move_random(double max_vertical_movement);
};