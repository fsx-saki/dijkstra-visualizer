#pragma once

#include "Graph.h"
#include <SFML/Graphics.hpp>
#include <queue>
#include <vector>
#include <functional>

class DijkstraVisualizer {
private:
    Graph graph;
    Node* startNode;
    Node* endNode;
    
    bool algorithmRunning;
    bool algorithmCompleted;
    bool stepByStep;
    
    std::vector<Node*> path;
    std::priority_queue<Node*, std::vector<Node*>, 
                       std::function<bool(Node*, Node*)>> pq;
    
    sf::RenderWindow window;
    sf::Font font;
    bool fontLoaded;
    
    void initializeWindow();
    void handleEvents();
    void update();
    void render();
    
    void runAlgorithmStep();
    void reconstructPath();
    void resetAlgorithm();
    void createExampleGraph();
    
public:
    DijkstraVisualizer();
    void run();
};
