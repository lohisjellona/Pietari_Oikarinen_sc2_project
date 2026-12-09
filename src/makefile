all: project

rec.o : rec.cpp
	g++ rec.cpp -c

project.o : project.cpp rec.o
	g++ project.cpp -c

project : project.o rec.o
	g++ project.o rec.o -o project

clean:
	rm -f ./*.o
	rm -f project