#include "table.hpp"

Table::Table(const string& table_name,const vector<vector<string>>& table_data) {
    name = table_name;
    set<string> seen_field_names;
    for(const auto& field_data : table_data) {
        if (seen_field_names.count(field_data[0]))
            throw(DuplicateFieldNameException());

        seen_field_names.insert(field_data[0]);

        shared_ptr<FieldSchema> field = make_shared<FieldSchema>();
        field->name = field_data[0];
        field->type = field_data[1];
        if(field_data[2] == FieldType::OPTIONAL)
            field->required = false;
        else if (field_data[2] == FieldType::REQUIRED)
            field->required = true;
        else
            throw(UnknownCommand());
        
        fields.push_back(field);
    }
}