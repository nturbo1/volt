#ifndef UTIL_CLI_H
#define UTIL_CLI_H

#include "vlt_assert.h"
#include "vlt_string.h"

#include <array>
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace vlt::cli
{
constexpr auto neitherShortNorLongNameProvidedErrMsg
    = "Neither a short name or a long name was provided.";

enum class ConfigErrorCode
{
    None,
    ArgNotFound,
    WrongArgValueType,
    ArgExists,
    InvalidArgName,
    InvalidArgNamePrefix,

    Count
};

constexpr auto configErrStrings = []() constexpr
{
    std::array<const char*, static_cast<std::size_t>(ConfigErrorCode::Count)> a;
    a[static_cast<std::size_t>(ConfigErrorCode::None)] = "";
    a[static_cast<std::size_t>(ConfigErrorCode::ArgNotFound)] = "{} not found by: {}.\n";
    a[static_cast<std::size_t>(ConfigErrorCode::WrongArgValueType)]
        = "Expected a value of type {}: {}.\n";
    a[static_cast<std::size_t>(ConfigErrorCode::ArgExists)] = "{} already exists by: {}.\n";
    a[static_cast<std::size_t>(ConfigErrorCode::InvalidArgName)] = "Invalid argument name: {}.\n";
    a[static_cast<std::size_t>(ConfigErrorCode::InvalidArgNamePrefix)]
        = "Invalid argument name prefix: {}.\n";

    return a;
}();

struct ConfigError
{
    ConfigErrorCode code = ConfigErrorCode::None;
    std::string msg;
};

template<typename... Ts>
ConfigError configError(const ConfigErrorCode code, const Ts&... fmtArgs)
{
    return ConfigError{ code,
                        string::fromFormat(configErrStrings[static_cast<std::size_t>(code)],
                                           fmtArgs...) };
}

struct Argument
{
    Argument(std::optional<std::string> shortName, std::optional<std::string> longName);
    virtual ~Argument() = default;

    const std::optional<std::string> optShortName;
    const std::optional<std::string> optLongName;
};

template<typename T>
struct Option : Argument
{
    Option(std::optional<std::string> shortName,
           std::optional<std::string> longName,
           std::optional<T> defaultValue = std::nullopt,
           std::optional<T> userValue = std::nullopt)
        : Argument(std::move(shortName), std::move(longName))
        , optDefaultValue(std::move(defaultValue))
        , optUserValue(std::move(userValue))
    {
    }

    const std::optional<T> optDefaultValue;
    std::optional<T> optUserValue;
};

struct Flag final : Argument
{
    Flag(std::optional<std::string> shortName, std::optional<std::string> longName);

    bool isSet = false;
};

class Command
{
public:
    explicit Command(std::string name);

    template<typename T>
    ConfigError addOption(std::optional<std::string> const& optShortName,
                          std::optional<std::string> const& optLongName,
                          std::optional<T> const& optDefaultValue = std::nullopt,
                          std::optional<T> const& optUserValue = std::nullopt)
    {
        VLT_ASSERT(optShortName || optLongName);

        if (optShortName)
        {
            if (const auto [optionIsFoundByShortName, optionIdx]
                = findArgIdx(optShortName, std::nullopt);
                optionIsFoundByShortName)
            {
                return configError(ConfigErrorCode::ArgExists,
                                   "Option",
                                   (optShortName ? ("short-name: " + optShortName.value()) : ""));
            }
        }
        if (optLongName)
        {
            if (const auto [optionIsFoundByLongName, optionIdx]
                = findArgIdx(std::nullopt, optLongName);
                optionIsFoundByLongName)
            {
                return configError(ConfigErrorCode::ArgExists,
                                   "Option",
                                   (optLongName ? ("long-name: " + optLongName.value()) : ""));
            }
        }

        m_args.push_back(
            std::make_unique<Option<T>>(optShortName, optLongName, optDefaultValue, optUserValue));
        const auto argIdx = m_args.size() - 1;
        const Argument* arg = m_args[argIdx].get();
        if (optShortName)
            m_mapShortNameToIdx[arg->optShortName.value()] = argIdx;
        if (optLongName)
            m_mapLongNameToIdx[arg->optLongName.value()] = argIdx;

        return ConfigError{};
    }

    template<typename T>
    ConfigError setOptionValue(std::string const& name /* either short or long name */,
                               T const& userValue)
    {
        auto optionSearchRes = findArgIdx(name, std::nullopt);
        if (!optionSearchRes.first)
            // search by the long name if not found by the short name
            optionSearchRes = findArgIdx(std::nullopt, name);
        if (!optionSearchRes.first) // if not found either by short name or long name
            return configError(ConfigErrorCode::ArgNotFound, "Option", "name = " + name);

        auto [err, optionT] = getConcreteOption<T>(optionSearchRes.second);
        if (err.code != ConfigErrorCode::None)
            return err;

        optionT->optUserValue = userValue;
        return ConfigError{};
    }

    template<typename T>
    std::pair<ConfigError, Option<T>*> getConcreteOption(const std::size_t optionIdx)
    {
        VLT_DASSERT(optionIdx < m_args.size());
        auto* arg = m_args[optionIdx].get();
        VLT_ASSERT(arg, "Arguments vector contains null pointer.");
        if (auto* optionT = dynamic_cast<Option<T>*>(arg))
            return { ConfigError{ ConfigErrorCode::None, "" }, optionT };

        return { configError(
                     ConfigErrorCode::WrongArgValueType,
                     "integer",
                     "option: "
                         + (arg->optShortName ? ("short-name: " + arg->optShortName.value()) : "")
                         + (arg->optLongName ? ("long-name: " + arg->optLongName.value()) : "")),
                 nullptr };
    }

    ConfigError addFlag(std::optional<std::string> const& optShortName,
                        std::optional<std::string> const& optLongName);

    ConfigError setFlag(std::string const& name /* either short or long name */);

    Command& addSubCommand(const std::string& name);

    void logConfigErr(ConfigError const& err);

    static std::pair<ConfigError, std::string> trimDashPrefixes(const std::string& name,
                                                                bool isShortName);

protected:
    std::string const m_name;
    std::vector<std::string> m_configErrMsgs;
    // Container all the args of the command
    std::vector<std::unique_ptr<Argument>> m_args;
    std::unordered_map<std::string, Command> m_subCommands;

    // Used for faster lookups only.
    // MUST ALWAYS BE SYNCHRONIZED WITH THE m_args!!!
    std::unordered_map<std::string_view, std::size_t> m_mapShortNameToIdx;
    std::unordered_map<std::string_view, std::size_t> m_mapLongNameToIdx;

private:
    std::pair<bool, std::size_t> findArgIdx(const std::optional<std::string>& optShortName,
                                            const std::optional<std::string>& optLongName);
};

struct Settings
{
};
} // namespace vlt::cli

#endif // UTIL_CLI_H
