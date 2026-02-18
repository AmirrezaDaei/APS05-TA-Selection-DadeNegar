#include "table.hpp"

Table::Table(const string& table_name,const vector<vector<string>>& table_data) {
    name = table_name;
    set<string> seen_field_names;
    for(const auto& field_data : table_data) {
        if(seen_field_names.count(field_data[0]))
            throw DuplicateFieldNameException();
        seen_field_names.insert(field_data[0]);

        shared_ptr<FieldSchema> field = make_shared<FieldSchema>(field_data[0], field_data[1], field_data[2]);
        fields.push_back(field);
    }
    printFields(); //test
}

EnhancedTable::EnhancedTable(const string& table_name,const vector<vector<string>>& table_data) : Table(table_name, table_data) {
    int required_count = count_if(
        fields.begin(), fields.end(), [](const shared_ptr<FieldSchema>& field) { return field->required; }
    );

    if(required_count != REQ_FIELDS_COUNT_IN_ENHANCED_TABLE)
        throw OneRequiredFieldNeededException(); // Note: I assumed that you can give exactly one required fields in enhanced table definition
} 

void Table::insertData(const vector<vector<string>>& data) {
    // cout << "=====Table=====" << endl;
    auto record = make_shared<Record>();
    for(const auto& pair : data) {
        const string& field_name = pair[0];
        const string& value = pair[1];
        auto fieldIt = find_if(fields.begin(), fields.end(), [&](const shared_ptr<FieldSchema>& field) {
                return field->name == field_name;
            }
        );

        if((*fieldIt)->required && value.empty()) 
            throw MissingRequiredFieldValueException();

        (*record)[field_name] = value;
    }

    for(const auto& field : fields) {
        if(field->required && record->find(field->name) == record->end())
            throw MissingRequiredFieldValueException();
    }
    records.push_back(record);
    printValues(); //test
}

void EnhancedTable::insertData(const vector<vector<string>>& data) {
    // cout << "=====EnhancedTable=====" << endl;
    auto record = make_shared<Record>();
    for(const auto& pair : data) {
        const string& field_name = pair[0];
        const string& value = pair[1];
        auto fieldIt = find_if(fields.begin(), fields.end(), [&](const shared_ptr<FieldSchema>& field) {
                return field->name == field_name;
            }
        );
        if((*fieldIt)->required) {
            for(const auto& record : records) {
                if(value == record->at(field_name))
                    throw DuplicateRequiredFieldValueException();
            }
            if(value.empty())
                throw MissingRequiredFieldValueException();
        }

        (*record)[field_name] = value;
    }

    for(const auto& field : fields) {
        if(field->required && record->find(field->name) == record->end())
            throw MissingRequiredFieldValueException();
    }
    records.push_back(record);
    printValues(); //test
}
