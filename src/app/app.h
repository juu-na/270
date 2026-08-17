#if !defined(APP_H)
#define APP_H

#include <string>

class App
{
public:
  App();
  void SayHi(const std::string &name) const;
  void SayBye(const std::string &name) const;
  void Repeat(const std::string &word, const std::string &num, const std::string &lowercase) const;
};

#endif // APP_H
