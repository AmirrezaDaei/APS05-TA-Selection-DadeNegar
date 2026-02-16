#include "cli.hpp"

void CliHandler::run() {
    string input;
    while(getline(cin, input)) {
        try {
            istringstream iss(input);
            string starter = getStarter(iss);
            if(starter == Starters::CREATE_NORMAL_TABLE_STARTER)
                ;// handleCreateNormalTable(iss);
            else if(starter == Starters::CREATE_ENHANCED_TABLE_STARTER)
                ;// handleCreateEnhancedTable(iss);
            else if(starter == Starters::DROP_TABLE_STARTER)
                ;// handleDropTable(iss);
            else if(starter == Starters::INSERT_TO_TABLE_STARTER)
                ;// handleInsertToTable(iss);
            else if(starter == Starters::UPDATE_TABLE_STARTER)
                ;// handleUpdateTable(iss);
            else if(starter == Starters::SEARCH_IN_TABLE_STARTER)
                ;// handleSearchInTable(iss);
            else
                throw(UnknownCommand());
        }
        catch(const AppException& ex) {
            cin.clear();
            cerr << ex.what() << endl;
        }
    }
}

string CliHandler::getStarter(istringstream& iss) {
    string starter;
    iss >> starter;
    return starter;
}