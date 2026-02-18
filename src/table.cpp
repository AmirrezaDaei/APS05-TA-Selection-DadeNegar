#include "table.hpp"

Table::Table(const string& table_name,const vector<vector<string>>& table_data) {
    name = table_name;
    set<string> seen_field_names;
    for(const auto& field_data : table_data) {
        if (seen_field_names.count(field_data[0]))
            throw DuplicateFieldNameException();
        seen_field_names.insert(field_data[0]);

        shared_ptr<FieldSchema> field = make_shared<FieldSchema>(field_data[0], field_data[1], field_data[2]);
        fields.push_back(field);
    }
}

EnhancedTable::EnhancedTable(const string& table_name,const vector<vector<string>>& table_data) : Table(table_name, table_data) {
    int required_count = count_if(
        fields.begin(), fields.end(), [](const shared_ptr<FieldSchema>& field) { return field->required; }
    );

    if (required_count > MAX_REQ_FIELD_IN_ENHANCED_TABLE)
        throw MoreThanOneRequiredField(); // Note: I assumed that you could give more than one required field in enhanced table
} 