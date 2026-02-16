#include "manual.hpp"
#include "cli.hpp"
#include "DadeNegar.hpp"

int main() {
    shared_ptr<DadeNegar> data_base = make_shared<DadeNegar>();
    shared_ptr<CliHandler> cli = make_shared<CliHandler>(data_base);
    cli->run(); 
}