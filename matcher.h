#ifndef MATCHER_H
#define MATCHER_H

#include <string>
#include <vector>

// This function calculates the distance and fills the DP table
std::vector<std::vector<int>> calculateDPTable(std::string s1, std::string s2);

// This function prints the visual alignment (the pipes and dashes)
void printAlignment(std::string s1, std::string s2, const std::vector<std::vector<int>>& dp);

#endif