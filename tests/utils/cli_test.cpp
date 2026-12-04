#include "cli.h"

#include <gtest/gtest.h>

#include <cstddef>
#include <optional>
#include <string>
#include <string_view>
#include <utility>

// ============================================================================
// Test utilities
// ============================================================================

namespace vlt::cli::test
{

class InspectableCommand : public Command
{
public:
    explicit InspectableCommand(std::string name)
        : Command(std::move(name))
    {
    }

    std::size_t argumentCount() const
    {
        return m_args.size();
    }

    Argument& argumentAt(const std::size_t index)
    {
        return *m_args.at(index);
    }

    const Argument& argumentAt(const std::size_t index) const
    {
        return *m_args.at(index);
    }

    std::optional<std::size_t> shortNameIndex(const std::string_view name) const
    {
        const auto it = m_mapShortNameToIdx.find(name);

        if (it == m_mapShortNameToIdx.end())
            return std::nullopt;

        return it->second;
    }

    std::optional<std::size_t> longNameIndex(const std::string_view name) const
    {
        const auto it = m_mapLongNameToIdx.find(name);

        if (it == m_mapLongNameToIdx.end())
            return std::nullopt;

        return it->second;
    }

    std::size_t subCommandCount() const
    {
        return m_subCommands.size();
    }

    std::size_t subCommandBucketCount() const
    {
        return m_subCommands.bucket_count();
    }

    void rehashSubCommands(const std::size_t count)
    {
        m_subCommands.rehash(count);
    }

    const Command* findSubCommand(const std::string& name) const
    {
        if (const auto it = m_subCommands.find(name); it != m_subCommands.end())
            return &it->second;

        return nullptr;
    }

    const std::vector<std::string>& configErrors() const
    {
        return m_configErrMsgs;
    }
};

} // namespace vlt::cli::test

// ============================================================================
// Argument tests
// ============================================================================

namespace vlt::cli
{

TEST(ArgumentTest, StoresShortAndLongNames)
{
    // GIVEN
    const std::optional<std::string> shortName = "-o";
    const std::optional<std::string> longName = "--output";

    // WHEN
    const Argument arg(shortName, longName);

    // THEN
    EXPECT_EQ(arg.optShortName, shortName);
    EXPECT_EQ(arg.optLongName, longName);
}

TEST(ArgumentTest, SupportsOnlyShortName)
{
    // WHEN
    const Argument arg(std::string{ "-o" }, std::nullopt);

    // THEN
    EXPECT_EQ(arg.optShortName, std::optional<std::string>{ "-o" });
    EXPECT_EQ(arg.optLongName, std::nullopt);
}

TEST(ArgumentTest, SupportsOnlyLongName)
{
    // WHEN
    const Argument arg(std::nullopt, std::string{ "--output" });

    // THEN
    EXPECT_EQ(arg.optShortName, std::nullopt);
    EXPECT_EQ(arg.optLongName, std::optional<std::string>{ "--output" });
}

// ============================================================================
// Option tests
// ============================================================================

TEST(OptionTest, StoresNamesAndValues)
{
    // GIVEN
    constexpr std::optional defaultValue = 10;
    constexpr std::optional userValue = 20;

    // WHEN
    const Option option(std::string{ "-o" }, std::string{ "--output" }, defaultValue, userValue);

    // THEN
    EXPECT_EQ(option.optShortName, std::optional<std::string>{ "-o" });
    EXPECT_EQ(option.optLongName, std::optional<std::string>{ "--output" });
    EXPECT_EQ(option.optDefaultValue, defaultValue);
    EXPECT_EQ(option.optUserValue, userValue);
}

TEST(OptionTest, SupportsMissingValues)
{
    // WHEN
    const Option<int> option(std::string{ "-o" }, std::string{ "--output" });

    // THEN
    EXPECT_EQ(option.optDefaultValue, std::nullopt);
    EXPECT_EQ(option.optUserValue, std::nullopt);
}

TEST(OptionTest, UserValueCanBeModified)
{
    // GIVEN
    Option option(std::string{ "-o" }, std::string{ "--output" }, std::optional<int>{ 10 });

    // WHEN
    option.optUserValue = 42;

    // THEN
    EXPECT_EQ(option.optDefaultValue, std::optional<int>{ 10 });
    EXPECT_EQ(option.optUserValue, std::optional<int>{ 42 });
}

// ============================================================================
// Flag tests
// ============================================================================

TEST(FlagTest, StoresNamesAndInitializesAsUnset)
{
    // WHEN
    const Flag flag(std::string{ "-v" }, std::string{ "--verbose" });

    // THEN
    EXPECT_EQ(flag.optShortName, std::optional<std::string>{ "-v" });
    EXPECT_EQ(flag.optLongName, std::optional<std::string>{ "--verbose" });
    EXPECT_FALSE(flag.isSet);
}

} // namespace vlt::cli

