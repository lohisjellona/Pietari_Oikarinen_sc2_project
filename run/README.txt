Created by Pietari Oikarinen for the final project for the 
course Scientific Computing II, in December 2026

This folder contains input and output files. The program automatically 
writes the output into their respective files. The file output_f.dat 
contains the values for the foorprint as a function of the iteration
step i and also the value for the temperature c for each i. The file
output_rects.dat contains the given starting area for the rectangles
on the first lines and then the coordinates for each rectangle in 
the start position and in the final position. 

The file input.dat contains the values for running the program in the
following order 
1: Number of rectangles, 
2: maximum size for the rectangles,
3: Size of the starting square, 
4: starting value for temperature c, 
5: minimum value for temperature c (when will the program stop)
6: value for alpha (how much c decreases each step)
7: number of iterations per each c 

The output files now contain the example output with the default parameters
defined in ../src/project.cpp