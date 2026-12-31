#ifndef CLI_HPP
#define CLI_HPP

#include "manual.hpp"
#include "error.hpp"
#include "DadeNegar.hpp"

class CliHandler {
    private:
        shared_ptr<DadeNegar> data_base;

        string getStarter(istringstream& iss);
        void handleCreateNormalTable(istringstream& iss);
        void handleCreateEnhancedTable(istringstream& iss);
        void handleDropTable(istringstream& iss);
        void handleInsertToTable(istringstream& iss);
        void handleUpdateTable(istringstream& iss); 
        void handleSearchInTable(istringstream& iss);
        vector<vector<string>> gatherTableData(istringstream& iss, const char& delimiter1, const char& delimiter2);
        void printResult(const vector<vector<string>>& result);

    public:
        CliHandler();
        void run();
};

#endif