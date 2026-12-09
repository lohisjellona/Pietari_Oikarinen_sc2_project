#include "rec.h"
#include <vector>

class Simulation{
    public:
        std::vector<Rec> m_recs {};
        double footprint();
        void print_all() const;
        void add_random_rectangle(double max_size);
        void add_rectangle(Rec rect);
        bool add_rectangle_by_coords(double x_0, double y_0, double w, double h);
};