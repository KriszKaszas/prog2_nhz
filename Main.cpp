#include "CLI.hpp"

int main()
{
  DataManager dataManager;
  CLI cli(dataManager);

  cli.run();

  return 0;
}
