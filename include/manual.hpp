#ifndef MANUAL_HPP
#define MANUAL_HPP

#include <iostream>
#include <vector>
#include <memory>
#include <stdexcept>
using namespace std;

#define wall cout << "------------------------------------------" << endl

namespace command_starters {
    constexpr char CREATE_NORMAL_TABLE_STARTER[] = "create_table";
    constexpr char CREATE_ENHANCED_TABLE_STARTER[] = "create_enhanced_table";
    constexpr char DROP_TABLE_STARTER[] = "drop_table";
    constexpr char INSERT_TO_TABLE_STARTER[] = "insert";
    constexpr char UPDATE_TABLE_STARTER[] = "update";
    constexpr char SEARCH_IN_TABLE_STARTER[] = "select";
}

namespace responses {

    namespace errors {
        constexpr char DUPLICATE_TABLE_NAME_ERR[] = "Error: A table with this name already exists\n";
        constexpr char DUPLICATE_FIELD_NAME_ERR[] = "Error: Duplicate field name in table definition\n";
        inline string TABLE_DOES_NOT_EXISTS_ERR(const string& table_name) {return "Error: Table " + table_name + " does not exist\n";}
        constexpr char MISSING_REQ_FIELD_VAL_ERR[] = "Error: Missing value for required field\n";
        constexpr char DUPLICATE_REQ_FIELD_VAL_ERR[] = "Error: Duplicate value for required field\n";
        constexpr char RECORD_MISMATCH_ERR[] = "Error: No matching records found\n";
    }
    
    namespace successes {
        inline string TABLE_CREATED(const string& table_name) {return "Success: Table " + table_name + " created successfully\n";}
        inline string TABLE_DELETED(const string& table_name) {return "Success: Table " + table_name + " deleted successfully\n";}
        constexpr char RECORD_INSERTED[] = "Success: Record inserted into table successfully\n";
        constexpr char RECORD_UPDATED[] = "Success: Record updated in table\n";
    }
}

#endif