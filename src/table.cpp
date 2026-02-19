#include "table.hpp"

Table::Table(const string& table_name, const vector<vector<string>>& table_data) {
    set<string> seen_field_names;
    for(const auto& field_data : table_data) {
        if(seen_field_names.count(field_data[0]))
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

    if(required_count != REQ_FIELDS_COUNT_IN_ENHANCED_TABLE)
        throw OneRequiredFieldNeededException(); // Note: I assumed that you can give exactly one required fields in enhanced table definition
} 

void Table::insertData(const vector<vector<string>>& data) {
    auto record = make_shared<Record>();
    for(const auto& pair : data) {
        const string& field_name = pair[0];
        const string& value = pair[1];
        auto fieldـit = find_if(fields.begin(), fields.end(), [&](const shared_ptr<FieldSchema>& field) {
                return field->name == field_name;
            }
        );

        if((*fieldـit)->required && value.empty()) 
            throw MissingRequiredFieldValueException();

        (*record)[field_name] = value;
    }

    for(const auto& field : fields) {
        if(field->required && record->find(field->name) == record->end())
            throw MissingRequiredFieldValueException();
    }
    records.push_back(record);
    printValues(); // test
}

void EnhancedTable::insertData(const vector<vector<string>>& data) {
    auto record = make_shared<Record>();
    for(const auto& pair : data) {
        const string& field_name = pair[0];
        const string& value = pair[1];
        auto fieldـit = find_if(fields.begin(), fields.end(), [&](const shared_ptr<FieldSchema>& field) {
                return field->name == field_name;
            }
        );
        if((*fieldـit)->required) {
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
    printValues(); // test
}

bool Table::doesRecordMatch(const shared_ptr<Record> record, const string& field_type, const string& field_name, const string& value, const string& op) {
    try {
        const string& recordValueStr = record->at(field_name);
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
    
        return false;
    }
    catch (const out_of_range&) {
        return false;
    }

}

void Table::update(const vector<string>& where_data, const vector<string>& set_data) {
    string field_name = set_data[0];
    string field_val = set_data[1];
    string lhs = where_data[0];
    string rhs = where_data[2];
    string op = where_data[1];

    auto it = find_if(fields.begin(), fields.end(), [&](const shared_ptr<FieldSchema>& field) {
            return field->name == field_name;
        }
    );
    string field_type = (*it)->type;

    for(auto& record : records) {
        if(doesRecordMatch(record ,field_type, lhs, rhs, op)) {
            (*record)[field_name] = field_val;
        }
    }
    printValues(); // test
}

vector<vector<string>> Table::search(const vector<string>& from_data, const vector<string>& where_data) {
    vector<vector<string>> data;
    string lhs = where_data[0];
    string rhs = where_data[2];
    string op = where_data[1];
    sortBy(lhs);
    auto it = find_if(fields.begin(), fields.end(), [&](const shared_ptr<FieldSchema>& field) {
            return field->name == lhs;
        }
    );
    string field_type = (*it)->type;
    for(const auto& record : records) {
        if(doesRecordMatch(record, field_type, lhs, rhs, op)) {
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

void EnhancedTable::sortBy(const string& field_name) {
    auto fieldـit = find_if(fields.begin(), fields.end(), [&](const shared_ptr<FieldSchema>& f) {
            return f->name == field_name;
        }
    );

    string field_type = (*fieldـit)->type;

    sort(records.begin(), records.end(), [&](const shared_ptr<Record>& a, const shared_ptr<Record>& b) {
            auto itA = a->find(field_name);
            auto itB = b->find(field_name);

            if (itA == a->end() && itB == b->end())
                return false;
            if (itA == a->end())
                return false;
            if (itB == b->end())
                return true;
            if (field_type == "int") 
                return stoi(itA->second) < stoi(itB->second);

            return itA->second < itB->second;
        }
    );
}
