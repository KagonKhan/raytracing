#include "App/app.hpp"
#include <ctime>

int main(int, char **) {

  srand(time(NULL));
  App app("name");
  app.run();

  return 0;
}
