#include "DijkstraVisualizer.h"
#include <iostream>
int main(){
    try {
        DijkstraVisualizer visualizer;
        visualizer.run();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}