// ============================================================================
// Parameterized Option<T> tests
// ============================================================================

namespace vlt::cli::test
{

template<typename T>
struct OptionTestValues;

template<>
struct OptionTestValues<int>
{
    static int defaultValue()
    {
        return 10;
    }
    static int userValue()
    {
        return 20;
    }
};

template<>
struct OptionTestValues<long long>
{
    static long long defaultValue()
    {
        return 100LL;
    }
    static long long userValue()
    {
        return 200LL;
    }
};

template<>
struct OptionTestValues<double>
{
    static double defaultValue()
    {
        return 1.5;
    }
    static double userValue()
    {
        return 2.5;
    }
};

template<>
struct OptionTestValues<std::string>
{
    static std::string defaultValue()
    {
        return "default";
    }
    static std::string userValue()
    {
        return "user";
    }
};

using OptionValueTypes = ::testing::Types<int, long long, double, std::string>;

template<typename T>
class OptionTypeTest : public ::testing::Test
{
protected:
    InspectableCommand cmd{ "typed-option-test" };
};

TYPED_TEST_SUITE(OptionTypeTest, OptionValueTypes);

TYPED_TEST(OptionTypeTest, AddOptionSuccessfully)
{
    // GIVEN
    using T = TypeParam;

    constexpr std::string_view shortName = "-o";
    constexpr std::string_view longName = "--option";
    const T defaultValue = OptionTestValues<T>::defaultValue();
    const T userValue = OptionTestValues<T>::userValue();

    // WHEN
    const ConfigError err = this->cmd.template addOption<T>(std::string{ shortName },
                                                            std::string{ longName },
                                                            std::optional<T>{ defaultValue },
                                                            std::optional<T>{ userValue });

    // THEN
    ASSERT_EQ(err.code, ConfigErrorCode::None);
    ASSERT_EQ(this->cmd.argumentCount(), 1U);

    const auto* option = dynamic_cast<const Option<T>*>(&this->cmd.argumentAt(0));

    ASSERT_NE(option, nullptr);

    EXPECT_EQ(option->optShortName, std::optional<std::string>{ shortName });
    EXPECT_EQ(option->optLongName, std::optional<std::string>{ longName });
    EXPECT_EQ(option->optDefaultValue, std::optional<T>{ defaultValue });
    EXPECT_EQ(option->optUserValue, std::optional<T>{ userValue });
}

TYPED_TEST(OptionTypeTest, AddOptionWithoutValues)
{
    constexpr std::string_view shortName = "-o";
    constexpr std::string_view longName = "--option";

    // WHEN
    const ConfigError err = this->cmd.template addOption<TypeParam>(std::string{ shortName },
                                                                    std::string{ longName });

    // THEN
    ASSERT_EQ(err.code, ConfigErrorCode::None);
    ASSERT_EQ(this->cmd.argumentCount(), 1U);

    const auto* option = dynamic_cast<const Option<TypeParam>*>(&this->cmd.argumentAt(0));

    ASSERT_NE(option, nullptr);

    EXPECT_EQ(option->optShortName, std::optional<std::string>{ shortName });
    EXPECT_EQ(option->optLongName, std::optional<std::string>{ longName });
    EXPECT_EQ(option->optDefaultValue, std::nullopt);
    EXPECT_EQ(option->optUserValue, std::nullopt);
}

TYPED_TEST(OptionTypeTest, RegistersNamesInLookupMaps)
{
    constexpr std::string_view shortName = "-o";
    constexpr std::string_view longName = "--option";

    // WHEN
    const ConfigError err = this->cmd.template addOption<TypeParam>(std::string{ shortName },
                                                                    std::string{ longName });

    // THEN
    ASSERT_EQ(err.code, ConfigErrorCode::None);

    EXPECT_EQ(this->cmd.shortNameIndex(shortName), std::optional<std::size_t>{ 0 });
    EXPECT_EQ(this->cmd.longNameIndex(longName), std::optional<std::size_t>{ 0 });
}

} // namespace vlt::cli::test

