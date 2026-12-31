#include "cli.hpp"

CliHandler::CliHandler() {
    data_base = make_shared<DadeNegar>();
}

void CliHandler::run() {
    string input;
    while(getline(cin, input)) {
        try {
            istringstream iss(input);
            string starter = getStarter(iss);
            if(starter == PromptKeywords::Starters::CREATE_NORMAL_TABLE_STARTER)
                handleCreateNormalTable(iss);
            else if(starter == PromptKeywords::Starters::CREATE_ENHANCED_TABLE_STARTER)
                handleCreateEnhancedTable(iss);
            else if(starter == PromptKeywords::Starters::DROP_TABLE_STARTER)
                handleDropTable(iss);
            else if(starter == PromptKeywords::Starters::INSERT_TO_TABLE_STARTER)
                handleInsertToTable(iss);
            else if(starter == PromptKeywords::Starters::UPDATE_TABLE_STARTER)
                handleUpdateTable(iss);
            else if(starter == PromptKeywords::Starters::SEARCH_IN_TABLE_STARTER)
                handleSearchInTable(iss);
            else
                throw UnknownCommand();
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
    string table_name;
    vector<vector<string>> table_data;

    getline(iss, table_name, Parse::WORD_DELIMITER);
    table_data = gatherTableData(iss, Parse::FIELD_DELIMITER, Parse::WORD_DELIMITER);

    data_base->createNormalTable(table_name, table_data);
    cout << Responses::Successes::TABLE_CREATED_MSG(table_name) << endl;
} 

void CliHandler::handleCreateEnhancedTable(istringstream& iss){
    string table_name;
    vector<vector<string>> table_data;

    getline(iss, table_name, Parse::WORD_DELIMITER);
    table_data = gatherTableData(iss, Parse::FIELD_DELIMITER, Parse::WORD_DELIMITER);

    data_base->createEnhancedTable(table_name, table_data);
    cout << Responses::Successes::TABLE_CREATED_MSG(table_name) << endl;
}

vector<vector<string>> CliHandler::gatherTableData(istringstream& iss, const char& delimiter1, const char& delimiter2) {
    string data;
    vector<string> tokens;
    vector<vector<string>> table_data;

    getline(iss, data);
    tokens = Parse::split(data, delimiter1);
    for(auto& str : tokens) 
        table_data.push_back(Parse::split(str, delimiter2));
    
    return table_data;
}

void CliHandler::handleDropTable(istringstream& iss) {
    string table_name;
    getline(iss, table_name);

    data_base->dropTable(table_name);
    cout << Responses::Successes::TABLE_DELETED_MSG(table_name) << endl;
}

void CliHandler::handleInsertToTable(istringstream& iss) {
    string table_name, prompt_keyword;
    vector<vector<string>> table_data;
    getline(iss, prompt_keyword, Parse::WORD_DELIMITER);

    if(prompt_keyword != PromptKeywords::Clauses::INTO) 
        throw UnknownCommand();

    getline(iss, table_name, Parse::WORD_DELIMITER);
    table_data = gatherTableData(iss, Parse::FIELD_DELIMITER, Parse::VALUE_DELIMITER);

    data_base->insertToTable(table_name, table_data);
    cout << Responses::Successes::RECORD_INSERTED_MSG << endl;
}

void CliHandler::handleUpdateTable(istringstream& iss) {
    string table_name, prompt_keyword;
    vector<string> where_data, set_data;
    getline(iss, table_name, Parse::WORD_DELIMITER);

    getline(iss, prompt_keyword, Parse::WORD_DELIMITER);
    if(prompt_keyword != PromptKeywords::Clauses::WHERE) 
        throw UnknownCommand();

    for(int i = 0; i < WHERE_TOKEN_COUNT; i++) {
        string token;
        getline(iss, token, Parse::WORD_DELIMITER);
        where_data.push_back(token);
    }

    getline(iss, prompt_keyword, Parse::WORD_DELIMITER);
    if(prompt_keyword != PromptKeywords::Clauses::SET) 
        throw UnknownCommand();

    for(int i = 0; i < SET_TOKEN_COUNT; i++) {
        string token;
        getline(iss, token, Parse::WORD_DELIMITER);
        set_data.push_back(token);
    }

    data_base->updateTable(table_name, where_data, set_data);
    cout << Responses::Successes::RECORD_UPDATED_MSG << endl;
}

void CliHandler::handleSearchInTable(istringstream& iss) {
    string table_name, prompt_keyword, from_str;
    vector<string> from_data, where_data;
    
    getline(iss, from_str, Parse::WORD_DELIMITER);
    from_data = Parse::split(from_str, Parse::FIELD_DELIMITER);

    getline(iss, prompt_keyword, Parse::WORD_DELIMITER);
    if(prompt_keyword != PromptKeywords::Clauses::FROM) 
        throw UnknownCommand();
    
    getline(iss, table_name, Parse::WORD_DELIMITER);
    
    getline(iss, prompt_keyword, Parse::WORD_DELIMITER);
    if(prompt_keyword != PromptKeywords::Clauses::WHERE) 
        throw UnknownCommand();

    for(int i = 0; i < WHERE_TOKEN_COUNT; i++) {
        string token;
        getline(iss, token, Parse::WORD_DELIMITER);
        where_data.push_back(token);
    }

    auto result = data_base->searchInTable(table_name, from_data, where_data);
    printResult(result);
}

void CliHandler::printResult(const vector<vector<string>>& result) {
    for(unsigned int i = 1; i <= result.size(); i++) {
        cout << i << ". " << result[i - 1][0];
        for(unsigned int j = 1; j < result[i - 1].size(); j++) {
            cout << " : " << result[i - 1][j];
        }
        cout << endl;
    }
}


// Note: I assumed you can give an unknown command