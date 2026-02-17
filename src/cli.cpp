#include "cli.hpp"

void CliHandler::run() {
    string input;
    while(getline(cin, input)) {
        try {
            istringstream iss(input);
            string starter = getStarter(iss);
            if(starter == PromptKeywords::Starters::CREATE_NORMAL_TABLE_STARTER)
                handleCreateNormalTable(iss);
            else if(starter == PromptKeywords::Starters::CREATE_ENHANCED_TABLE_STARTER)
                ;// handleCreateEnhancedTable(iss);
            else if(starter == PromptKeywords::Starters::DROP_TABLE_STARTER)
                ;// handleDropTable(iss);
            else if(starter == PromptKeywords::Starters::INSERT_TO_TABLE_STARTER)
                ;// handleInsertToTable(iss);
            else if(starter == PromptKeywords::Starters::UPDATE_TABLE_STARTER)
                ;// handleUpdateTable(iss);
            else if(starter == PromptKeywords::Starters::SEARCH_IN_TABLE_STARTER)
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
    getline(iss, starter, Parse::WORD_DELIMITER);
    return starter;
}

void CliHandler::handleCreateNormalTable(istringstream& iss) {
    string table_name, data;
    vector<string> tokens;
    vector<vector<string>> table_data;

    getline(iss, table_name, Parse::WORD_DELIMITER);
    getline(iss, data);
    tokens = Parse::split(data, Parse::FIELD_DELIMITER);
    for(auto& str : tokens) 
        table_data.push_back(Parse::split(str, Parse::WORD_DELIMITER));

    // data_base->createNormalTable(table_name, table_data);
}