// ============================================================================
// Parameterized option-name tests
// ============================================================================

namespace vlt::cli::test
{

struct OptionNames
{
    std::optional<std::string> shortName;
    std::optional<std::string> longName;
};

class OptionNamesTest : public ::testing::TestWithParam<OptionNames>
{
protected:
    InspectableCommand cmd{ "option-name-test" };
};

TEST_P(OptionNamesTest, AddOptionSuccessfully)
{
    // GIVEN
    const auto& params = GetParam();
    constexpr auto defaultValue = std::optional{ 10 };
    constexpr auto userValue = std::optional{ 20 };

    // WHEN
    const ConfigError err
        = cmd.addOption<int>(params.shortName, params.longName, defaultValue, userValue);

    // THEN
    ASSERT_EQ(err.code, ConfigErrorCode::None);
    ASSERT_EQ(cmd.argumentCount(), 1U);

    const auto* option = dynamic_cast<const Option<int>*>(&cmd.argumentAt(0));

    ASSERT_NE(option, nullptr);

    EXPECT_EQ(option->optShortName, params.shortName);
    EXPECT_EQ(option->optLongName, params.longName);
    EXPECT_EQ(option->optDefaultValue, defaultValue);
    EXPECT_EQ(option->optUserValue, userValue);

    if (params.shortName)
    {
        EXPECT_EQ(cmd.shortNameIndex(*params.shortName), std::optional<std::size_t>{ 0 });
    }

    if (params.longName)
    {
        EXPECT_EQ(cmd.longNameIndex(*params.longName), std::optional<std::size_t>{ 0 });
    }
}

INSTANTIATE_TEST_SUITE_P(ValidOptionNames,
                         OptionNamesTest,
                         ::testing::Values(OptionNames{ std::string{ "-o" },
                                                        std::string{ "--output" } },
                                           OptionNames{ std::string{ "-o" }, std::nullopt },
                                           OptionNames{ std::nullopt, std::string{ "--output" } }));

} // namespace vlt::cli::test

// ============================================================================
// Command tests
// ============================================================================

