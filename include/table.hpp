#ifndef TABLE_HPP
#define TABLE_HPP

#include "manual.hpp"
#include "error.hpp"

#define Record map<string, string> 

struct FieldSchema {
    string name;
    string type;
    bool required;
};

class Table {
    private:
        string name;
        vector<shared_ptr<FieldSchema>> fields;
        vector<shared_ptr<Record>> records;

    public:
        Table(const string& table_name,const vector<vector<string>>& table_data);

        void printFields() {
            for(auto& i : fields) {
                cout << i->name << " " << i->type << " " << i->required << endl;
            }
        }
};

#endif