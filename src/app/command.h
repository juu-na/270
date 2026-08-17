
#if !defined(COMMAND_HPP)
#define COMMAND_HPP

#include <string>
#include <vector>
#include <initializer_list>

class Command
{
private:
  std::string name;
  int num_args;
  std::string message;
  std::vector<std::string> option_prompts;

  static std::initializer_list<Command> commands;

public:
  // New Command (Step 1 of 4)
  static const Command SAY_HI;
  static const Command SAY_BYE;
  static const Command REPEAT;
  static const Command HELP;
  static const Command EXIT;
  static const Command INVALID;

  Command(const std::string &name, int num_args, const std::string &message);
  Command(const std::string &name, int num_args, const std::string &message, const std::vector<std::string> &option_prompts);

  std::string GetName() const;
  bool HasArguments() const;
  int GetNumArgs() const;
  bool HasOptions() const;
  int GetNumOptions() const;
  std::string GetMessage() const;
  std::string GetOptionPrompt(int index) const;

  bool operator==(const Command &other) const;
  bool operator!=(const Command &other) const;
 
  static std::string GetHelp();
  static bool IsValidCommand(const std::string &cmd_input);
  static const Command &Find(const std::string &cmd_input);
};

#endif // COMMAND_HPP