namespace vlt::cli::test
{
class CommandTest : public ::testing::Test
{
protected:
    InspectableCommand cmd{ "command-test" };
};

// ----------------------------------------------------------------------------
// addOption()
// ----------------------------------------------------------------------------

TEST_F(CommandTest, AddOptionSuccessfully)
{
    // WHEN
    const ConfigError err = cmd.addOption<int>(std::string{ "-o" },
                                               std::string{ "--output" },
                                               std::optional<int>{ 10 });

    // THEN
    EXPECT_EQ(err.code, ConfigErrorCode::None);
    EXPECT_EQ(cmd.argumentCount(), 1U);
}

TEST_F(CommandTest, AddMultipleOptionsSuccessfully)
{
    // WHEN
    ASSERT_EQ(cmd.addOption<int>("-i", "--input").code, ConfigErrorCode::None);

    ASSERT_EQ(cmd.addOption<std::string>("-o", "--output").code, ConfigErrorCode::None);

    ASSERT_EQ(cmd.addOption<double>("-p", "--precision").code, ConfigErrorCode::None);

    // THEN
    EXPECT_EQ(cmd.argumentCount(), 3U);

    EXPECT_EQ(cmd.shortNameIndex("-i"), std::optional<std::size_t>{ 0 });
    EXPECT_EQ(cmd.shortNameIndex("-o"), std::optional<std::size_t>{ 1 });
    EXPECT_EQ(cmd.shortNameIndex("-p"), std::optional<std::size_t>{ 2 });

    EXPECT_EQ(cmd.longNameIndex("--input"), std::optional<std::size_t>{ 0 });
    EXPECT_EQ(cmd.longNameIndex("--output"), std::optional<std::size_t>{ 1 });
    EXPECT_EQ(cmd.longNameIndex("--precision"), std::optional<std::size_t>{ 2 });
}

TEST_F(CommandTest, AddOptionRejectsDuplicateShortName)
{
    // GIVEN
    ASSERT_EQ(cmd.addOption<int>("-o", "--output").code, ConfigErrorCode::None);

    // WHEN
    const ConfigError err = cmd.addOption<int>("-o", "--other");

    // THEN
    EXPECT_EQ(err.code, ConfigErrorCode::ArgExists);
    EXPECT_EQ(cmd.argumentCount(), 1U);
}

TEST_F(CommandTest, AddOptionRejectsDuplicateLongName)
{
    // GIVEN
    ASSERT_EQ(cmd.addOption<int>("-o", "--output").code, ConfigErrorCode::None);

    // WHEN
    const ConfigError err = cmd.addOption<int>("-x", "--output");

    // THEN
    EXPECT_EQ(err.code, ConfigErrorCode::ArgExists);
    EXPECT_EQ(cmd.argumentCount(), 1U);
}

TEST_F(CommandTest, AddOptionDoesNotModifyExistingOptionOnDuplicate)
{
    // GIVEN
    constexpr auto defaultValue = std::optional{ 10 };
    constexpr auto userValue = std::optional{ 20 };
    ASSERT_EQ(cmd.addOption<int>("-o", "--output", defaultValue, userValue).code,
              ConfigErrorCode::None);

    // WHEN
    const ConfigError err = cmd.addOption<double>("-o", "--another", std::optional{ 1.5 });

    // THEN
    EXPECT_EQ(err.code, ConfigErrorCode::ArgExists);
    ASSERT_EQ(cmd.argumentCount(), 1U);

    const auto* option = dynamic_cast<const Option<int>*>(&cmd.argumentAt(0));

    ASSERT_NE(option, nullptr);

    EXPECT_EQ(option->optDefaultValue, defaultValue);
    EXPECT_EQ(option->optUserValue, userValue);
}

// ----------------------------------------------------------------------------
// setOptionValue()
// ----------------------------------------------------------------------------

TEST_F(CommandTest, SetOptionValueByShortName)
{
    // GIVEN
    ASSERT_EQ(cmd.addOption<int>("-o", "--output", std::optional<int>{ 10 }).code,
              ConfigErrorCode::None);

    // WHEN
    const ConfigError err = cmd.setOptionValue<int>("-o", 42);

    // THEN
    EXPECT_EQ(err.code, ConfigErrorCode::None);

    const auto* option = dynamic_cast<const Option<int>*>(&cmd.argumentAt(0));

    ASSERT_NE(option, nullptr);

    EXPECT_EQ(option->optDefaultValue, std::optional<int>{ 10 });
    EXPECT_EQ(option->optUserValue, std::optional<int>{ 42 });
}

TEST_F(CommandTest, SetOptionValueByLongName)
{
    // GIVEN
    ASSERT_EQ(cmd.addOption<int>("-o", "--output", std::optional<int>{ 10 }).code,
              ConfigErrorCode::None);

    // WHEN
    const ConfigError err = cmd.setOptionValue<int>("--output", 42);

    // THEN
    EXPECT_EQ(err.code, ConfigErrorCode::None);

    const auto* option = dynamic_cast<const Option<int>*>(&cmd.argumentAt(0));

    ASSERT_NE(option, nullptr);
    EXPECT_EQ(option->optUserValue, std::optional<int>{ 42 });
}

TEST_F(CommandTest, SetOptionValueWithoutDefaultValue)
{
    // GIVEN
    ASSERT_EQ(cmd.addOption<int>("-o", "--output").code, ConfigErrorCode::None);

    // WHEN
    const ConfigError err = cmd.setOptionValue<int>("-o", 42);

    // THEN
    EXPECT_EQ(err.code, ConfigErrorCode::None);

    const auto* option = dynamic_cast<const Option<int>*>(&cmd.argumentAt(0));

    ASSERT_NE(option, nullptr);

    EXPECT_EQ(option->optDefaultValue, std::nullopt);
    EXPECT_EQ(option->optUserValue, std::optional<int>{ 42 });
}

TEST_F(CommandTest, SetOptionValueReturnsArgNotFoundForUnknownName)
{
    // GIVEN
    ASSERT_EQ(cmd.addOption<int>("-o", "--output").code, ConfigErrorCode::None);

    // WHEN
    const ConfigError err = cmd.setOptionValue<int>("--unknown", 42);

    // THEN
    EXPECT_EQ(err.code, ConfigErrorCode::ArgNotFound);
}

TEST_F(CommandTest, SetOptionValueRejectsWrongValueType)
{
    // GIVEN
    ASSERT_EQ(cmd.addOption<int>("-o", "--output").code, ConfigErrorCode::None);

    // WHEN
    const ConfigError err = cmd.setOptionValue<double>("--output", 3.14);

    // THEN
    EXPECT_EQ(err.code, ConfigErrorCode::WrongArgValueType);

    const auto* option = dynamic_cast<const Option<int>*>(&cmd.argumentAt(0));

    ASSERT_NE(option, nullptr);
    EXPECT_EQ(option->optUserValue, std::nullopt);
}

// ----------------------------------------------------------------------------
// getConcreteOption<T>()
// ----------------------------------------------------------------------------

TEST_F(CommandTest, GetConcreteOptionReturnsCorrectType)
{
    // GIVEN
    ASSERT_EQ(cmd.addOption<int>("-o", "--output", std::optional<int>{ 10 }).code,
              ConfigErrorCode::None);

    // WHEN
    auto [err, option] = cmd.getConcreteOption<int>(0);

    // THEN
    EXPECT_EQ(err.code, ConfigErrorCode::None);
    ASSERT_NE(option, nullptr);

    EXPECT_EQ(option->optDefaultValue, std::optional<int>{ 10 });
}

TEST_F(CommandTest, GetConcreteOptionRejectsWrongType)
{
    // GIVEN
    ASSERT_EQ(cmd.addOption<int>("-o", "--output").code, ConfigErrorCode::None);

    // WHEN
    auto [err, option] = cmd.getConcreteOption<double>(0);

    // THEN
    EXPECT_EQ(err.code, ConfigErrorCode::WrongArgValueType);
    EXPECT_EQ(option, nullptr);
}

TEST_F(CommandTest, GetConcreteOptionRejectsFlag)
{
    // GIVEN
    ASSERT_EQ(cmd.addFlag("-v", "--verbose").code, ConfigErrorCode::None);

    // WHEN
    auto [err, option] = cmd.getConcreteOption<int>(0);

    // THEN
    EXPECT_EQ(err.code, ConfigErrorCode::WrongArgValueType);
    EXPECT_EQ(option, nullptr);
}

// ----------------------------------------------------------------------------
// Lookup map lifetime and synchronization
// ----------------------------------------------------------------------------

TEST_F(CommandTest, LookupMapsRemainValidAfterCallerNamesGoOutOfScope)
{
    // GIVEN / WHEN
    constexpr int optionCount = 100;

    for (int i = 0; i < optionCount; ++i)
    {
        // These strings are destroyed at the end of each iteration.
        const std::string shortName = "-o" + std::to_string(i);
        const std::string longName = "--option" + std::to_string(i);

        const ConfigError err = cmd.addOption<int>(shortName, longName);

        ASSERT_EQ(err.code, ConfigErrorCode::None);
    }

    // THEN
    ASSERT_EQ(cmd.argumentCount(), static_cast<std::size_t>(optionCount));

    for (int i = 0; i < optionCount; ++i)
    {
        const std::string shortName = "-o" + std::to_string(i);
        const std::string longName = "--option" + std::to_string(i);

        EXPECT_EQ(cmd.shortNameIndex(shortName),
                  std::optional<std::size_t>{ static_cast<std::size_t>(i) });

        EXPECT_EQ(cmd.longNameIndex(longName),
                  std::optional<std::size_t>{ static_cast<std::size_t>(i) });
    }
}

} // namespace vlt::cli::test

