

#include <algorithm>
#include <cctype>
#include <cstring>
#include <initializer_list>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "app/launcher.h"
#include "app/utils.h"

using namespace std;

enum TestResult { TEST_RESULT_PASS, TEST_RESULT_FAIL };

#define RUN_COMMAND(command_with_args)                           \
  cout << app.GetCommandPrefix() << command_with_args << "\n\r"; \
  app.ProcessCommand(command_with_args);

#define __FILENAME__ \
  (std::strrchr(__FILE__, '/') ? std::strrchr(__FILE__, '/') + 1 : __FILE__)

#define EXPECT_CONTAINS(expected)                                              \
  if (still_capturing_cout) {                                                  \
    still_capturing_cout = false;                                              \
    output = replaceNewlineWithCRLF(buffer.str());                             \
    std::cout.rdbuf(old);                                                      \
    std::cout << output << "\n\r";                                             \
  }                                                                            \
  if (output.find(expected) == std::string::npos) {                            \
    cerr << "FAILED Test " << test_number << " in " << __FILENAME__            \
         << " on line " << __LINE__ << ":\n\r" << "  Expected '" << expected   \
         << "' in the output, but it was not found." << "\n\r" << "\n\r"       \
         << "----------------------------------------------------------------" \
            "------------"                                                     \
         << "\n\r" << "\n\r";                                                  \
    return TEST_RESULT_FAIL;                                                   \
  }

#define EXPECT_DOES_NOT_CONTAINS(expected, ignore_case)                      \
  output = replaceNewlineWithCRLF(buffer.str());                             \
  if (Utils::Contains(output, expected, ignore_case)) {                      \
    cerr << "FAILED Test " << test_number << " in " << __FILENAME__          \
         << " on line " << __LINE__ << ":\n\r" << "\tExpected '" << expected \
         << "' to NOT be in the output, but it was." << "\n\r" << "\n\r";    \
    return TEST_RESULT_FAIL;                                                 \
  }

std::string replaceNewlineWithCRLF(const std::string &input) {
  std::string replacedStr;
  for (char ch : input) {
    if (ch == '\n') {
      replacedStr += "\n\r";
    } else {
      replacedStr += ch;
    }
  }
  return replacedStr;
}

int main(int argc, char *argv[])
{
  Launcher app;
  string output = "";
  bool still_capturing_cout = true;
  std::stringstream buffer;
  std::streambuf *old = std::cout.rdbuf(buffer.rdbuf());

  int test_number = std::stoi(argv[1]);
  switch (test_number)
  {
  case 1:
    // Test that hello is correctly printed
    RUN_COMMAND("SAY-HI Alex");
    RUN_COMMAND("EXIT");

    EXPECT_CONTAINS("Hi Alex, how are you?");
    EXPECT_DOES_NOT_CONTAINS("Bye", true);
    break;
  case 2:
    RUN_COMMAND("SAY-HI Angel");
    RUN_COMMAND("SAY-BYE Angel");
    RUN_COMMAND("EXIT");

    EXPECT_CONTAINS("Hi Angel, how are you?");
    EXPECT_CONTAINS("Bye Angel!");
    break;
  case 3:
    RUN_COMMAND("REPEAT Flynn 3 yes");
    RUN_COMMAND("EXIT");

    EXPECT_CONTAINS("flynnflynnflynn");
    EXPECT_DOES_NOT_CONTAINS("FlynnFlynnFlynn", false);
    break;
  default:
    cerr << "Test case not found: #" << test_number << "\n\r";
    return TEST_RESULT_FAIL;
  }

  cerr << "PASSED Test " << test_number << "." << "\n\r"
       << "\n\r"
       << "----------------------------------------------------------------------------" << "\n\r"
       << "\n\r";
  return TEST_RESULT_PASS;
}
