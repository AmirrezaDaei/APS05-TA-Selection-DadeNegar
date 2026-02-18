#include "manual.hpp" 
#include "cli.hpp"

int main() {
    shared_ptr<CliHandler> cli = make_shared<CliHandler>();
    cli->run(); 
}