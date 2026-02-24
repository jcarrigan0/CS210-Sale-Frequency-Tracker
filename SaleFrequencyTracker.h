#pragma once
#include <string>
#include <map>

class SaleFrequencyTracker {
public:
	bool LoadFile(const std::string& filename);

	int GetFrequency(const std::string& item) const;

	void PrintNumericFrequency() const; // Option 2

	void PrintHistogram() const; // Option 3

	bool WriteFrequencyFile(const std::string& outFile) const;

private:
	std::map<std::string, int> freq;
};