#include "app.h"
#include "message.h"
#include "utils.h"

#include <iostream>
using namespace std;

App::App()
{
}

void App::SayHi(const std::string &name) const
{
  Message::COUNTDOWN.PrintMessage();
  Message::HELLO.PrintMessage({name});
}

void App::SayBye(const std::string &name) const
{
  Message::BYE.PrintMessage({name});
}

void App::Repeat(const std::string &word, const std::string &num, const std::string &lowercase) const
{
  int count = std::stoi(num);
  bool make_lower = Utils::StartsWith(Utils::GetLowercase(lowercase), "yes");
  string to_print = word;
  if (make_lower) {
    to_print = Utils::GetLowercase(word);
  }

  Message::MULTIPLE_PRINT.PrintMessage({to_print, std::to_string(count)});
  for (size_t i = 0; i < count; i++)
  {
    cout << to_print;
  }
  cout << endl;
}