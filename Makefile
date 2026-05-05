all:
	g++ main.cpp -o viewer `pkg-config --cflags --libs opencv4`
