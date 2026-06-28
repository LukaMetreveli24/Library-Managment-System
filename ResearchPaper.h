#ifndef RESEARCH_PAPER_H
#define RESEARCH_PAPER_H

#include "LibraryItem.h"

#include <fstream>
#include <string>

// research paper - fee 0.20 GEL/day, needs a DOI
class ResearchPaper : public LibraryItem {
private:
    std::string journal;
    std::string doi;

public:
    ResearchPaper(int id, const std::string& title, const std::string& author, int year,
                  const std::string& journal, const std::string& doi);

    static bool isValidDoi(const std::string& doi);

    void display() const override;
    std::string getType() const override;
    void saveToFile(std::ofstream& out) const override;
    double calculateLateFee(int overdueDays) const override;
};

#endif
