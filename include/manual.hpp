#ifndef MANUAL_HPP
#define MANUAL_HPP

#include <iostream>
#include <vector>
#include <memory>
using namespace std;

#define wall cout << "------------------------------------------" << endl

namespace command_starter {
    constexpr char CREATE_NORMAL_TABLE_STARTER[] = "create_table";
    constexpr char CREATE_ENHANCED_TABLE_STARTER[] = "create_enhanced_table";
    constexpr char DROP_TABLE_STARTER[] = "drop_table";
    constexpr char INSERT_TO_TABLE_STARTER[] = "insert";
    constexpr char UPDATE_TABLE_STARTER[] = "update";
    constexpr char SEARCH_IN_TABLE_STARTER[] = "select";
}

#endif