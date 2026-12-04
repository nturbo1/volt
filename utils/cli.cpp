#include "cli.h"
#include "vlt_assert.h"
#include "vlt_string.h"

#include <cstdio>
#include <memory>
#include <string>
#include <utility>

namespace vlt::cli
{
Argument::Argument(std::optional<std::string> shortName, std::optional<std::string> longName)
    : optShortName(std::move(shortName))
    , optLongName(std::move(longName))
{
    VLT_ASSERT(shortName || longName);
}

Flag::Flag(std::optional<std::string> shortName, std::optional<std::string> longName)
    : Argument(shortName, longName)
{
}

Command::Command(std::string name)
    : m_name(std::move(name))
{
}

ConfigError Command::addFlag(std::optional<std::string> const& optShortName,
                             std::optional<std::string> const& optLongName)
{
    VLT_ASSERT(optShortName || optLongName);

    if (optShortName)
    {
        if (const auto [flagIsFoundByShortName, flagIdx] = findArgIdx(optShortName, std::nullopt);
            flagIsFoundByShortName)
        {
            return configError(ConfigErrorCode::ArgExists,
                               "Flag",
                               (optShortName ? "short-name: " + optShortName.value() : ""));
        }
    }
    if (optLongName)
    {
        if (const auto [flagIsFoundByLongName, flagIdx] = findArgIdx(std::nullopt, optLongName);
            flagIsFoundByLongName)
        {
            return configError(ConfigErrorCode::ArgExists,
                               "Flag",
                               (optLongName ? "long-name: " + optLongName.value() : ""));
        }
    }

    m_args.push_back(std::make_unique<Flag>(optShortName, optLongName));
    const auto argIdx{ m_args.size() - 1 };
    const Argument* arg = m_args[argIdx].get();
    if (optShortName)
        m_mapShortNameToIdx[arg->optShortName.value()] = argIdx;
    if (optLongName)
        m_mapLongNameToIdx[arg->optLongName.value()] = argIdx;

    return ConfigError{};
}

ConfigError Command::setFlag(std::string const& name /* either short or long name */)
{
    auto flagSearchRes = findArgIdx(name, std::nullopt);
    if (!flagSearchRes.first)
        // search by the long name if not found by the short name
        flagSearchRes = findArgIdx(std::nullopt, name);
    if (!flagSearchRes.first) // if not found either by short name or long name
        return configError(ConfigErrorCode::ArgNotFound, "Flag", "name = " + name);

    VLT_DASSERT(flagSearchRes.first && flagSearchRes.second < m_args.size());
    auto* arg = m_args[flagSearchRes.second].get();
    VLT_ASSERT(arg);
    if (auto* flag = dynamic_cast<Flag*>(arg))
    {
        flag->isSet = true;
        return ConfigError{};
    }

    return configError(ConfigErrorCode::ArgNotFound, "Flag", "name = " + name);
}

Command& Command::addSubCommand(const std::string& name)
{
    const auto [cmdIt, inserted] = m_subCommands.insert({ name, Command(name) });
    return cmdIt->second;
}

void Command::logConfigErr(const ConfigError& err)
{
    if (!err.msg.empty())
        m_configErrMsgs.push_back(err.msg);
    else
        VLT_DASSERT(false);
}

// Should match both names if they both exist for an argument to be found.
std::pair<bool, std::size_t> Command::findArgIdx(const std::optional<std::string>& optShortName,
                                                 const std::optional<std::string>& optLongName)
{
    VLT_ASSERT(optShortName || optLongName, neitherShortNorLongNameProvidedErrMsg);

    std::pair<bool, std::size_t> res{ false, 0 };
    if (optShortName)
    {
        if (const auto shortNameIt = m_mapShortNameToIdx.find(optShortName.value());
            shortNameIt != m_mapShortNameToIdx.end())
        {
            res.first = true;
            res.second = shortNameIt->second;
        }
        else
        {
            return { false, 0 };
        }
    }
    if (optLongName)
    {
        if (const auto longNameIt = m_mapLongNameToIdx.find(optLongName.value());
            longNameIt != m_mapLongNameToIdx.end())
        {
            const auto foundArgIdx{ longNameIt->second };
            VLT_ASSERT(!(res.first) || (res.second == foundArgIdx),
                       "Argument indices by the short name and long name don't match!");
            res.first = true;
            res.second = foundArgIdx;
        }
        else
        {
            return { false, 0 };
        }
    }
    VLT_DASSERT(res.first); // the argument must be found or the function must have returned by now.

    return res;
}

std::pair<ConfigError, std::string> Command::trimDashPrefixes(const std::string& name,
                                                              const bool isShortName = true)
{
    if (name.empty() || name[0] != '-')
        // TODO: Should empty name be considered invalid?
        return std::make_pair(ConfigError{}, name);
    // then !name.empty() && name[0] == '-'

    if (name.size() < 2)
        return std::make_pair(configError(ConfigErrorCode::InvalidArgNamePrefix, name), "");

    VLT_DASSERT(name[0] == '-');
    if (name[1] == '-')
    {
        if (isShortName)
            return std::make_pair(configError(ConfigErrorCode::InvalidArgNamePrefix,
                                              "'" + name + "' for a short name."),
                                  "");

        VLT_DASSERT(name.size() >= 2);
        if (name.size() == 2)
            return std::make_pair(configError(ConfigErrorCode::InvalidArgNamePrefix, name), "");

        return std::make_pair(ConfigError{}, name.substr(2, name.size() - 2));
    }

    if (!isShortName) // if long name
        return std::make_pair(
            configError(ConfigErrorCode::InvalidArgNamePrefix, "'" + name + "' for a long name."),
            "");

    return std::make_pair(ConfigError{}, name.substr(1, name.size() - 1));
}

} // namespace vli::cli
