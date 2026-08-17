#if !defined(MESSAGE_H)
#define MESSAGE_H

#include <string>
#include <initializer_list>

class Message
{
private:
  std::string msg;

public:
  // New Message (Step 1 of 2)
  static const Message HELLO;
  static const Message BYE;
  static const Message COUNTDOWN;
  static const Message MULTIPLE_PRINT;

  static const Message COMMAND_NOT_FOUND;
  static const Message WRONG_ARGUMENT_COUNT;
  static const Message END;

  Message(const std::string &msg);
  std::string GetMessage() const;
  std::string GetMessage(std::initializer_list<std::string> args) const;
  void PrintMessage() const;
  void PrintMessage(std::initializer_list<std::string> args) const;
};

#endif // MESSAGE_H
