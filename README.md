
# C++ Testing Framework for Assignments

This project is used to check that you have everything correctly set up on your computer to work on your assignments.

## Step 1: **Build:** Generate the build files in its own directory:

```bash
mkdir build
cd build
cmake .. 
```

You should see the following output:

```
...
-- Generating done (0.0s)
-- Build files have been written to: /somewhere/on/your/computer/installation-check-for-students/build
```

`cmake ..` is a command that tells CMake to *generate the build files* inside the `build` directory. This is not compiling the program yet, but it is preparing the files that the compiler will use to compile the program. The `..` means "one directory up", so CMake will look for the `CMakeLists.txt` file in the parent directory. It will generate the build files in the `build` directory (which is the current directory).

Now run CMake to actually compile the program:

```bash
cmake --build .
```

You should see the following output:

```
...
[ 83%] Linking CXX executable cool_app
[ 83%] Built target cool_app
[ 91%] Building CXX object test/CMakeFiles/tester_app.dir/tester.cpp.o
[100%] Linking CXX executable tester_app
[100%] Built target tester_app
```

`cmake --build .` is a command that tells CMake to build (compile) the program you wrote, using the build files that were generated in the previous step (which are inside the current directory denoted by the full stop `.`). This command will compile the program, and generate the executable file that you can later run.


## Step 2: **Run:** Run the program interactively:

After the build is successful, you can run the program interactively:

```bash
./cool_app
```

If you see the following output, then everything is working fine:

```
  __  __           _     ______               ___ ______ ___
 |  \/  |         | |   |  ____|             |__ \____  / _ \
 | \  / | ___  ___| |__ | |__   _ __   __ _     ) |  / / | | |
 | |\/| |/ _ \/ __| '_ \|  __| | '_ \ / _` |   / /  / /| | | |
 | |  | |  __/ (__| | | | |____| | | | (_| |  / /_ / / | |_| |
 |_|  |_|\___|\___|_| |_|______|_| |_|\__, | |____/_/   \___/
                                       __/ |
                                      |___/

SAY_HI  [1 argument]    Say hello to <NAME>
SAY_BYE [1 argument]    Say goodbye to <NAME>
REPEAT  [3 arguments]   Repeat <WORD> <NUMBER> times, change to lowercase if <LOWER_CASE> is 'yes'
HELP    [no arguments]  Print usage
EXIT    [no arguments]  Exit the application
```

Running the program "interactively" means that you can type commands and see the output one at a time. The program will keep running until you type `EXIT`.

For example, type the following commands and see the output:

```bash
greeting-system> SAY_HI Yuanyuan
3, 2, 1, Go!
Hi Yuanyuan, how are you?
greeting-system> REPEAT HeLlO 3 yes
hellohellohello
greeting-system>
```

Keep playing around with it until you have explored all commands, then exit the program:

```
greeting-system> EXIT
Program ended.
```


## Step 3: **Test:** Run the test cases:

The other way to run the program is to run the test cases. This means that the program will run a series of tests and check if the output is as expected, without any user interaction. This is very useful as we build more complex programs, as we can make sure that everything is working as expected without having to manually check the output over and over again.

Make sure you are (still) in the `build` directory, then run:

```bash
ctest
```

If you see the following output, then everything is working fine:

```
Test project /home/lxuser/GitRepos/Web-Lecture-Material/mecheng-270-assessments/cpp-output-testing-framework/build
    Start 1: MyTest_SayHi
1/3 Test #1: MyTest_SayHi .....................   Passed    0.00 sec
    Start 2: MyTest_SayBye
2/3 Test #2: MyTest_SayBye ....................   Passed    0.00 sec
    Start 3: MyTest_Repeat
3/3 Test #3: MyTest_Repeat ....................   Passed    0.00 sec

100% tests passed, 0 tests failed out of 3
```

`ctest` is a command that runs the test cases. It will run all the test cases that are defined in the `CMakeLists.txt` file. If you see that all tests passed, then everything is working fine.

Congratulations! You have successfully set up your computer to work on your assignments!


## Step 4: Clear the build files:

Sometimes you might want to clear the build files to start fresh or to save space on your computer. To do this, you can simply delete the `build` directory:

```bash
cd ..
rm -rf build
```

The first command `cd ..` moves you one directory up, so you are no longer inside the `build` directory. The second command `rm -rf build` deletes the `build` directory and all its contents. Be careful with this command, as it will delete everything inside the `build` directory without asking for confirmation.

