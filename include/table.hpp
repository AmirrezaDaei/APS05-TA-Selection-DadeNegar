#ifndef TABLE_HPP
#define TABLE_HPP

#include "manual.hpp"
#include "error.hpp"

#define Record map<string, string> 

struct FieldSchema {
    string name;
    string type;
    bool required;

    FieldSchema(const string& name_, const string& type_, const string& required_) : name(name_), type(type_) {
        if(required_ == "optional")
            required = false;
        else if(required_ == "required")
            required = true;
        else
            throw UnknownCommand();
    }
};

class Table {
    protected:
        string name;
        vector<shared_ptr<FieldSchema>> fields;
        vector<shared_ptr<Record>> records;

        bool doesRecordMatch(const shared_ptr<Record> record, const string& field_type, const string& field_name, const string& value, const string& op);
    public:
        virtual void sortBy(const string& field_name) {};
        Table(const string& table_name,const vector<vector<string>>& table_data);
        virtual void insertData(const vector<vector<string>>& data);
        void update(const vector<string>& where_data, const vector<string>& set_data);
        vector<vector<string>> search(const vector<string>& from_data, const vector<string>& where_data);

        void printFields() {
            for(auto& i : fields)
                cout << i->name << " " << i->type << " " << i->required << endl;
        }

        void printValues() const {
            if(records.empty()) {
                cout << "[Table is empty]" << endl;
                return;
            }

            cout << "---- Table Values ----" << endl;

            int rowIndex = 0;
            for(const auto& record : records) {
                cout << "Row " << rowIndex++ << ":" << endl;

                for(const auto& field : fields) {
                    auto it = record->find(field->name);

                    cout << "  " << field->name << " = ";
                    if(it != record->end())
                        cout << it->second;
                    else
                        cout << "(null)";
                    cout << endl;
                }
            }
            cout << "----------------------" << endl;
        }
};

class EnhancedTable : public Table {
    public:
        EnhancedTable(const string& table_name,const vector<vector<string>>& table_data);
        virtual void insertData(const vector<vector<string>>& data);
        virtual void sortBy(const string& field_name);
};

#endif