#ifndef MANUAL_HPP
#define MANUAL_HPP

#include <iostream>
#include <vector>
#include <memory>
#include <stdexcept>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <algorithm>
using namespace std;

#define wall cout << "------------------------------------------" << endl

const int WHERE_TOKEN_COUNT = 3;
const int SET_TOKEN_COUNT = 2;
const int REQ_FIELDS_COUNT_IN_ENHANCED_TABLE = 1;

namespace PromptKeywords {
    
    namespace Starters {
        const string CREATE_NORMAL_TABLE_STARTER = "create_table";
        const string CREATE_ENHANCED_TABLE_STARTER = "create_enhanced_table";
        const string DROP_TABLE_STARTER = "drop_table";
        const string INSERT_TO_TABLE_STARTER = "insert";
        const string UPDATE_TABLE_STARTER = "update";
        const string SEARCH_IN_TABLE_STARTER = "select";
    }

    namespace Clauses {
        const string INTO = "into";
        const string WHERE = "where";
        const string SET = "set";
        const string FROM = "from";
    }

}

namespace Responses {

    namespace Errors {
        inline string TABLE_DOES_NOT_EXISTS_ERR_MSG(const string& table_name) { return "Error: Table " + table_name + " does not exist"; }
        const string DUPLICATE_TABLE_NAME_ERR_MSG = "Error: A table with this name already exists";
        const string DUPLICATE_FIELD_NAME_ERR_MSG = "Error: Duplicate field name in table definition";
        const string MISSING_REQ_FIELD_VAL_ERR_MSG = "Error: Missing value for required field";
        const string DUPLICATE_REQ_FIELD_VAL_ERR_MSG = "Error: Duplicate value for required field";
        const string RECORD_MISMATCH_ERR_MSG = "Error: No matching records found";
        const string UNKNOWN_COMMAND_ERR_MSG = "Error: Unknown Command"; // optional
        const string ONE_REQ_FIELD_NEEDED_ERR_MSG = "Error: One required field needed in table definition"; // optioanl
    }
    
    namespace Successes {
        inline string TABLE_CREATED_MSG(const string& table_name) { return "Success: Table " + table_name + " created successfully"; }
        inline string TABLE_DELETED_MSG(const string& table_name) { return "Success: Table " + table_name + " deleted successfully"; }
        const string RECORD_INSERTED_MSG = "Success: Record inserted into table successfully";
        const string RECORD_UPDATED_MSG = "Success: Record updated in table";
    }

}

namespace Parse {
    vector<string> split(const string& input, const char& delimiter);
    const char FIELD_DELIMITER = ';';
    const char VALUE_DELIMITER = ':';
    const char WORD_DELIMITER = ' ';
}

namespace Operators {
    const string EQUAL = "=";
    const string NOT_EQUAL = "!=";
    const string LESS_THAN = "<";
}

#endif