all: project

rec.o : rec.cpp
	g++ rec.cpp -c

simulation.o : simulation.cpp rec.o
	g++ simulation.cpp -c

project.o : project.cpp rec.o simulation.o
	g++ project.cpp -c

project : project.o rec.o
	g++ project.o rec.o simulation.o -o project

clean:
	rm -f ./*.o
	rm -f project