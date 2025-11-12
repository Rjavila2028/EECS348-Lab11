all: lab11

lab11: lab11.cpp
	g++ -o lab11 lab11.cpp

clean:
	rm -f lab11
