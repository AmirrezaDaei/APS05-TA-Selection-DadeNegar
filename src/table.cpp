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

bool Table::hasRecordWithCondition(const string& field_type, const string& field_name, const string& value, const string& op) {
    for (const auto& record : records) {

        auto it = record->find(field_name);
        if (it == record->end())
            continue;

        const string& recordValueStr = it->second;

        if (field_type == "int") {
            int recordValue;
            int inputValue;
            recordValue = stoi(recordValueStr);
            inputValue = stoi(value);

            if (op == Operators::EQUAL) {
                if (recordValue == inputValue)
                    return true;
            }
            else if (op == Operators::NOT_EQUAL) {
                if (recordValue != inputValue) 
                    return true;
            }
            else if (op == Operators::LESS_THAN) {
                if (recordValue < inputValue) 
                    return true;
            }
            else {
                throw UnknownCommand();
            }
        }

        else if (field_type == "string") {
            if (op == Operators::EQUAL) {
                if (recordValueStr == value) 
                    return true;
            }
            else if (op == Operators::NOT_EQUAL) {
                if (recordValueStr != value) 
                    return true;
            }
            else if (op == Operators::LESS_THAN) {
                if (recordValueStr < value) 
                    return true;
            }
            else {
                throw UnknownCommand();
            }
        }

        else {
            throw UnknownCommand();
        }
    }

    return false;
}

void Table::update(const vector<string>& where_data, const vector<string>& set_data) {
    string field_name = set_data[0];
    string field_val = set_data[1];
    string lhs = where_data[0];
    string rhs = where_data[2];
    string op = where_data[1];

    auto it = std::find_if(fields.begin(), fields.end(), [&](const shared_ptr<FieldSchema>& field) {
            return field->name == field_name;
        }
    );
    string field_type = (*it)->type;

    for(auto& record : records) {
        if(hasRecordWithCondition(field_type, lhs, rhs, op)) {
            record->at(field_name) = field_val;
        }
    }
    printValues(); //test
}

vector<vector<string>> Table::search(const vector<string>& from_data, const vector<string>& where_data) {
    vector<vector<string>> data;
    string lhs = where_data[0];
    string rhs = where_data[2];
    string op = where_data[1];
    auto it = std::find_if(fields.begin(), fields.end(), [&](const shared_ptr<FieldSchema>& field) {
            return field->name == lhs;
        }
    );
    string field_type = (*it)->type;
    cout << "field_type: " << field_type << endl;
    for(const auto& record : records) {
        if(hasRecordWithCondition(field_type, lhs, rhs, op)) {
            vector<string> row;
            for (const auto& request : from_data) {
                try {
                    row.push_back(record->at(request));
                }
                catch (const out_of_range&) {
                    continue;
                }
            }
            data.push_back(row);
        }
    }
    if(data.empty())
        throw RecordMismatchException();
    return data;
}