// ============================================================================
// Flag registration and manipulation tests
// ============================================================================

namespace vlt::cli::test
{

class FlagCommandTest : public ::testing::Test
{
protected:
    InspectableCommand cmd{ "flag-test" };
};

TEST_F(FlagCommandTest, AddFlagSuccessfully)
{
    // WHEN
    const ConfigError err = cmd.addFlag("-v", "--verbose");

    // THEN
    ASSERT_EQ(err.code, ConfigErrorCode::None);
    ASSERT_EQ(cmd.argumentCount(), 1U);

    const auto* flag = dynamic_cast<const Flag*>(&cmd.argumentAt(0));

    ASSERT_NE(flag, nullptr);

    EXPECT_EQ(flag->optShortName, std::optional<std::string>{ "-v" });
    EXPECT_EQ(flag->optLongName, std::optional<std::string>{ "--verbose" });
    EXPECT_FALSE(flag->isSet);
}

TEST_F(FlagCommandTest, SetFlagByShortName)
{
    // GIVEN
    ASSERT_EQ(cmd.addFlag("-v", "--verbose").code, ConfigErrorCode::None);

    // WHEN
    const ConfigError err = cmd.setFlag("-v");

    // THEN
    EXPECT_EQ(err.code, ConfigErrorCode::None);

    const auto* flag = dynamic_cast<const Flag*>(&cmd.argumentAt(0));

    ASSERT_NE(flag, nullptr);
    EXPECT_TRUE(flag->isSet);
}

TEST_F(FlagCommandTest, SetFlagByLongName)
{
    // GIVEN
    ASSERT_EQ(cmd.addFlag("-v", "--verbose").code, ConfigErrorCode::None);

    // WHEN
    const ConfigError err = cmd.setFlag("--verbose");

    // THEN
    EXPECT_EQ(err.code, ConfigErrorCode::None);

    const auto* flag = dynamic_cast<const Flag*>(&cmd.argumentAt(0));

    ASSERT_NE(flag, nullptr);
    EXPECT_TRUE(flag->isSet);
}

TEST_F(FlagCommandTest, SetFlagIsIdempotent)
{
    // GIVEN
    ASSERT_EQ(cmd.addFlag("-v", "--verbose").code, ConfigErrorCode::None);

    // WHEN
    ASSERT_EQ(cmd.setFlag("-v").code, ConfigErrorCode::None);

    const ConfigError secondErr = cmd.setFlag("-v");

    // THEN
    EXPECT_EQ(secondErr.code, ConfigErrorCode::None);

    const auto* flag = dynamic_cast<const Flag*>(&cmd.argumentAt(0));

    ASSERT_NE(flag, nullptr);
    EXPECT_TRUE(flag->isSet);
}

TEST_F(FlagCommandTest, SetFlagReturnsArgNotFoundForUnknownName)
{
    // GIVEN
    ASSERT_EQ(cmd.addFlag("-v", "--verbose").code, ConfigErrorCode::None);

    // WHEN
    const ConfigError err = cmd.setFlag("--unknown");

    // THEN
    EXPECT_EQ(err.code, ConfigErrorCode::ArgNotFound);
}

TEST_F(FlagCommandTest, AddFlagRejectsDuplicateShortName)
{
    // GIVEN
    ASSERT_EQ(cmd.addFlag("-v", "--verbose").code, ConfigErrorCode::None);

    // WHEN
    const ConfigError err = cmd.addFlag("-v", "--version");

    // THEN
    EXPECT_EQ(err.code, ConfigErrorCode::ArgExists);
    EXPECT_EQ(cmd.argumentCount(), 1U);
}

TEST_F(FlagCommandTest, AddFlagRejectsDuplicateLongName)
{
    // GIVEN
    ASSERT_EQ(cmd.addFlag("-v", "--verbose").code, ConfigErrorCode::None);

    // WHEN
    const ConfigError err = cmd.addFlag("-V", "--verbose");

    // THEN
    EXPECT_EQ(err.code, ConfigErrorCode::ArgExists);
    EXPECT_EQ(cmd.argumentCount(), 1U);
}

TEST_F(FlagCommandTest, SetOptionValueOnFlagReturnsWrongType)
{
    // GIVEN
    ASSERT_EQ(cmd.addFlag("-v", "--verbose").code, ConfigErrorCode::None);

    // WHEN
    const ConfigError err = cmd.setOptionValue<int>("--verbose", 10);

    // THEN
    EXPECT_EQ(err.code, ConfigErrorCode::WrongArgValueType);
}

} // namespace vlt::cli::test

