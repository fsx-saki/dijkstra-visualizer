#include "DijkstraVisualizer.h"
#include <iostream>
#include <sstream>
#include <iomanip>

DijkstraVisualizer::DijkstraVisualizer() 
    : startNode(nullptr), endNode(nullptr),
      algorithmRunning(false), algorithmCompleted(false), 
      stepByStep(false), fontLoaded(false),
      pq([](Node* left, Node* right) { return left->distance > right->distance; }),
      window(sf::VideoMode(1000, 700), "Dijkstra Algorithm Visualizer") {
    
    initializeWindow();
    createExampleGraph();
}

void DijkstraVisualizer::initializeWindow() {
    window.setFramerateLimit(60);
    
    // 尝试加载字体
    std::vector<std::string> fontPaths = {
        "assets/arial.ttf",
        "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf"
    };
    
    for (const auto& path : fontPaths) {
        if (font.loadFromFile(path)) {
            fontLoaded = true;
            std::cout << "Loaded font: " << path << std::endl;
            break;
        }
    }
    
    if (!fontLoaded) {
        std::cout << "Using default SFML font" << std::endl;
    }
}

void DijkstraVisualizer::createExampleGraph() {
    // 添加节点
    graph.addNode(0, 200, 150);
    graph.addNode(1, 400, 100);
    graph.addNode(2, 300, 300);
    graph.addNode(3, 500, 250);
    graph.addNode(4, 600, 150);
    graph.addNode(5, 700, 350);
    graph.addNode(6, 150, 400);
    graph.addNode(7, 350, 450);
    
    // 添加边
    graph.addEdge(0, 1, 4, true);
    graph.addEdge(0, 2, 2, true);
    graph.addEdge(0, 6, 5, true);
    graph.addEdge(1, 2, 1, true);
    graph.addEdge(1, 3, 5, true);
    graph.addEdge(2, 3, 8, true);
    graph.addEdge(2, 6, 3, true);
    graph.addEdge(2, 7, 7, true);
    graph.addEdge(3, 4, 2, true);
    graph.addEdge(3, 5, 6, true);
    graph.addEdge(3, 7, 4, true);
    graph.addEdge(4, 5, 3, true);
    graph.addEdge(6, 7, 6, true);
    
    // 设置默认起点和终点
    startNode = graph.getNode(0);
    endNode = graph.getNode(5);
    
    if (startNode) {
        startNode->distance = 0;
        if (graph.isFontLoaded()) {
            startNode->updateVisuals(graph.getFont());
        }
    }
}

void DijkstraVisualizer::run() {
    while (window.isOpen()) {
        handleEvents();
        update();
        render();
    }
}

void DijkstraVisualizer::handleEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window.close();
        }
        else if (event.type == sf::Event::MouseButtonPressed) {
            sf::Vector2i mousePos = sf::Mouse::getPosition(window);
            
            // 检查是否点击在节点上
            for (auto node : graph.getNodes()) {
                float dx = mousePos.x - node->x;
                float dy = mousePos.y - node->y;
                float distanceSquared = dx * dx + dy * dy;
                
                if (distanceSquared <= 20 * 20) { // 点击在节点范围内
                    if (event.mouseButton.button == sf::Mouse::Left) {
                        std::cout << "左键点击节点 " << node->id << std::endl;
                        startNode = node;
                        resetAlgorithm();
                        break;
                    }
                    else if (event.mouseButton.button == sf::Mouse::Right) {
                        std::cout << "右键点击节点 " << node->id << std::endl;
                        endNode = node;
                        resetAlgorithm();
                        break;
                    }
                }
            }
        }
        else if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Space) {
                if (!algorithmRunning && !algorithmCompleted) {
                    algorithmRunning = true;
                    // 初始化优先队列
                    pq = std::priority_queue<Node*, std::vector<Node*>, 
                                           std::function<bool(Node*, Node*)>>(
                        [](Node* left, Node* right) { return left->distance > right->distance; });
                    
                    graph.reset();
                    if (startNode) {
                        startNode->distance = 0;
                        if (graph.isFontLoaded()) {
                            startNode->updateVisuals(graph.getFont());
                        }
                    }
                    if (startNode) pq.push(startNode);
                } else {
                    resetAlgorithm();
                }
            }
            else if (event.key.code == sf::Keyboard::S) {
                stepByStep = !stepByStep;
                std::cout << "逐步执行模式: " << (stepByStep ? "开启" : "关闭") << std::endl;
            }
            else if (event.key.code == sf::Keyboard::R) {
                resetAlgorithm();
                std::cout << "重置算法" << std::endl;
            }
        }
    }
}

