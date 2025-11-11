#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <memory>
#include <limits>

struct Node {
    int id;
    float x, y;
    float distance;
    bool visited;
    Node* previous;
    std::vector<std::pair<Node*, float>> neighbors;
    
    sf::CircleShape shape;
    sf::Text label;
    sf::Text distLabel;
    
    Node(int id, float x, float y);
    void setPosition(float x, float y);
    void updateVisuals(const sf::Font& font);
};

class Graph {
private:
    std::vector<std::unique_ptr<Node>> nodes;
    sf::Font font;
    bool fontLoaded;
    
public:
    Graph();
    bool loadFont(const std::string& fontPath = "");
    
    Node* addNode(int id, float x, float y);
    void addEdge(int fromId, int toId, float weight, bool bidirectional = false);
    Node* getNode(int id);
    std::vector<Node*> getNodes() const;
    
    void reset();
    void clear();
    
    bool isFontLoaded() const { return fontLoaded; }
    const sf::Font& getFont() const { return font; }
};
