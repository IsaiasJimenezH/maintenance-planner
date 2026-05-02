//
// Created by Isaías Jiménez Herrera on 15/4/26.
//

#ifndef PROYECTO01_REPORTGENERATOR_H
#define PROYECTO01_REPORTGENERATOR_H
#include <vector>
#include <fstream>
#include <string>


class Equipment;

class ReportGenerator {
private:
	std::string reportFileName; 
public: 

    ReportGenerator(const std::string& filename);

    void generateDailyReport(int day,
							const std::vector<Equipment*>& attended,
							const std::vector<Equipment*>& pending,
							int backlog,
							const std::string& riskLevel );
};



#endif //PROYECTO01_REPORTGENERATOR_H