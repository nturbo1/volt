#ifndef UTIL_CLI_H
#define UTIL_CLI_H

#include <cstddef>
#include <limits>
#include <optional>
#include <ostream>
#include <string>
#include <unordered_map>
#include <utility>
#include <variant>
#include <vector>

#include "vlt_assert.h"

#define INDICES_FROM_SINGLEDASHNAMEMAP_AND_DOUBLEDASHNAMEMAP_DONT_MATCH                            \
    "The argument indices in single dash name to argument and double "                             \
    "dash name to argument maps don't match!"

namespace vlt::utils::cli
{
using ArgValue = std::variant<bool, long long, double, std::string>;

std::ostream& operator<<(std::ostream& out, const ArgValue& argValue);

struct Argument
{
    // Expected to consist of only 1 character and prefixed by '-'.
    // Multiple single dash argument can be combined as such `-abc` and they will be interpreted
    // as
    // `-a -b -c`.
    const std::optional<std::string> singleDashName;
    // Expected to consist of at least 2 characters and prefixed by "--".
    const std::optional<std::string> doubleDashName;
    const std::optional<ArgValue> defaultValue;
    std::optional<ArgValue> value;

    bool operator==(const Argument& other) const;
};

std::ostream& operator<<(std::ostream& out, const Argument& arg);

bool argIsRequired(const Argument& arg);
bool argIsFlag(const Argument& arg);

enum class [[nodiscard]] ConfigError
{
    None,
    ArgExistsBySingleDashName,
    ArgExistsByDoubleDashName,
    NoSingleOrDoubleNameProvided,
    ArgDefaultValueBoolMustBeFalse,
    ValueTypeDoesNotMatchArgValueType,
    NeitherSingleNorDoubleDashNameProvided,
    NoArgFoundBySingleDashName,
    NoArgFoundByDoubleDashName,
    InvalidSingleDashNamePrefix,
    InvalidDoubleDashNamePrefix,
    InvalidSingleDashName,
    InvalidDoubleDashName,
    InvalidCommandName
};

enum class [[nodiscard]] ParseError
{
    None,
    NoArgExistsBySingleDashName,
    NoArgExistsByDoubleDashName,
    NoSubCommandExistsByName,
    WrongValueType,
    InvalidArgName,
    InvalidArgValue,
    InvalidCommandName,
    InvalidParsingState,
    ArgValueNotProvided,
    WrongFormat
};

/////////////////////////////////////////////////////////////////////////////////////////
/// Command
///
/// Base class for a command.
/////////////////////////////////////////////////////////////////////////////////////////
class Command
{
public:
    // Adds a new argument to the command unless an argument with a matching single dash name or
    // double dash name has been already added.
    //
    // If singleDashName is prefixed with '-', then it will remove the prefix before continuing with
    // the rest of the logic. However if the singleDashName is prefixed with more than 1 '-', then
    // it will return an error.
    //
    // If doubleDashName is prefixed with "--", then it will remove the prefix before continuing
    // with the rest of the logic. However, if the doubleDashName is prefixed with only 1 or more
    // than 2 '-', then it will return an error.
    //
    ConfigError addArg(const std::optional<std::string>& singleDashName,
                       const std::optional<std::string>& doubleDashName,
                       const std::optional<ArgValue>& defaultValue);

    // If singleDashName is prefixed with '-', then it will remove the prefix before continuing with
    // the rest of the logic. However if the singleDashName is prefixed with more than 1 '-', then
    // it will return an error.
    //
    // If doubleDashName is prefixed with "--", then it will remove the prefix before continuing
    // with the rest of the logic. However, if the doubleDashName is prefixed with only 1 or more
    // than 2 '-', then it will return an error.
    //
    // If both the single dash name and double dash name have a non-empty values, then an argument
    // with matching single dash name and double dash name to the corresponding name parameters, and
    // no error is returned.
    //
    // If only one of the name parameters has a non-empty value, then an argument with with a
    // matching name to the name parameter with a non-empty value, and no error is returned.
    //
    // A proper ConfigError value is returned if none of the name parameter has a non-emtpy value or
    // no matching argument is found. The Argument value in the return type value is invalid and
    // should NOT be used.
    //
    std::pair<ConfigError, Argument> getArg(const std::optional<std::string>& singleDashName,
                                            const std::optional<std::string>& doubleDashName) const;

