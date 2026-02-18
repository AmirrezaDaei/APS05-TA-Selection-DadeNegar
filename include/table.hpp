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
        else if (required_ == "required")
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

    public:
        Table(const string& table_name,const vector<vector<string>>& table_data);

        void printFields() {
            for(auto& i : fields)
                cout << i->name << " " << i->type << " " << i->required << endl;
        }
};

class EnhancedTable : public Table {
    public:
        EnhancedTable(const string& table_name,const vector<vector<string>>& table_data);
};

#endif