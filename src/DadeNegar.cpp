#include "DadeNegar.hpp"

void DadeNegar::createNormalTable(const string& table_name,const vector<vector<string>>& table_data) {
    if(tables.count(table_name))
        throw DuplicateTableNameException();

    shared_ptr<Table> table = make_shared<Table>(table_name, table_data);
    tables.insert({table_name, table});
} 

void DadeNegar::createEnhancedTable(const string& table_name,const vector<vector<string>>& table_data) {
    if(tables.count(table_name))
        throw DuplicateTableNameException();

    shared_ptr<Table> table = make_shared<EnhancedTable>(table_name, table_data);
    tables.insert({table_name, table});
}

void DadeNegar::dropTable(const string& table_name) {
    auto it = tables.find(table_name);

    if(it == tables.end())
        throw TableDoesNotExistException(table_name);

    tables.erase(it);
}

void DadeNegar::insertToTable(const string& table_name, const vector<vector<string>>& table_data) {
    if(!tables.count(table_name))
        throw TableDoesNotExistException(table_name);
    
    auto table = tables.find(table_name)->second;
    (*table).insertData(table_data);
}

void DadeNegar::updateTable(const string& table_name, const vector<string>& where_data, const vector<string>& set_data) {
    if(!tables.count(table_name))
        throw TableDoesNotExistException(table_name);

    auto table = tables.find(table_name)->second;
    (*table).update(where_data, set_data);
}

vector<vector<string>> DadeNegar::searchInTable(const string& table_name, const vector<string>& from_data, const vector<string>& where_data) {
    if(!tables.count(table_name))
        throw TableDoesNotExistException(table_name);

    auto table = tables.find(table_name)->second;
    return (*table).search(from_data, where_data);
}
