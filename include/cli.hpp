#ifndef CLI_HPP
#define CLI_HPP

#include "manual.hpp"
#include "DadeNegar.hpp"

class CliHandler {
    private:
        shared_ptr<DadeNegar> data_base;
        
    public:
        CliHandler(shared_ptr<DadeNegar> data_base_) : data_base(data_base_) {}
        void run();
};



#endif