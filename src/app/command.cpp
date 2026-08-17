
#include "command.h"
#include "message.h"
#include "utils.h"
#include <iostream>
using namespace std;

// New Command (Step 2 of 4)
const Command Command::SAY_HI("SAY_HI", 1, "Say hello to <NAME>");
const Command Command::SAY_BYE("SAY_BYE", 1, "Say goodbye to <NAME>");
const Command Command::REPEAT("REPEAT", 3, "Repeat <WORD> <NUMBER> times, change to lowercase if <LOWER_CASE> is 'yes'");
const Command Command::HELP("HELP", 0, "Print usage");
const Command Command::EXIT("EXIT", 0, "Exit the application");
const Command Command::INVALID("_____INVALID____", 0, "Placeholder for INVALID Command value");

// New Command (Step 3 of 4)
std::initializer_list<Command> Command::commands =
    {Command::SAY_HI,
     Command::SAY_BYE,
     Command::REPEAT,
     Command::HELP,
     Command::EXIT};

Command::Command(const std::string &name, int num_args, const std::string &message)
{
  this->name = name;
  this->num_args = num_args;
  this->message = message;
}

Command::Command(const std::string &name, int num_args, const std::string &message, const std::vector<std::string> &option_prompts)
{
  this->name = name;
  this->num_args = num_args;
  this->message = message;
  this->option_prompts = option_prompts;
}

std::string Command::GetName() const
{
  return name;
}

bool Command::HasArguments() const
{
  return num_args > 0;
}

int Command::GetNumArgs() const
{
  return num_args;
}

bool Command::HasOptions() const
{
  return option_prompts.size() > 0;
}

int Command::GetNumOptions() const
{
  return option_prompts.size();
}

std::string Command::GetMessage() const
{
  return message;
}

std::string Command::GetOptionPrompt(int index) const
{
  return option_prompts[index];
}

bool Command::operator==(const Command &other) const
{
  return name == other.name;
}

bool Command::operator!=(const Command &other) const
{
  return !(*this == other);
}

std::string Command::GetHelp()
{
  std::string help;
  for (const Command &command : commands)
  {
    int num_args = command.GetNumArgs();
    help += command.GetName() + "\t";
    help += "[" + (num_args == 0 ? "no" : to_string(command.GetNumArgs())) + " argument" + (num_args == 1 ? "" : "s") + "]";
    help += "\t";
    help += command.GetMessage() + "\n";
  }
  return help;
}

bool Command::IsValidCommand(const std::string &cmd_input)
{
  return Find(cmd_input) != Command::INVALID;
}

const Command &Command::Find(const std::string &cmd_input)
{
  string cmd = Utils::GetFirstWord(cmd_input);
  cmd = Utils::GetUppercaseUnderscore(cmd);

  for (const Command &command : commands)
  {
    if (command.GetName() == cmd)
    {
      return command;
    }
  }

  return Command::INVALID;
}