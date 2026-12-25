#pragma once
#include <map>
#include <set>
#include "pipe.hpp"
#include "cstation.hpp"

struct Link {
    int idIn;
    int idOut;
};

int inputId(const std::map<int, Pipe>& pipes);
int inputId(const std::map<int, CompressStation>& stations);
void showObjects(const std::map<int, Pipe>& pipes, const std::map<int, CompressStation>& stations, const std::map<int, Link>& links);
std::set<int> findPipes(const std::map<int, Pipe>& pipes);
void findCS(const std::map<int, CompressStation>& stations);
void editPipes(std::map<int, Pipe>& pipes, std::map<int, Link>& links);
void saveFile(const std::map<int, Pipe>& pipes, const std::map<int, CompressStation>& stations, const std::map<int, Link>& links);
void loadFile(std::map<int, Pipe>& pipes, std::map<int, CompressStation>& stations, std::map<int, Link>& links, int& nextId);
bool removePipe(std::map<int, Pipe>& pipes, std::map<int, Link>& links, int id);
bool disconnectStation(std::map<int, Link>& links, int id);
void connect(std::map<int, Pipe>& pipes, const std::map<int, CompressStation>& stations, std::map<int, Link>& links, int& nextId);
void disconnect(std::map<int, Link>& links);
void topologicalSort(const std::map<int, CompressStation>& stations, const std::map<int, Link>& links);
void findShortestPath(const std::map<int, Pipe>& pipes, const std::map<int, CompressStation>& stations, const std::map<int, Link>& links);
void findMaxFlow(const std::map<int, Pipe>& pipes, const std::map<int, CompressStation>& stations, const std::map<int, Link>& links);
