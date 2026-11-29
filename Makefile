CXX      = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra

dslab: main.cpp ui.hpp linear_vis.hpp tree_vis.hpp graph_vis.hpp sort_vis.hpp bench_vis.hpp linear_structures.hpp trees.hpp graph_search.hpp sorting.hpp
	$(CXX) $(CXXFLAGS) -o dslab main.cpp

run: dslab
	./dslab

clean:
	rm -f dslab dslab.exe