// ============================================================================
// Subcommand tests
// ============================================================================

namespace vlt::cli::test
{

class SubCommandTest : public ::testing::Test
{
protected:
    InspectableCommand cmd{ "subcommand-test" };
};

TEST_F(SubCommandTest, AddSubCommandSuccessfully)
{
    // WHEN
    Command& subCommand = cmd.addSubCommand("build");

    // THEN
    EXPECT_EQ(cmd.subCommandCount(), 1U);
    EXPECT_EQ(cmd.findSubCommand("build"), &subCommand);
}

TEST_F(SubCommandTest, AddMultipleSubCommands)
{
    // WHEN
    Command& build = cmd.addSubCommand("build");
    Command& clean = cmd.addSubCommand("clean");
    Command& install = cmd.addSubCommand("install");

    // THEN
    EXPECT_EQ(cmd.subCommandCount(), 3U);

    EXPECT_EQ(cmd.findSubCommand("build"), &build);
    EXPECT_EQ(cmd.findSubCommand("clean"), &clean);
    EXPECT_EQ(cmd.findSubCommand("install"), &install);
}

TEST_F(SubCommandTest, ReturnedReferenceSurvivesRehash)
{
    // GIVEN
    Command& build = cmd.addSubCommand("build");
    Command* const originalAddress = &build;

    const std::size_t originalBucketCount = cmd.subCommandBucketCount();

    // WHEN
    cmd.rehashSubCommands(originalBucketCount + 1000);

    // THEN
    EXPECT_EQ(&build, originalAddress);
    EXPECT_EQ(cmd.findSubCommand("build"), originalAddress);
}

TEST_F(SubCommandTest, NewlyAddedSubCommandsAreFindable)
{
    // WHEN
    for (int i = 0; i < 10; ++i)
    {
        cmd.addSubCommand("command-" + std::to_string(i));
    }

    // THEN
    EXPECT_EQ(cmd.subCommandCount(), 10U);

    for (int i = 0; i < 10; ++i)
    {
        EXPECT_NE(cmd.findSubCommand("command-" + std::to_string(i)), nullptr);
    }
}

} // namespace vlt::cli::test

