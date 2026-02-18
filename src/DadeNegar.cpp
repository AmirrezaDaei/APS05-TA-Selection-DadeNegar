#include "DadeNegar.hpp"

void DadeNegar::CreateNormalTable(const string& table_name,const vector<vector<string>>& table_data) {
    if(tables.count(table_name))
        throw DuplicateTableNameException();

    shared_ptr<Table> table = make_shared<Table>(table_name, table_data);
    tables.insert({table_name, table});
} 

void DadeNegar::CreateEnhancedTable(const string& table_name,const vector<vector<string>>& table_data) {
    if(tables.count(table_name))
        throw DuplicateTableNameException();

    shared_ptr<Table> table = make_shared<EnhancedTable>(table_name, table_data);
    tables.insert({table_name, table});
}
