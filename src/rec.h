#include <string>

class Rec{
    public:
        double m_x_0 {};
        double m_y_0 {};
        double m_w {};
        double m_h {};

        Rec(double x_0, double y_0, double w, double h);
        double max_x() const;
        double max_y() const;
        double min_x() const;
        double min_y() const;
        void print() const;
        void rotate();
        void move(std::string direction, double amount);
        void swap(Rec& other);
        bool is_not_overlapping(Rec& other);
};