// ============================================================================
// Configuration error tests
// ============================================================================

namespace vlt::cli
{

TEST(ConfigErrorTest, DefaultConstructionRepresentsNoError)
{
    // WHEN
    const ConfigError err{};

    // THEN
    EXPECT_EQ(err.code, ConfigErrorCode::None);
    EXPECT_TRUE(err.msg.empty());
}

TEST(ConfigErrorTest, CreatesFormattedErrorMessage)
{
    // WHEN
    const ConfigError err = configError(ConfigErrorCode::ArgNotFound, "Option", "--output");

    // THEN
    EXPECT_EQ(err.code, ConfigErrorCode::ArgNotFound);
    EXPECT_EQ(err.msg, "Option not found by: --output.\n");
}

} // namespace vlt::cli

// ============================================================================
// Configuration error logging tests
// ============================================================================

namespace vlt::cli::test
{

TEST(ConfigErrorLoggingTest, LogsSingleError)
{
    // GIVEN
    InspectableCommand cmd{ "logging-test" };

    const ConfigError err{ ConfigErrorCode::InvalidArgName, "Invalid argument name.\n" };

    // WHEN
    cmd.logConfigErr(err);

    // THEN
    ASSERT_EQ(cmd.configErrors().size(), 1U);
    EXPECT_EQ(cmd.configErrors().front(), err.msg);
}

TEST(ConfigErrorLoggingTest, LogsMultipleErrors)
{
    // GIVEN
    InspectableCommand cmd{ "logging-test" };

    const ConfigError first{ ConfigErrorCode::InvalidArgName, "First error.\n" };

    const ConfigError second{ ConfigErrorCode::InvalidArgNamePrefix, "Second error.\n" };

    // WHEN
    cmd.logConfigErr(first);
    cmd.logConfigErr(second);

    // THEN
    ASSERT_EQ(cmd.configErrors().size(), 2U);

    EXPECT_EQ(cmd.configErrors()[0], first.msg);
    EXPECT_EQ(cmd.configErrors()[1], second.msg);
}

} // namespace vlt::cli::test