void DijkstraVisualizer::update() {
    if (algorithmRunning && !stepByStep) {
        runAlgorithmStep();
    }
}

void DijkstraVisualizer::runAlgorithmStep() {
    if (pq.empty()) {
        algorithmRunning = false;
        return;
    }
    
    Node* current = pq.top();
    pq.pop();
    
    if (current->visited) {
        return;
    }
    
    current->visited = true;
    current->shape.setFillColor(sf::Color::Yellow);
    
    // 如果到达终点
    if (current == endNode) {
        algorithmRunning = false;
        algorithmCompleted = true;
        reconstructPath();
        return;
    }
    
    // 遍历邻居
    for (auto& neighbor : current->neighbors) {
        Node* next = neighbor.first;
        float weight = neighbor.second;
        
        float newDist = current->distance + weight;
        if (newDist < next->distance) {
            next->distance = newDist;
            next->previous = current;
            
            // 更新距离显示
            if (graph.isFontLoaded()) {
                std::stringstream ss;
                ss << std::fixed << std::setprecision(1) << newDist;
                next->distLabel.setString(ss.str());
            }
            
            pq.push(next);
            next->shape.setFillColor(sf::Color::Green);
        }
    }
    
    // 短暂延迟以便观察
    sf::sleep(sf::milliseconds(500));
}

void DijkstraVisualizer::reconstructPath() {
    if (!endNode) return;
    
    path.clear();
    Node* current = endNode;
    
    while (current) {
        path.push_back(current);
        current = current->previous;
    }
    std::reverse(path.begin(), path.end());
    
    // 标记路径上的节点
    for (auto node : path) {
        node->shape.setFillColor(sf::Color::Red);
    }
}

void DijkstraVisualizer::resetAlgorithm() {
    algorithmRunning = false;
    algorithmCompleted = false;
    path.clear();
    
    while (!pq.empty()) {
        pq.pop();
    }
    
    graph.reset();
    
    if (startNode) {
        startNode->distance = 0;
        if (graph.isFontLoaded()) {
            startNode->updateVisuals(graph.getFont());
        }
    }
}

void DijkstraVisualizer::render() {
    window.clear(sf::Color::White);
    
    // 绘制边
    for (auto node : graph.getNodes()) {
        for (auto& neighbor : node->neighbors) {
            sf::Vertex line[] = {
                sf::Vertex(sf::Vector2f(node->x, node->y)),
                sf::Vertex(sf::Vector2f(neighbor.first->x, neighbor.first->y))
            };
            
            // 检查是否在最短路径上
            bool isOnPath = false;
            if (algorithmCompleted) {
                for (size_t i = 0; i < path.size() - 1; i++) {
                    if ((path[i] == node && path[i+1] == neighbor.first) ||
                        (path[i] == neighbor.first && path[i+1] == node)) {
                        isOnPath = true;
                        break;
                    }
                }
            }
            
            line[0].color = isOnPath ? sf::Color::Red : sf::Color::Black;
            line[1].color = isOnPath ? sf::Color::Red : sf::Color::Black;
            line[0].color.a = 150;
            line[1].color.a = 150;
            
            window.draw(line, 2, sf::Lines);
            
            // 绘制权重
            if (fontLoaded) {
                float midX = (node->x + neighbor.first->x) / 2;
                float midY = (node->y + neighbor.first->y) / 2;
                
                sf::Text weightText;
                weightText.setFont(font);
                weightText.setString(std::to_string(static_cast<int>(neighbor.second)));
                weightText.setCharacterSize(12);
                weightText.setFillColor(sf::Color::Blue);
                weightText.setPosition(midX, midY);
                
                window.draw(weightText);
            }
        }
    }
    
    // 绘制节点
    for (auto node : graph.getNodes()) {
        window.draw(node->shape);
        if (fontLoaded) {
            window.draw(node->label);
            window.draw(node->distLabel);
        }
    }
    
    // 绘制状态文本
    if (fontLoaded) {
        sf::Text statusText;
        statusText.setFont(font);
        statusText.setCharacterSize(16);
        statusText.setFillColor(sf::Color::Black);
        statusText.setPosition(10, 10);
        
        std::string status;
        if (algorithmRunning) {
            status = "Algorithm running... (Press R to reset)";
        } else if (algorithmCompleted) {
            std::stringstream ss;
            ss << "Shortest path length: " << std::fixed << std::setprecision(1) << endNode->distance;
            ss << " (Press SPACE to restart)";
            status = ss.str();
        } else {
            status = "Left click: start node, Right click: end node, SPACE: start, R: reset";
        }
        
        statusText.setString(status);
        window.draw(statusText);
    }
    
    window.display();
}
