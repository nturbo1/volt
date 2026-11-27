#include "cli.h"

#include <charconv>
#include <iostream>
#include <limits>
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <utility>
#include <variant>

namespace vlt::utils::cli
{
std::ostream& operator<<(std::ostream& out, const ArgValue& argValue)
{
    if (std::holds_alternative<bool>(argValue))
        out << std::get<bool>(argValue);
    else if (std::holds_alternative<long long>(argValue))
        out << std::get<long long>(argValue);
    else if (std::holds_alternative<double>(argValue))
        out << std::get<double>(argValue);
    else if (std::holds_alternative<std::string>(argValue))
        out << "\"" << std::get<std::string>(argValue) << "\"";
    else
        out << "<no value>";

    return out;
}

bool Argument::operator==(const Argument& other) const
{
    return (singleDashName == other.singleDashName)
           && (doubleDashName == other.doubleDashName)
           && (defaultValue == other.defaultValue)
           && (value == other.value);
}

std::ostream& operator<<(std::ostream& out, const Argument& arg)
{
    out << "{ singleDashName: ";
    if (arg.singleDashName)
        out << "\"" << arg.singleDashName.value() << "\", ";
    else
        out << "<no value>, ";

    out << "doubleDashName: ";
    if (arg.doubleDashName)
        out << "\"" << arg.doubleDashName.value() << "\", ";
    else
        out << "<no value>, ";

    out << "defaultValue: ";
    if (arg.defaultValue)
        out << arg.defaultValue.value() << ", ";
    else
        out << "<no value>, ";

    out << "value: ";
    if (arg.value)
        out << arg.value.value();
    else
        out << "<no value>";

    out << " }";

    return out;
}

bool argIsRequired(const Argument& arg)
{
    return !(arg.defaultValue);
}

bool argIsFlag(const Argument& arg)
{
    if (arg.defaultValue)
        return std::holds_alternative<bool>(arg.defaultValue.value());
    if (arg.value)
        return std::holds_alternative<bool>(arg.value.value());

    return false;
}

/////////////////////////////////////////////////////////////////////////////////////////
/// Command
/////////////////////////////////////////////////////////////////////////////////////////
ConfigError Command::addArg(const std::optional<std::string>& singleDashName,
                            const std::optional<std::string>& doubleDashName,
                            const std::optional<ArgValue>& defaultValue)
{
    std::string singleDashNameTrimmed;
    if (singleDashName)
    {
        ConfigError err{ ConfigError::None };
        err = getTrimmedSingleDashName(singleDashName.value(), singleDashNameTrimmed);
        if (err != ConfigError::None)
            return err;

        if (m_singleDashNameToIdxMap.contains(singleDashNameTrimmed))
            return ConfigError::ArgExistsBySingleDashName;
    }

    std::string doubleDashNameTrimmed;
    if (doubleDashName)
    {
        ConfigError err{ ConfigError::None };
        err = getTrimmedDoubleDashName(doubleDashName.value(), doubleDashNameTrimmed);
        if (err != ConfigError::None)
            return err;

        if (m_doubleDashNameToIdxMap.contains(doubleDashNameTrimmed))
            return ConfigError::ArgExistsByDoubleDashName;
    }

    if (defaultValue
        && std::holds_alternative<bool>(defaultValue.value())
        && std::get<bool>(defaultValue.value()))
        // A boolean value is passed as the argument's default value, which indicates that the
        // argument is a flag. However, a flag's default value can't be true because if the flag is
        // absent or not provided in the command line, then it should be automatically assumed that
        // it's not enabled or, in other words, is set to its default value, which must be false.
        return ConfigError::ArgDefaultValueBoolMustBeFalse;

    m_args.emplace_back(singleDashName, doubleDashName, defaultValue, std::nullopt);
    const std::size_t idxOfNewArg{ m_args.size() - 1 };
    if (!singleDashNameTrimmed.empty())
        m_singleDashNameToIdxMap[singleDashNameTrimmed] = idxOfNewArg;
    if (!doubleDashNameTrimmed.empty())
        m_doubleDashNameToIdxMap[doubleDashNameTrimmed] = idxOfNewArg;

    return ConfigError::None;
}

std::pair<ConfigError, Argument> Command::getArg(
    const std::optional<std::string>& singleDashName,
    const std::optional<std::string>& doubleDashName) const
{
    std::size_t idxOfArg{ 0 };
    const auto err{ getArgIdx(singleDashName, doubleDashName, idxOfArg) };
    if (err != ConfigError::None)
        return { err, {} };

    return std::make_pair(ConfigError::None, m_args[idxOfArg]);
}

ConfigError Command::setArgValue(const std::optional<std::string>& singleDashName,
                                 const std::optional<std::string>& doubleDashName,
                                 const ArgValue& value)
{
    std::size_t idxOfArg{ 0 };
    const auto err{ getArgIdx(singleDashName, doubleDashName, idxOfArg) };
    if (err != ConfigError::None)
        return err;

    Argument& arg{ m_args[idxOfArg] };
    if ((arg.defaultValue && (arg.defaultValue.value().index() != value.index()))
        || (arg.value && (arg.value.value().index() != value.index())))
    {
        return ConfigError::ValueTypeDoesNotMatchArgValueType;
    }

    arg.value = value;

    return ConfigError::None;
}

ConfigError Command::getArgIdx(const std::optional<std::string>& singleDashName,
                               const std::optional<std::string>& doubleDashName,
                               std::size_t& idx) const
{
    if (!singleDashName && !doubleDashName)
        return ConfigError::NeitherSingleNorDoubleDashNameProvided;

    int idxOfArg{ -1 };
    if (singleDashName)
    {
        std::string singleDashNameTrimmed;
        ConfigError err{ ConfigError::None };
        err = getTrimmedSingleDashName(singleDashName.value(), singleDashNameTrimmed);
        if (err != ConfigError::None)
            return err;

        if (const auto it = m_singleDashNameToIdxMap.find(singleDashNameTrimmed);
            it != m_singleDashNameToIdxMap.end())
        {
            const std::size_t idxOfArgFromSingleDashNameMap{ it->second };
            VLT_DASSERT(idxOfArgFromSingleDashNameMap
                        <= static_cast<std::size_t>(std::numeric_limits<int>::max()));
            idxOfArg = static_cast<int>(idxOfArgFromSingleDashNameMap);
        }
        else
        {
            return ConfigError::NoArgFoundBySingleDashName; // if a single dash name is provided
                                                            // then it should match the argument's
                                                            // single dash name
        }
    }

    if (doubleDashName)
    {
        std::string doubleDashNameTrimmed;
        ConfigError err{ ConfigError::None };
        err = getTrimmedDoubleDashName(doubleDashName.value(), doubleDashNameTrimmed);
        if (err != ConfigError::None)
            return err;

        if (const auto it = m_doubleDashNameToIdxMap.find(doubleDashNameTrimmed);
            it != m_doubleDashNameToIdxMap.end())
        {
            const std::size_t idxOfArgFromDoubleDashNameMap{ it->second };
            VLT_DASSERT(idxOfArgFromDoubleDashNameMap
                        <= static_cast<std::size_t>(std::numeric_limits<int>::max()));
            VLT_DASSERT((idxOfArg < 0)
                            || (idxOfArg == static_cast<int>(idxOfArgFromDoubleDashNameMap)),
                        INDICES_FROM_SINGLEDASHNAMEMAP_AND_DOUBLEDASHNAMEMAP_DONT_MATCH);

            idxOfArg = static_cast<int>(idxOfArgFromDoubleDashNameMap);
        }
        else
        {
            return ConfigError::NoArgFoundByDoubleDashName; // if a double dash name is provided
                                                            // then it should match the argument's
                                                            // double dash name
        }
    }
    VLT_ASSERT(idxOfArg >= 0,
               "Either idxOfArg must have been set to a >=0 value or the function must have been "
               "returned by now.");

    idx = idxOfArg;
    return ConfigError::None;
}

const std::string& Command::name() const
{
    return m_name;
}

const std::vector<Argument> Command::args() const
{
    return m_args;
}

ConfigError Command::getTrimmedSingleDashName(const std::string& singleDashName,
                                              std::string& trimmedSingleDashName,
                                              const std::size_t startPos)
{
    std::size_t currStartPos{ startPos };
    if (singleDashName.empty())
        return ConfigError::InvalidSingleDashName;

    if (singleDashName[0] == '-')
    {
        if (singleDashName.size() < 2)
            return ConfigError::InvalidSingleDashName;

        currStartPos++;
        if (singleDashName[1] == '-') // Prefix of more than 1 dash is invalid
            return ConfigError::InvalidSingleDashNamePrefix;
    }
    trimmedSingleDashName
        = std::string(singleDashName, currStartPos, singleDashName.size() - currStartPos);

    return ConfigError::None;
}

ConfigError Command::getTrimmedDoubleDashName(const std::string& doubleDashName,
                                              std::string& trimmedDoubleDashName,
                                              const std::size_t startPos)
{
    std::size_t currStartPos{ startPos };
    if (doubleDashName.empty())
        return ConfigError::InvalidDoubleDashName;

    if (doubleDashName[0] == '-')
    {
        if (doubleDashName.size() < 3)
            return ConfigError::InvalidDoubleDashName;
        if (doubleDashName[1] != '-')
            return ConfigError::InvalidDoubleDashNamePrefix;
        if (doubleDashName[2] == '-') // Prefix of more than 2 dashes is invalid
            return ConfigError::InvalidDoubleDashNamePrefix;
        currStartPos += 2;
    }
    trimmedDoubleDashName
        = std::string(doubleDashName, currStartPos, doubleDashName.size() - currStartPos);

    return ConfigError::None;
}

ConfigError Command::validateName(const std::string& commandName)
{
    if (commandName.empty())
        return ConfigError::InvalidCommandName;

    // TODO: Implement!!!
    return ConfigError::None;
}

std::ostream& operator<<(std::ostream& out, const Command& cmd)
{
    out << "{ name: " << "\"" << cmd.name() << "\"" << ", args: [";
    const auto& args = cmd.args();
    for (std::size_t i{}; i < args.size(); i++)
        out << args[i] << ((i + 1) < args.size() ? ", " : " ");
    out << "]";

    // the end
    out << " }";

    return out;
}

/////////////////////////////////////////////////////////////////////////////////////////
/// SubCommand
/////////////////////////////////////////////////////////////////////////////////////////
SubCommand::SubCommand(const std::string& name)
    : Command(name)
{
}

/////////////////////////////////////////////////////////////////////////////////////////
/// RootCommand
/////////////////////////////////////////////////////////////////////////////////////////
RootCommand::RootCommand(const std::string& name)
    : Command(name)
{
}

SubCommand& RootCommand::addSubCommand(const std::string& name)
{
    auto [it, inserted] = m_subCommands.try_emplace(name, name);
    return it->second;
}

SubCommand* RootCommand::findSubCommandByName(const std::string& name)
{
    if (m_subCommands.contains(name))
    {
        SubCommand& foundSubCommand{ m_subCommands[name] };
        return &foundSubCommand;
    }
    else
        return nullptr;
}

std::ostream& operator<<(std::ostream& out, const RootCommand& rootCmd)
{
    out << "{ name: " << "\"" << rootCmd.name() << "\"" << ", args: [ ";
    const auto& args = rootCmd.args();
    for (std::size_t i{}; i < args.size(); i++)
        out << args[i] << ((i + 1) < args.size() ? ", " : " ");
    out << "], ";

    out << "commands: [ ";
    const auto& cmds = rootCmd.m_subCommands;
    for (auto it{ cmds.begin() }; it != cmds.end();)
        out << it->second << ((++it) != cmds.end() ? ", " : " ");
    out << "]";

    // the end
    out << " }";

    return out;
}

/////////////////////////////////////////////////////////////////////////////////////////
/// Parsing functions
/////////////////////////////////////////////////////////////////////////////////////////
ParseError parse(RootCommand& rootCommand, int argc, const char* const* const argv)
{
    VLT_DASSERT(argc > 0); // Must always include the root command/executable name.
    std::string rootCommandName{ argv[0] };
    VLT_DASSERT(rootCommand.name() == rootCommandName);

    if (argc < 2)
        return ParseError::None;

    VLT_DASSERT(argv);
    std::string_view firstArgRawName{ argv[1] };
    if (firstArgRawName.empty())
    {
        // TODO: Should you parse positional arguments???
        return ParseError::InvalidCommandName;
    }
    else
    {
        if (firstArgRawName[0] == '-') // if an option, flag, etc. but not a subcommand
        {
            return parseArgs(rootCommand,
                             (argc - 1) /* exclude the root command name */,
                             (argv + 1) /* exclude the root command name */);
        }
        else // if a subcommand
        {
            std::string subCommandName{ firstArgRawName };
            auto err{ ParseError::None };
            err = validateCommandName(subCommandName);
            if (err != ParseError::None)
                return err;

            SubCommand* subCommand{ rootCommand.findSubCommandByName(subCommandName) };
            if (subCommand)
                return parseArgs(*subCommand,
                                 (argc - 2) /* exclude the root and sub command names */,
                                 (argv + 2) /* exclude the root and sub command names */);

            return ParseError::NoSubCommandExistsByName;
        }
    }
}

ParseError parseArgs(Command& command, const int argc, const char* const* const argv)
{
    VLT_DASSERT((argc > 0) && argv && argv[0]);
    if (argc <= 0)
        return ParseError::None;

    int argPos{ 0 };
    while (argPos < argc)
    {
        std::optional<std::string> singleDashName;
        std::optional<std::string> doubleDashName;
        const std::string_view argString{ argv[argPos] };
        if (argString.size() > 1 && argString[0] == '-')
        {
            auto [errOfParsingArgString, argName, rawArgValue] = parseRawCliArgString(argString);
            if (errOfParsingArgString != ParseError::None)
                return errOfParsingArgString;

            if (argName.size() > 2 && argName[1] == '-')
                doubleDashName = argName;
            else
                singleDashName = argName;

            const auto [err, arg] = command.getArg(singleDashName, doubleDashName);
            if (const auto parseErr{ convertToParseError(err) }; parseErr != ParseError::None)
                return parseErr;
            else
                // Assert that if no parse error, then no config error
                VLT_DASSERT(err == ConfigError::None);

            VLT_DASSERT(!(arg.value),
                        "Argument value shouldn't have been set before the command line arguments "
                        "are parsed.");

            if (argIsFlag(arg))
            {
                if (!rawArgValue.empty()) // Flags can't be passed as <name>=<value>
                    return ParseError::WrongFormat;

                const auto configErr{ command.setArgValue(singleDashName, doubleDashName, true) };
                if (const auto parseErr{ convertToParseError(configErr) };
                    parseErr != ParseError::None)
                    return parseErr;
            }
            else
            {
                if (rawArgValue.empty())
                {
                    if (++argPos >= argc)
                        return ParseError::ArgValueNotProvided;

                    rawArgValue = argv[argPos];
                }

                ArgValue argValue{};
                const auto e{ parseRawArgValue(arg, rawArgValue, argValue) };
                if (e != ParseError::None)
                    return e;

                const auto configErr{
                    command.setArgValue(singleDashName, doubleDashName, argValue)
                };
                if (const auto parseErr{ convertToParseError(configErr) };
                    parseErr != ParseError::None)
                    return parseErr;
            }
        }
        else
        {
            return ParseError::InvalidArgName;
        }

        argPos++;
    }

    return ParseError::None;
}

std::tuple<ParseError, std::string_view, std::string_view> parseRawCliArgString(
    const std::string_view& rawArgString)
{
    constexpr char delim{ '=' };
    std::string_view argName{ rawArgString };
    std::string_view rawArgValue{};

    if (const auto firstEqSymbPos{ rawArgString.find(delim) }; firstEqSymbPos != rawArgString.npos)
    {
        argName = std::string_view{ rawArgString.begin(), rawArgString.begin() + firstEqSymbPos };
        rawArgValue = std::string_view{ rawArgString.begin() + firstEqSymbPos, rawArgString.end() };

        if (const auto secondEqSymbPos{ rawArgValue.find(delim) };
            (secondEqSymbPos != rawArgValue.npos) || rawArgValue.empty())
            return { ParseError::InvalidArgValue, argName, rawArgValue };
    }
    VLT_DASSERT((argName == rawArgString && rawArgValue.empty())
                || (argName.size() < rawArgString.size() && !rawArgValue.empty()));

    return { ParseError::None, argName, rawArgValue };
}

ParseError parseRawArgValue(const Argument& arg,
                            const std::string_view& rawArgValue,
                            ArgValue& argValue)
{
    if (arg.defaultValue)
    {
        const auto& argDefaultValue{ arg.defaultValue.value() };
        if (std::holds_alternative<bool>(argDefaultValue))
        {
            VLT_ASSERT(false); // flags don't need values from the command line args
        }
        else if (std::holds_alternative<long long>(argDefaultValue))
        {
            long long argValueLongLong{};
            const auto convRes
                = std::from_chars(rawArgValue.begin(), rawArgValue.end(), argValueLongLong);

            if (convRes.ec != std::errc() /* = 0*/)
                return ParseError::WrongValueType;

            argValue = argValueLongLong;
        }
        else if (std::holds_alternative<double>(argDefaultValue))
        {
            double argValueDouble{};
            const auto convRes = std::from_chars(rawArgValue.begin(),
                                                 rawArgValue.end(),

                                                 argValueDouble);
            if (convRes.ec != std::errc() /* = 0*/)
                return ParseError::WrongValueType;

            argValue = argValueDouble;
        }
        else // std::string
        {
            VLT_DASSERT(std::holds_alternative<std::string>(argDefaultValue));
            argValue = std::string(rawArgValue);
        }
    }
    else // if arg.defaultValue is NOT set
    {
        argValue = std::string(rawArgValue);
    }

    return ParseError::None;
}

ParseError validateCommandName(const std::string& commandName)
{
    return convertToParseError(Command::validateName(commandName));
}

ParseError convertToParseError(const ConfigError configErr)
{
    switch (configErr)
    {
    case ConfigError::None:
        return ParseError::None;

    case ConfigError::ValueTypeDoesNotMatchArgValueType:
        return ParseError::WrongValueType;

    case ConfigError::NoArgFoundBySingleDashName:
        return ParseError::NoArgExistsBySingleDashName;

    case ConfigError::NoArgFoundByDoubleDashName:
        return ParseError::NoArgExistsBySingleDashName;

    default:
        return ParseError::InvalidParsingState;
    }
}
} // namespace vli::utils::cli