    // If singleDashName is prefixed with '-', then it will remove the prefix before continuing with
    // the rest of the logic.
    //
    // If doubleDashName is prefixed with "--", then it will remove the prefix before continuing
    // with the rest of the logic.
    //
    // Returns an error if
    // - the singleDashName is prefixed with more than 1 '-', then it will return an error.
    //
    // - the doubleDashName is prefixed with only 1 or more than 2 '-', then it will return an
    //   error.
    //
    // - there's no argument already added with a given singleDashName or a doubleDashName.
    //   If both single dash name and double dash name have non-empty values, then the argument MUST
    //   have both name values matching the corresponding name parameter values.
    //
    // - the underlying ArgValue type doesn't match the existing argument value type.
    //
    // Otherwise, sets the argument value and return no error.
    //
    ConfigError setArgValue(const std::optional<std::string>& singleDashName,
                            const std::optional<std::string>& doubleDashName,
                            const ArgValue& value);

    const std::string& name() const;

    const std::vector<Argument> args() const;

    static ConfigError getTrimmedSingleDashName(const std::string& singleDashName,
                                                std::string& trimmedSingleDashName,
                                                const std::size_t startPos = 0);

    static ConfigError getTrimmedDoubleDashName(const std::string& doubleDashName,
                                                std::string& trimmedDoubleDashName,
                                                const std::size_t startPos = 0);

    static ConfigError validateName(const std::string& commandName);

protected:
    Command() = default;
    Command(const std::string& name)
        : m_name(name)
    {
    }

    ConfigError getArgIdx(const std::optional<std::string>& singleDashName,
                          const std::optional<std::string>& doubleDashName,
                          std::size_t& idx) const;

    std::string m_name;
    // Contains all the available arguments of the command
    std::vector<Argument> m_args;

    // Used for faster lookups
    std::unordered_map<std::string, std::size_t> m_singleDashNameToIdxMap;
    std::unordered_map<std::string, std::size_t> m_doubleDashNameToIdxMap;
};

std::ostream& operator<<(std::ostream& out, const Command& cmd);

/////////////////////////////////////////////////////////////////////////////////////////
/// SubCommand
/////////////////////////////////////////////////////////////////////////////////////////
class SubCommand : public Command
{
public:
    SubCommand() = default;
    SubCommand(const std::string& name);
};

/////////////////////////////////////////////////////////////////////////////////////////
/// RootCommand
///
/// Represents the root/main command or the executable.
/////////////////////////////////////////////////////////////////////////////////////////
class RootCommand : public Command
{
public:
    RootCommand(const std::string& name);

    // Adds a subcommand with a given name and returns a reference to the newly added subcommand
    // object. If a subcommand with a given name has been already added, then it just returns a
    // reference to the existing subcommand object.
    SubCommand& addSubCommand(const std::string& name);

    SubCommand* findSubCommandByName(const std::string& name);

    friend std::ostream& operator<<(std::ostream& out, const RootCommand& rootCommand);

private:
    // Maps sub command name to SubCommand object.
    std::unordered_map<std::string, SubCommand> m_subCommands;
};

/////////////////////////////////////////////////////////////////////////////////////////
/// Parsing functions
/////////////////////////////////////////////////////////////////////////////////////////

// The main parse function. The argc and argv parameters are expected to be the same as the
// corresponding parameters of the main function
//
//     int main(int argc, char** argv);
//
ParseError parse(RootCommand& rootCommand, int argc, const char* const* const argv);

// A general command arguments parsing function. It expects the command line argument string list
// (argv) to include only the argument strings after the given command name. So, whatever the argv
// array have is what comes after the command name.
ParseError parseArgs(Command& command, int argc, const char* const* const argv);

// Parses a raw argument string from the command line.
//
// Returns an error, an argument name and a string representation of the argument value. If there is
// no delimeter, such as '=', in the given raw argument string from the command line, then the
// returned argument value string will be empty. The returned tuple contains the values in this
// order:
//
//     < error, argument_name, argument_value >
//
// In case there is an error, the error in the return value will be set to a proper error value and
// the rest of the values in the return value should not be used.
std::tuple<ParseError, std::string_view, std::string_view> parseRawCliArgString(
    const std::string_view& rawArgString);

// Parses a raw argument value string from the command line based on a given argument info that is
// set during the CLI setup/configuration and sets the given ArgValue value to a parsed value.
//
// Returns an error there is a parsing error. Otherwise, no error is returned.
ParseError parseRawArgValue(const Argument& arg,
                            const std::string_view& rawArgValue,
                            ArgValue& argValue);

ParseError validateCommandName(const std::string& commandName);

ParseError convertToParseError(const ConfigError configErr);
} // namespace vlt::util::cli

#endif // UTIL_CLI_H
