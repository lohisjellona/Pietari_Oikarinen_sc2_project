// this is the class that will allow to create rectangles, check a rectangles coordinates, print the coordinates 
// or move the rectangles according to the way described in the project instructions, it also allow checking whether
// a rectangle is overlapping with another one 

class Rec{
    public:
        // the coordinates for the rectangle
        double m_x_0 {}; // leftmost x-coordinate
        double m_y_0 {}; // topmost y-coordinate
        double m_w {}; // width
        double m_h {}; // height

        Rec(double x_0, double y_0, double w, double h); // constructor for the class

        // the below max and min methods return the maximum and minimums for each coordinate
        // in the normal cartesian coordinates (not in the weird programming coordinates with (0,0) being the top left corner)
        double max_x() const;
        double max_y() const;
        double min_x() const;
        double min_y() const;
    
        void print() const; // prints top left coordinates, width and height

        // below methods for moving the rectangles
        void rotate(); 
        void move_vertical(int direction, double amount);
        void swap(Rec& other); // pass-by-reference since we need the other rectangle (also a class Rec object)

        // method for checking whether the rectangle overlaps with another rectangle
        bool is_not_overlapping(Rec& other); // also pass-by-reference
};