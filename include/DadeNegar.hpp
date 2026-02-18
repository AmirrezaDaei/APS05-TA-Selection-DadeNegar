#ifndef DADENEGAR_HPP
#define DADENEGAR_HPP

#include "manual.hpp"
#include "error.hpp"
#include "table.hpp"

class DadeNegar {
    private:
        map<string, shared_ptr<Table>> tables;
    public:
        DadeNegar() = default;
        void createNormalTable(const string& table_name,const vector<vector<string>>& table_data);
        void createEnhancedTable(const string& table_name,const vector<vector<string>>& table_data);
        void dropTable(const string& table_name);
        void insertToTable(const string& table_name, const vector<vector<string>>& table_data);
        void updateTable(const string& table_name, const vector<string>& where_data, const vector<string>& set_data);
        vector<vector<string>> searchInTable(const string& table_name, const vector<string>& from_data, const vector<string>& where_data);
};

#endif