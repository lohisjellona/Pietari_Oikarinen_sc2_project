Created by Pietari Oikarinen for the final project for the 
course Scientific Computing II, in December 2026

This folder contains the header files, their implementation files, the main program 
and, Python program to plot the initial configuration and the final configuration
of the rectangles and the Python program to plot the evolution of the foorprint
as a function of the iteration step. 

To run the program, you may use the makefile provided by just writing 'make' and 
then './project' to test with default parameters or './project ../run/input.dat' 
if you want to give custom parameters into the file input.dat in the '/run/'-directory. 

You can also run the program manually by writing:

g++ rec.cpp -c
g++ simulation.cpp -c
g++ project.cpp -c
g++ project.o rec.o simulation.o -o project
./project

Last command may be again replaced by './project ../run/input.dat' to use custom parameters.