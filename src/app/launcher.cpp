
#include "launcher.h"
#include "utils.h"
#include "message.h"
#include <iostream>

using namespace std;

string Launcher::COMMAND_PREFIX = "greeting-system> ";

Launcher::Launcher()
{
}

bool Launcher::ProcessCommand(const std::string &cmd_input) const
{
  // Check it is a valid command name
  string cmd_input_name = Utils::GetFirstWord(cmd_input);
  Command command = Command::Find(cmd_input_name);
  if (command == Command::INVALID)
  {
    Message::COMMAND_NOT_FOUND.PrintMessage({cmd_input_name});
    return true;
  }

  // Check the number of arguments provided match as the command expects
  vector<string> args = Utils::SplitString(cmd_input);
  int num_args_provided = args.size() - 1;
  int num_args_expected = command.GetNumArgs();
  if (num_args_provided != num_args_expected)
  { 
    string provided = to_string(num_args_provided) + " argument" + (num_args_provided == 1 ? "" : "s");
    string expected = to_string(num_args_expected) + " argument" + (num_args_expected == 1 ? "" : "s");
    cout << Message::WRONG_ARGUMENT_COUNT.GetMessage({command.GetName()}) + " Expected " + expected + ", but " + provided + " provided." << endl;
    return true;
  }

  // Call the appropriate method for the respective command
  // New Command (Step 4 of 4)
  if (command == Command::SAY_HI)
  {
    app.SayHi(args[1]);
  }
  else if (command == Command::SAY_BYE)
  {
    app.SayBye(args[1]);
  }
  else if (command == Command::REPEAT)
  {
    app.Repeat(args[1], args[2], args[3]);
  }
  else if (command == Command::HELP)
  {
    cout << Command::GetHelp() << endl;
  }
  else if (command == Command::EXIT)
  {
    Message::END.PrintMessage();
    return false;
  }
  else
  {
    Message::COMMAND_NOT_FOUND.PrintMessage({cmd_input});
  }
  return true;
}

void Launcher::Start() const
{
  PrintBanner();
  cout << Command::GetHelp() << endl;

  // Keep reading commands until the user exits
  string cmd_input;
  do
  {
    cout << COMMAND_PREFIX;
    std::getline(std::cin, cmd_input);
    cmd_input = Utils::TrimString(cmd_input);
  } while (ProcessCommand(cmd_input));
}

void Launcher::PrintBanner() const
{
  // https://patorjk.com/software/taag/#p=display&f=Graffiti&t=Type%20Something%20
  // https://www.freeformatter.com/java-dotnet-escape.html#before-output

  std::string banner = "\r\n  __  __           _     ______               ___ ______ ___  \r\n"
                       " |  \\/  |         | |   |  ____|             |__ \\____  / _ \\ \r\n"
                       " | \\  / | ___  ___| |__ | |__   _ __   __ _     ) |  / / | | |\r\n"
                       " | |\\/| |/ _ \\/ __| '_ \\|  __| | '_ \\ / _` |   / /  / /| | | |\r\n"
                       " | |  | |  __/ (__| | | | |____| | | | (_| |  / /_ / / | |_| |\r\n"
                       " |_|  |_|\\___|\\___|_| |_|______|_| |_|\\__, | |____/_/   \\___/ \r\n"
                       "                                       __/ |                  \r\n"
                       "                                      |___/                   \r\n";

  cout << banner << endl;
}

std::string Launcher::GetCommandPrefix() const {
  return COMMAND_PREFIX;
}