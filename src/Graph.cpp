#include "Graph.h"
#include <iostream>
#include <sstream>
#include <iomanip>

Node::Node(int id, float x, float y) : id(id), x(x), y(y), 
                                      distance(std::numeric_limits<float>::max()), 
                                      visited(false), previous(nullptr) {
    shape.setRadius(20);
    shape.setFillColor(sf::Color::White);
    shape.setOutlineThickness(2);
    shape.setOutlineColor(sf::Color::Black);
    setPosition(x, y);
}

void Node::setPosition(float x, float y) {
    this->x = x;
    this->y = y;
    shape.setPosition(x - 20, y - 20);
    label.setPosition(x - 8, y - 8);
    distLabel.setPosition(x - 5, y + 25);
}

void Node::updateVisuals(const sf::Font& font) {
    // 设置节点标签
    label.setFont(font);
    label.setString(std::to_string(id));
    label.setCharacterSize(16);
    label.setFillColor(sf::Color::Black);
    
    // 设置距离标签
    distLabel.setFont(font);
    if (distance == std::numeric_limits<float>::max()) {
        distLabel.setString("∞");
    } else {
        std::stringstream ss;
        ss << std::fixed << std::setprecision(1) << distance;
        distLabel.setString(ss.str());
    }
    distLabel.setCharacterSize(12);
    distLabel.setFillColor(sf::Color::Blue);
    
    setPosition(x, y);
}

Graph::Graph() : fontLoaded(false) {
    loadFont();
}

bool Graph::loadFont(const std::string& fontPath) {
    // 尝试加载指定字体
    if (!fontPath.empty() && font.loadFromFile(fontPath)) {
        fontLoaded = true;
        return true;
    }
    
    // 尝试常见字体路径
    std::vector<std::string> fontPaths = {
        "assets/arial.ttf",
        "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"
    };
    
    for (const auto& path : fontPaths) {
        if (font.loadFromFile(path)) {
            fontLoaded = true;
            std::cout << "Loaded font: " << path << std::endl;
            return true;
        }
    }
    
    std::cout << "Warning: Could not load font file, using default SFML font" << std::endl;
    fontLoaded = false;
    return false;
}

Node* Graph::addNode(int id, float x, float y) {
    // 检查ID是否已存在
    for (const auto& node : nodes) {
        if (node->id == id) {
            return nullptr;
        }
    }
    
    auto newNode = std::make_unique<Node>(id, x, y);
    if (fontLoaded) {
        newNode->updateVisuals(font);
    }
    nodes.push_back(std::move(newNode));
    return nodes.back().get();
}

void Graph::addEdge(int fromId, int toId, float weight, bool bidirectional) {
    Node* from = getNode(fromId);
    Node* to = getNode(toId);
    
    if (from && to) {
        from->neighbors.push_back({to, weight});
        if (bidirectional) {
            to->neighbors.push_back({from, weight});
        }
    }
}

Node* Graph::getNode(int id) {
    for (const auto& node : nodes) {
        if (node->id == id) {
            return node.get();
        }
    }
    return nullptr;
}

std::vector<Node*> Graph::getNodes() const {
    std::vector<Node*> result;
    for (const auto& node : nodes) {
        result.push_back(node.get());
    }
    return result;
}

void Graph::reset() {
    for (auto& node : nodes) {
        node->distance = std::numeric_limits<float>::max();
        node->visited = false;
        node->previous = nullptr;
        node->shape.setFillColor(sf::Color::White);
        if (fontLoaded) {
            node->updateVisuals(font);
        }
    }
}

void Graph::clear() {
    nodes.clear();
}
