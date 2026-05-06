#include <iostream>
#include <fstream>
#include <vector>
#include <set>
#include <string>

// load csv file
std::vector<std::string> loadCodons(const std::string &filename)
{
    std::vector<std::string> codons;
    std::ifstream file(filename);

    if (!file)
    {
        std::cerr << "Error opening file: " << filename << std::endl;
        return codons;
    }

    std::string line;
    while (getline(file, line))
    {
        if (!line.empty())
        {
            codons.push_back(line);
        }
    }

    return codons;
}

int main()
{
    // Test set
    std::set<std::string> baseline = {
        "ALA", "ARG", "ASN", "ASP", "CYS",
        "GLN", "GLU", "GLY", "HIS", "ILE",
        "LEU", "LYS", "MET", "PHE", "PRO",
        "SER", "THR", "TRP", "TYR", "VAL"};

    // load input codons
    std::vector<std::string> inputCodons = loadCodons("Lab03r.csv");

    if (inputCodons.empty())
    {
        std::cerr << "No data loaded.\n";
        return 1;
    }

    std::cout << "=== Mutation Report ===\n";

    int mutationCount = 0;

    // check each codon
    for (const auto &codon : inputCodons)
    {
        if (baseline.find(codon) == baseline.end())
        {
            std::cout << "Mutation found: " << codon << std::endl;
            mutationCount++;
        }
    }

    std::cout << "\nTotal codons checked: " << inputCodons.size() << std::endl;
    std::cout << "Total mutations found: " << mutationCount << std::endl;

    return 0;
}