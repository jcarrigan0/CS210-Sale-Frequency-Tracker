#include "SaleFrequencyTracker.h"
#include <fstream>
#include <iostream>

bool SaleFrequencyTracker::LoadFile(const std::string& filename) { // Loads the input file
    std::ifstream in(filename);
    if (!in.is_open()) {
        std::cout << "Unable to open input file: " << filename << "\n";
        return false;
    }
    freq.clear();

    std::string item;
    while (in >> item) {
        if (freq.count(item) == 1) { // If item exists, increment
            freq.at(item)++;
        }
        else {
            freq.emplace(item, 1); // If item doesn't exist, add item
        }
    }
    return true;
}

bool SaleFrequencyTracker::WriteFrequencyFile(const std::string& outFile) const { // Creates output file
    std::ofstream out(outFile);
    if (!out.is_open()) { // Output file open validation
        std::cout << "Unable to create output file: " << outFile << "\n";
        return false;
    }

    std::map<std::string, int>::const_iterator it; // Output file writing
    for (it = freq.begin(); it != freq.end(); ++it) {
        out << it->first << " " << it->second << "\n";
    }

    return true;
}

int SaleFrequencyTracker::GetFrequency(const std::string& item) const { // Get single item frequency
    if (freq.count(item) == 1) {
        return freq.at(item);
    }
    return 0;
}
void SaleFrequencyTracker::PrintNumericFrequency() const { // Prints numeric item count
    std::map<std::string, int>::const_iterator it;

    for (it = freq.begin(); it != freq.end(); ++it) {
        std::cout << it->first << " " << it->second << "\n";
    }
}

void SaleFrequencyTracker::PrintHistogram() const { // Prints histogram
    std::map<std::string, int>::const_iterator it;

    for (it = freq.begin(); it != freq.end(); ++it) {
        std::cout << it->first << " ";
        for (int i = 0; i < it->second; ++i) {
            std::cout << "*";
        }
        std::cout << "\n";
    }
}