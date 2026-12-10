# argparse
A simple argument parser library for C++.

## Example
Here is an example of one possible way to use this argument parser.

```c++
#include "argparse.h"

struct Settings
{
    bool a = false;
    std::optional<std::string> b;
    std::optional<std::string> t;
};

void handleOpts(const std::vector<argparse::OptionEntry>& oes, Settings& settings, argparse::ArgParser& ap)
{
    using utilities::in;
    using utilities::stringList;
    std::cout << "Detected options:\n";
    for (const auto& [names, arg] : oes)
    {
        std::cout << stringList(names) << " " << arg.value_or("<null>") << "\n";
        OPTION_CASE("-a", names, settings.a = true; )
        OPTION_CASE("-t", names, settings.t = arg; )
        OPTION_CASE("-b", names, settings.b = arg; )
        OPTION_CASE("-h", names, ap.display(); exit(1); )
    }
}

int main(int argc, char* argv[])
{
    argparse::ArgParser ap("program", "v1.0.0");

    // Set description, contact info, and usage instruction.
    ap.description("This is a program which does something\n");
    ap.contactInfo("Test person <test@mail.com>");
    ap.usage("This is how: program ...");

    // Register some different options, some take arguments,
    // some have comments connected to them.
    ap.addOption({"-a", "--option-a"})
        .comment("This is the comment for this option\n");
    ap.addOption({"-b", "--butterfly"}, "butterflyargument")
        .comment("Butterflies?\n");
    ap.addOption({"-t"}, "t-arg");
    ap.addOption({"-h", "--help"})
        .comment("Display this help message.\n");

    // Get a vector of the options which are detected in argv
    const auto optEntries = ap.getOptions(argc, argv);
    for (const auto& e : optEntries)
    {
        std::cout << utilities::stringList(e.names) << "\n";
    }

    // Define some kind of structure to keep the configuration
    // and use some kind of function to perform some kind of action
    // per detected option.
    Settings settings;
    handleOpts(optEntries, settings, ap);

    // Display the example state
    std::cout << "\n\n"
        << "a "<< settings.a << "\n"
        << "b "<< settings.b.value_or("<null>") << "\n"
        << "t "<< settings.t.value_or("<null>") << '\n';
}

```

The `run_example` script runs some examples which should output the following:
```
------------------------------ ./example -h ------------------------------

-h, --help
Detected options:
-h, --help <null>
program v1.0.0
Test person <test@mail.com>

This is a program which does something

USAGE
    This is how: program ...

OPTIONS
    -a, --option-a
        This is the comment for this option

    -b, --butterfly <butterflyargument>
        Butterflies?

    -t <t-arg>
    -h, --help
        Display this help message.


----- ./example --butterfly "some kind of butterfly-y argument" -a -----

-b, --butterfly
-a, --option-a
Detected options:
-b, --butterfly some kind of butterfly-y argument
-a, --option-a <null>


a 1
b some kind of butterfly-y argument
t <null>

-------------- ./example -b something -t "something else" --------------

-b, --butterfly
-t
Detected options:
-b, --butterfly something
-t something else


a 0
b something
t something else

-------------------------- ./example -c unknown --------------------------

[ ERROR ] Option "-c" is not registered as an option!

--------------------------------------------------------------------------

```
