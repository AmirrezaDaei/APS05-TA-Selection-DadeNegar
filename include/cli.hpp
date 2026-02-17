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

    public:
        CliHandler(shared_ptr<DadeNegar> data_base_) : data_base(data_base_) {}
        void run();
};

#endif