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
        void CreateNormalTable(const string& table_name,const vector<vector<string>>& table_data);
        void CreateEnhancedTable(const string& table_name,const vector<vector<string>>& table_data);

};

#endif