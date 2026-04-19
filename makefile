all: run

run: main.o DiskScheduler.o
	g++ main.o DiskScheduler.o -o program
	./program

main.o: main.cpp DiskScheduler.h
	g++ -c main.cpp

DiskScheduler.o: DiskScheduler.cpp DiskScheduler.h
	g++ -c DiskScheduler.cpp

clean:
	rm -f *.o program