// ============================================================================
// Argument name normalization tests
// ============================================================================

namespace vlt::cli::test
{

struct TrimPrefixTestParams
{
    std::string input;
    bool isShortName;
    ConfigErrorCode expectedError;
    std::string expectedName;
};

class TrimPrefixTest : public ::testing::TestWithParam<TrimPrefixTestParams>
{
};

TEST_P(TrimPrefixTest, TrimsOrRejectsPrefix)
{
    // GIVEN
    const auto& params = GetParam();

    // WHEN
    auto [err, name] = Command::trimDashPrefixes(params.input, params.isShortName);

    // THEN
    EXPECT_EQ(err.code, params.expectedError);

    if (err.code == ConfigErrorCode::None)
    {
        EXPECT_EQ(name, params.expectedName);
    }
}

INSTANTIATE_TEST_SUITE_P(
    NamePrefixes,
    TrimPrefixTest,
    ::testing::Values(
        TrimPrefixTestParams{ "-o", true, ConfigErrorCode::None, "o" },
        TrimPrefixTestParams{ "--output", false, ConfigErrorCode::None, "output" },
        TrimPrefixTestParams{ "--output", true, ConfigErrorCode::InvalidArgNamePrefix, "" },
        TrimPrefixTestParams{ "-output", false, ConfigErrorCode::InvalidArgNamePrefix, "" },
        TrimPrefixTestParams{ "-o", false, ConfigErrorCode::InvalidArgNamePrefix, "" },

        // names prefixed with no dashes should be ignored
        TrimPrefixTestParams{ "output", false, ConfigErrorCode::None, "output" },
        TrimPrefixTestParams{ "o", false, ConfigErrorCode::None, "o" },
        TrimPrefixTestParams{ "output", true, ConfigErrorCode::None, "output" },
        TrimPrefixTestParams{ "o", true, ConfigErrorCode::None, "o" }));

} // namespace vlt::cli::test