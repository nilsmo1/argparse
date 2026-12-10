#include "utilities.h"
#include <algorithm>
#include <iomanip>
#include <optional>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace argparse
{

struct ProgramOption
{
    std::vector<std::string> optionNames;
    std::optional<std::string> argumentName;
    std::optional<std::string> optionComment;

    ProgramOption(
            const std::vector<std::string>& optionNames,
            const std::optional<std::string>& argumentName,
            const std::string& comment
    ) : optionNames(optionNames)
      , argumentName(argumentName)
    {}

    void comment(const std::string& _comment)
    {
        optionComment = _comment;
    }
};

struct OptionEntry
{
    std::vector<std::string> names;
    std::optional<std::string> arg;
};


class ArgParser
{
public:
    ArgParser() {}
    ArgParser(const std::string& programName) : m_programName{programName} {}
    ArgParser(
            const std::string& programName,
            const std::string& programVersion
    ) : m_programName{programName}
      , m_programVersion{programVersion}
    {}

    void description(const std::string& description)
    {
        m_programDescription = description;
    }

    void usage(const std::string& usage)
    {
        m_programUsage = usage;
    }

    void contactInfo(const std::string& contactInfo)
    {
        m_contactInfo = contactInfo;
    }

    void display() const
    {
        std::ostringstream display;

        display << m_programName.value_or("<program name>") << " " << m_programVersion.value_or("<version>") << "\n";
        if (m_contactInfo.has_value())
        {
            display << m_contactInfo.value_or("") << '\n';
        }
        if (m_programDescription.has_value())
        {
            display << "\n" << m_programDescription.value_or("");
        }
        if (m_programUsage.has_value())
        {
            display << "\nUSAGE";
            display << "\n    " << m_programUsage.value_or("");
        }
        display << "\n\nOPTIONS";

        for (const auto& [names, argument, comment] : m_programOptions)
        {
            display << "\n    " << utilities::stringList(names);
            if (argument.has_value())
            {
                display << " <" << argument.value() << ">";
            }
            if (comment.has_value())
            {
                display << "\n        " << comment.value();
            }
        }

        std::cout << display.str() << '\n';
    }

    ProgramOption& addOption(
        const std::vector<std::string>& names,
        const std::optional<std::string>& argumentName=std::nullopt)
    {
        for (const auto& name : names) {
            if (m_nameSet.count(name) > 0)
            {
                std::cerr << "[ ERROR ] Option name " << std::quoted(name) << " is already registered as an option for this program!\n";
                exit(1);
            }
            m_nameSet.insert(name);
        }
        return m_programOptions.emplace_back(names, argumentName, "");
    }

    std::vector<OptionEntry> getOptions(int argc, char* argv[])
    {
        for (size_t index{}; index < argc; ++index)
        {
            const std::string arg = argv[index];
            m_args.push_back(arg);

            const size_t eqIndex = arg.find('=');
            const std::string name = eqIndex == std::string::npos
                ? arg : arg.substr(0, eqIndex);

            if (m_nameSet.count(name) == 0)
            {
                if ((name.size() > 0 && name.substr(0, 1) == "-" ) ||
                    (name.size() > 1 && name.substr(0, 2) == "--"))
                {
                    std::cerr << "[ ERROR ] Option " << std::quoted(name) << " is not registered as an option!\n";
                    exit(1);
                }
                continue;
            }

            const std::optional<ProgramOption> option = getProgramOptionByName(name);
            if (option.has_value())
            {
                OptionEntry oe;
                oe.names = option->optionNames;

                if (option->argumentName.has_value())
                {
                    if (eqIndex != std::string::npos)
                    {
                        const std::string optionArgument = arg.substr(eqIndex + 1);
                        oe.arg = optionArgument;
                    }
                    else if (index + 1 < argc)
                    {
                        oe.arg = argv[++index];
                    }
                    else
                    {
                        std::cerr << "[ ERROR ] Option " << std::quoted(name) << " takes an argument, but none was supplied!\n"; 
                        exit(1);
                    }
                }
                m_optionEntries.push_back(std::move(oe));
            }
        }
        return m_optionEntries;
    }

private:
    std::optional<ProgramOption> getProgramOptionByName(const std::string& name)
    {
        if (m_nameSet.count(name) == 0) { return std::nullopt; }
        const auto res = std::find_if(m_programOptions.cbegin(), m_programOptions.cend(),
            [&](const ProgramOption& po) {
                const auto& optNames = po.optionNames;
                return std::find(optNames.cbegin(), optNames.cend(), name) != optNames.cend();
            }
        );
        return res != m_programOptions.cend()
            ? std::optional<ProgramOption>(*res)
            : std::nullopt;
    }

    std::optional<std::string> m_programName;
    std::optional<std::string> m_programVersion;
    std::vector<ProgramOption> m_programOptions;
    std::optional<std::string> m_programDescription;
    std::optional<std::string> m_programUsage;
    std::optional<std::string> m_contactInfo;
    std::set<std::string> m_nameSet;
    std::vector<std::string> m_args;
    std::vector<OptionEntry> m_optionEntries;
};

}
