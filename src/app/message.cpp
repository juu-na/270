
#include "message.h"
#include <iostream>

using namespace std;

// New Message (Step 2 of 2)
const Message Message::HELLO("Hi %s, how are you?");
const Message Message::BYE("Bye %s!");
const Message Message::COUNTDOWN("3, 2, 1, Go!");
const Message Message::MULTIPLE_PRINT("Here is '%s' repeated %s times:");

const Message Message::COMMAND_NOT_FOUND("Command '%s' not found. Run 'help' for the list of available commands.");
const Message Message::WRONG_ARGUMENT_COUNT("Incorrect number of arguments for %s.");
const Message Message::END("Program ended.");

Message::Message(const std::string &msg)
{
  this->msg = msg;
}


std::string Message::GetMessage() const
{
  return GetMessage({});
}

std::string Message::GetMessage(std::initializer_list<std::string> args) const
{
  std::string result = msg;
  for (const string &arg : args)
  {
    size_t pos = result.find("%s");
    if (pos != std::string::npos)
    {
      result.replace(pos, 2, arg);
    }
  }
  return result;
}

void Message::PrintMessage() const
{
  PrintMessage({});
}

void Message::PrintMessage(std::initializer_list<std::string> args) const
{
  cout << GetMessage(args) << endl;
}