
#if !defined(LAUNCHER_H)
#define LAUNCHER_H

// the system under test:
#include "app.h"

#include "command.h"
#include <string>

class Launcher
{
private:
  App app;
  static std::string COMMAND_PREFIX;
public:
  Launcher();
  void Start() const;
  bool ProcessCommand(const std::string &cmd) const;
  void PrintBanner() const;
  std::string GetCommandPrefix() const;
};

#endif // LAUNCHER_H
