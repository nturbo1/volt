#include <gtest/gtest.h>

#include "cli.h"

#include <cstdlib>
#include <iostream>
#include <optional>
#include <utility>
#include <variant>

using namespace vlt::utils::cli;

class UtilsCliTest : public testing::Test
{
};

//////////////////////////////////////////////////////////////////////////////////////////
/// CLI configuration tests
//////////////////////////////////////////////////////////////////////////////////////////

TEST(UtilsCliTest, WhenAddExistingArg_ThenReturnArgExistsBySingleDashNameAndNotOverrideArgValues)
{
    RootCommand rootCommand("root");
    ConfigError err{ ConfigError::None };
    err = rootCommand.addArg("-o1", "--option1", 1);
    ASSERT_TRUE(err == ConfigError::None);

    err = rootCommand.addArg("-o1", std::nullopt, 2);
    EXPECT_TRUE(err == ConfigError::ArgExistsBySingleDashName);
    err = ConfigError::None;
    err = rootCommand.addArg("-o1", "--option1", 2);
    EXPECT_TRUE(err == ConfigError::ArgExistsBySingleDashName);
    err = ConfigError::None;
    err = rootCommand.addArg("-o1", "--option1Diff", 2);
    EXPECT_TRUE(err == ConfigError::ArgExistsBySingleDashName);
    err = ConfigError::None;
    err = rootCommand.addArg(std::nullopt, "--option1", 2);
    EXPECT_TRUE(err == ConfigError::ArgExistsByDoubleDashName);
    err = ConfigError::None;
    err = rootCommand.addArg("-o2", "--option1", 2);
    EXPECT_TRUE(err == ConfigError::ArgExistsByDoubleDashName);
}

// TODO: Parameterize this test
TEST(UtilsCliTest, WhenAddUniqueArg_ThenReturnNoErrorAndAddArgs)
{
    RootCommand rootCommand("root");
    long long o1Value{ 1 };
    const std::string o1SingleDashName{ "-o1" };
    const std::string o1DoubleDashName{ "--option1" };
    long long o2Value{ 2 };
    const std::string o2SingleDashName{ "-o2" };
    const std::string o2DoubleDashName{ "--option2" };
    long long o3Value{ 3 };
    const std::string o3SingleDashName{ "-o3" };
    const std::string o3DoubleDashName{ "--option3" };
    long long o4Value{ 4 };
    const std::string o4SingleDashName{ "-o4" };
    const std::string o4DoubleDashName{ "--option4" };

    ConfigError err{ ConfigError::None };
    err = rootCommand.addArg(o1SingleDashName, o1DoubleDashName, o1Value);
    ASSERT_TRUE(err == ConfigError::None);
    err = rootCommand.addArg(o2SingleDashName, o2DoubleDashName, o2Value);
    ASSERT_TRUE(err == ConfigError::None);
    err = rootCommand.addArg(o3SingleDashName, o3DoubleDashName, o3Value);
    ASSERT_TRUE(err == ConfigError::None);
    err = rootCommand.addArg(o4SingleDashName, o4DoubleDashName, o4Value);
    ASSERT_TRUE(err == ConfigError::None);

    const auto testResOfGetArgForExistgingArg
        = [&rootCommand](const std::string& singleDashName /* MUST HAVE A NON-EMPTY VALUE */,
                         const std::string& doubleDashName /* MUST HAVE A NON-EMPTY VALUE */,
                         const long long expectedDefaultValue)
    {
        const auto resOfGetArgBySingleDashName{ rootCommand.getArg(singleDashName, std::nullopt) };
        ASSERT_TRUE(resOfGetArgBySingleDashName.first == ConfigError::None);
        const auto resOfGetArgByDoubleDashName{ rootCommand.getArg(std::nullopt, doubleDashName) };
        ASSERT_TRUE(resOfGetArgByDoubleDashName.first == ConfigError::None);
        const auto resOfGetArgBySingleAndDoubleDashName{ rootCommand.getArg(singleDashName,
                                                                            doubleDashName) };
        ASSERT_TRUE(resOfGetArgBySingleAndDoubleDashName.first == ConfigError::None);

        EXPECT_TRUE(resOfGetArgBySingleDashName.second == resOfGetArgByDoubleDashName.second);
        EXPECT_TRUE(resOfGetArgBySingleDashName.second
                    == resOfGetArgBySingleAndDoubleDashName.second);
        EXPECT_TRUE(resOfGetArgByDoubleDashName.second
                    == resOfGetArgBySingleAndDoubleDashName.second);

        ASSERT_TRUE(resOfGetArgBySingleDashName.second.singleDashName);
        EXPECT_TRUE(resOfGetArgBySingleDashName.second.singleDashName.value() == singleDashName);
        ASSERT_TRUE(resOfGetArgBySingleDashName.second.doubleDashName);
        EXPECT_TRUE(resOfGetArgBySingleDashName.second.doubleDashName.value() == doubleDashName);
        ASSERT_TRUE(resOfGetArgByDoubleDashName.second.singleDashName);
        EXPECT_TRUE(resOfGetArgByDoubleDashName.second.singleDashName.value() == singleDashName);
        ASSERT_TRUE(resOfGetArgByDoubleDashName.second.doubleDashName);
        EXPECT_TRUE(resOfGetArgByDoubleDashName.second.doubleDashName.value() == doubleDashName);
        ASSERT_TRUE(resOfGetArgBySingleAndDoubleDashName.second.singleDashName);
        EXPECT_TRUE(resOfGetArgBySingleAndDoubleDashName.second.singleDashName.value()
                    == singleDashName);
        ASSERT_TRUE(resOfGetArgBySingleAndDoubleDashName.second.doubleDashName);
        EXPECT_TRUE(resOfGetArgBySingleAndDoubleDashName.second.doubleDashName.value()
                    == doubleDashName);

        ASSERT_TRUE(resOfGetArgBySingleDashName.second.defaultValue);
        ASSERT_TRUE(std::holds_alternative<long long>(
            resOfGetArgBySingleDashName.second.defaultValue.value()));
        ASSERT_TRUE(resOfGetArgByDoubleDashName.second.defaultValue);
        ASSERT_TRUE(std::holds_alternative<long long>(
            resOfGetArgByDoubleDashName.second.defaultValue.value()));
        ASSERT_TRUE(resOfGetArgBySingleAndDoubleDashName.second.defaultValue);
        ASSERT_TRUE(std::holds_alternative<long long>(
            resOfGetArgBySingleAndDoubleDashName.second.defaultValue.value()));
        EXPECT_TRUE(std::get<long long>(resOfGetArgBySingleDashName.second.defaultValue.value())
                    == expectedDefaultValue);
        EXPECT_TRUE(std::get<long long>(resOfGetArgByDoubleDashName.second.defaultValue.value())
                    == expectedDefaultValue);
        EXPECT_TRUE(
            std::get<long long>(resOfGetArgBySingleAndDoubleDashName.second.defaultValue.value())
            == expectedDefaultValue);
    };

    testResOfGetArgForExistgingArg(o1SingleDashName, o1DoubleDashName, o1Value);
    testResOfGetArgForExistgingArg(o2SingleDashName, o2DoubleDashName, o2Value);
    testResOfGetArgForExistgingArg(o3SingleDashName, o3DoubleDashName, o3Value);
    testResOfGetArgForExistgingArg(o4SingleDashName, o4DoubleDashName, o4Value);
}

TEST(UtilsCliTest, WhenAddSubCommand_ThenAddSubCommandAndReturnCorrectSubCommand)
{
    RootCommand rootCommand("root");
    const std::string subCommand1Name{ "subCmd1" };
    const std::string subCommand2Name{ "subCmd2" };
    const std::string subCommand3Name{ "subCmd3" };
    const std::string subCommand4Name{ "subCmd4" };

    const SubCommand& subCmd1{ rootCommand.addSubCommand(subCommand1Name) };
    ASSERT_TRUE(subCmd1.name() == subCommand1Name);
    const SubCommand& subCmd2{ rootCommand.addSubCommand(subCommand2Name) };
    ASSERT_TRUE(subCmd2.name() == subCommand2Name);
    const SubCommand& subCmd3{ rootCommand.addSubCommand(subCommand3Name) };
    ASSERT_TRUE(subCmd3.name() == subCommand3Name);
    const SubCommand& subCmd4{ rootCommand.addSubCommand(subCommand4Name) };
    ASSERT_TRUE(subCmd4.name() == subCommand4Name);

    const SubCommand* subCmd1Ptr{ rootCommand.findSubCommandByName(subCommand1Name) };
    EXPECT_TRUE(subCmd1.name() == subCmd1Ptr->name());
    const SubCommand* subCmd2Ptr{ rootCommand.findSubCommandByName(subCommand2Name) };
    EXPECT_TRUE(subCmd2.name() == subCmd2Ptr->name());
    const SubCommand* subCmd3Ptr{ rootCommand.findSubCommandByName(subCommand3Name) };
    EXPECT_TRUE(subCmd3.name() == subCmd3Ptr->name());
    const SubCommand* subCmd4Ptr{ rootCommand.findSubCommandByName(subCommand4Name) };
    EXPECT_TRUE(subCmd4.name() == subCmd4Ptr->name());
}

TEST(UtilsCliTest, WhenSetArgValueOfExistingArg_ThenUpdateTheExistingArgValue)
{
    RootCommand rootCommand("root");
    long long o1DefaultValue{ 1 };
    long long o1OldValue{ 11 };
    long long o1NewValue{ 111 };
    const std::string o1SingleDashName{ "-o1" };
    const std::string o1DoubleDashName{ "--option1" };
    long long o2DefaultValue{ 2 };
    long long o2OldValue{ 22 };
    long long o2NewValue{ 222 };
    const std::string o2SingleDashName{ "-o2" };
    const std::string o2DoubleDashName{ "--option2" };
    long long o3DefaultValue{ 3 };
    long long o3OldValue{ 33 };
    long long o3NewValue{ 333 };
    const std::string o3SingleDashName{ "-o3" };
    const std::string o3DoubleDashName{ "--option3" };
    long long o4DefaultValue{ 4 };
    long long o4OldValue{ 44 };
    long long o4NewValue{ 444 };
    const std::string o4SingleDashName{ "-o4" };
    const std::string o4DoubleDashName{ "--option4" };

    ConfigError err{ ConfigError::None };
    err = rootCommand.addArg(o1SingleDashName, o1DoubleDashName, o1DefaultValue);
    ASSERT_TRUE(err == ConfigError::None);
    err = rootCommand.addArg(o2SingleDashName, o2DoubleDashName, o2DefaultValue);
    ASSERT_TRUE(err == ConfigError::None);
    err = rootCommand.addArg(o3SingleDashName, o3DoubleDashName, o3DefaultValue);
    ASSERT_TRUE(err == ConfigError::None);
    err = rootCommand.addArg(o4SingleDashName, o4DoubleDashName, o4DefaultValue);
    ASSERT_TRUE(err == ConfigError::None);

    const auto testArgValueIsUpdated = [&rootCommand](const std::string& singleDashName,
                                                      const std::string& doubleDashName,
                                                      const long long defaultValue,
                                                      const long long oldValue,
                                                      const long long newValue)
    {
        ConfigError errOfSetArgOldValue{ ConfigError::None };
        errOfSetArgOldValue = rootCommand.setArgValue(singleDashName, doubleDashName, oldValue);
        ASSERT_TRUE(errOfSetArgOldValue == ConfigError::None);

        const auto [errOfGetArgAfterSetOldValue, oldArg]
            = rootCommand.getArg(singleDashName, doubleDashName);
        ASSERT_TRUE(errOfGetArgAfterSetOldValue == ConfigError::None);
        ASSERT_TRUE(oldArg.singleDashName);
        ASSERT_TRUE(oldArg.singleDashName.value() == singleDashName);
        ASSERT_TRUE(oldArg.doubleDashName);
        ASSERT_TRUE(oldArg.doubleDashName.value() == doubleDashName);
        ASSERT_TRUE(oldArg.defaultValue);
        ASSERT_TRUE(std::holds_alternative<long long>(oldArg.defaultValue.value()));
        ASSERT_TRUE(std::get<long long>(oldArg.defaultValue.value()) == defaultValue);
        EXPECT_TRUE(std::holds_alternative<long long>(oldArg.value.value()));
        EXPECT_TRUE(std::get<long long>(oldArg.value.value()) == oldValue);

        ConfigError errOfSetArgNewValue{ ConfigError::None };
        errOfSetArgNewValue = rootCommand.setArgValue(singleDashName, doubleDashName, newValue);
        ASSERT_TRUE(errOfSetArgNewValue == ConfigError::None);

        const auto [errOfGetArgAfterSetNewValue, newArg]
            = rootCommand.getArg(singleDashName, doubleDashName);
        ASSERT_TRUE(errOfGetArgAfterSetNewValue == ConfigError::None);
        ASSERT_TRUE(newArg.singleDashName);
        ASSERT_TRUE(newArg.singleDashName.value() == singleDashName);
        ASSERT_TRUE(newArg.doubleDashName);
        ASSERT_TRUE(newArg.doubleDashName.value() == doubleDashName);
        ASSERT_TRUE(newArg.defaultValue);
        ASSERT_TRUE(std::holds_alternative<long long>(newArg.defaultValue.value()));
        ASSERT_TRUE(std::get<long long>(newArg.defaultValue.value()) == defaultValue);
        EXPECT_TRUE(std::holds_alternative<long long>(newArg.value.value()));
        EXPECT_TRUE(std::get<long long>(newArg.value.value()) == newValue);
    };

    testArgValueIsUpdated(o1SingleDashName,
                          o1DoubleDashName,
                          o1DefaultValue,
                          o1OldValue,
                          o1NewValue);

    testArgValueIsUpdated(o2SingleDashName,
                          o2DoubleDashName,
                          o2DefaultValue,
                          o2OldValue,
                          o2NewValue);

    testArgValueIsUpdated(o3SingleDashName,
                          o3DoubleDashName,
                          o3DefaultValue,
                          o3OldValue,
                          o3NewValue);

    testArgValueIsUpdated(o4SingleDashName,
                          o4DoubleDashName,
                          o4DefaultValue,
                          o4OldValue,
                          o4NewValue);
}

TEST(UtilsCliTest, WhenGetArgThatHasSingleAndDoubleDashNames_ThenReturnCorrectArgAndNoError)
{
    RootCommand rootCommand("root");
    const std::string argSingleDashName{ "-a" };
    const std::string argDoubleDashName{ "--arg" };
    const long long argDefaultValue{ 1 };
    ConfigError err{ ConfigError::None };
    err = rootCommand.addArg(argSingleDashName, argDoubleDashName, argDefaultValue);
    ASSERT_TRUE(err == ConfigError::None);

    const auto [errOfGetArgBySingleAndDoubleDashName, argBySingleAndDoubleDashName]
        = rootCommand.getArg(argSingleDashName, argDoubleDashName);
    ASSERT_TRUE(errOfGetArgBySingleAndDoubleDashName == ConfigError::None);
    const auto [errOfGetArgBySingleDashName, argBySingleDashName]
        = rootCommand.getArg(argSingleDashName, std::nullopt);
    ASSERT_TRUE(errOfGetArgBySingleDashName == ConfigError::None);
    const auto [errOfGetArgByDoubleDashName, argByDoubleDashName]
        = rootCommand.getArg(std::nullopt, argDoubleDashName);
    ASSERT_TRUE(errOfGetArgByDoubleDashName == ConfigError::None);

    EXPECT_TRUE(argBySingleDashName == argByDoubleDashName);
    EXPECT_TRUE(argBySingleDashName == argBySingleAndDoubleDashName);
    EXPECT_TRUE(argByDoubleDashName == argBySingleAndDoubleDashName);
}

TEST(UtilsCliTest, WhenGetArgThasHasOnlySingleDashNameBySingleAndDoubleDashName_ThenReturnError)
{
    RootCommand rootCommand("root");
    const std::string argSingleDashName{ "-a" };
    ConfigError err{ ConfigError::None };
    err = rootCommand.addArg(argSingleDashName, std::nullopt, 1);
    ASSERT_TRUE(err == ConfigError::None);

    const auto [errOfGetArgBySingleAndDoubleDashName, invalidArg]
        = rootCommand.getArg(argSingleDashName, "--arg");
    EXPECT_TRUE(errOfGetArgBySingleAndDoubleDashName == ConfigError::NoArgFoundByDoubleDashName);

    const auto [errOfGetArgBySingleDashName, arg]
        = rootCommand.getArg(argSingleDashName, std::nullopt);
    ASSERT_TRUE(arg.singleDashName);
    EXPECT_TRUE(arg.singleDashName.value() == argSingleDashName);
    EXPECT_FALSE(arg.doubleDashName);
}

TEST(UtilsCliTest, WhenGetArgThasHasOnlyDoubleDashNameBySingleAndDoubleDashName_ThenReturnError)
{
    RootCommand rootCommand("root");
    const std::string argDoubleDashName{ "--arg" };
    ConfigError err{ ConfigError::None };
    err = rootCommand.addArg(std::nullopt, argDoubleDashName, 1);
    ASSERT_TRUE(err == ConfigError::None);

    const auto [errOfGetArgBySingleAndDoubleDashName, invalidArg]
        = rootCommand.getArg("-a", argDoubleDashName);
    EXPECT_TRUE(errOfGetArgBySingleAndDoubleDashName == ConfigError::NoArgFoundBySingleDashName);

    const auto [errOfGetArgByDoubleDashName, arg]
        = rootCommand.getArg(std::nullopt, argDoubleDashName);
    ASSERT_TRUE(arg.doubleDashName);
    EXPECT_TRUE(arg.doubleDashName.value() == argDoubleDashName);
    EXPECT_FALSE(arg.singleDashName);
}

TEST(UtilsCliTest, WhenAddArgWithSingleDashNamePrefixedWithMoreThan1Dash_ThenReturnError)
{
    RootCommand rootCommand("root");
    ConfigError err{ ConfigError::None };
    err = rootCommand.addArg("--a", "--arg", 1);
    EXPECT_TRUE(err == ConfigError::InvalidSingleDashNamePrefix);
    err = rootCommand.addArg("--a", std::nullopt, 1);
    EXPECT_TRUE(err == ConfigError::InvalidSingleDashNamePrefix);
    err = rootCommand.addArg("---a", "------arg", 1);
    EXPECT_TRUE(err == ConfigError::InvalidSingleDashNamePrefix);
    err = rootCommand.addArg("---a", std::nullopt, 1);
    EXPECT_TRUE(err == ConfigError::InvalidSingleDashNamePrefix);
    err = rootCommand.addArg("----a", "--arg", 1);
    EXPECT_TRUE(err == ConfigError::InvalidSingleDashNamePrefix);
    err = rootCommand.addArg("----a", std::nullopt, 1);
    EXPECT_TRUE(err == ConfigError::InvalidSingleDashNamePrefix);
    err = rootCommand.addArg("---------------------------a", "--arg", 1);
    EXPECT_TRUE(err == ConfigError::InvalidSingleDashNamePrefix);
    err = rootCommand.addArg("---------------------------a", std::nullopt, 1);
    EXPECT_TRUE(err == ConfigError::InvalidSingleDashNamePrefix);
    err = rootCommand.addArg("---------------------------a", "---------asdf", 1);
    EXPECT_TRUE(err == ConfigError::InvalidSingleDashNamePrefix);
}

TEST(UtilsCliTest, WhenAddArgWithDoubleDashNamePrefixedWithMoreThan2Dash_ThenReturnError)
{
    RootCommand rootCommand("root");
    ConfigError err{ ConfigError::None };
    err = rootCommand.addArg("-a", "---arg", 1);
    EXPECT_TRUE(err == ConfigError::InvalidDoubleDashNamePrefix);
    err = rootCommand.addArg("a", "------arg", 1);
    EXPECT_TRUE(err == ConfigError::InvalidDoubleDashNamePrefix);
    err = rootCommand.addArg(std::nullopt, "------arg", 1);
    EXPECT_TRUE(err == ConfigError::InvalidDoubleDashNamePrefix);
    err = rootCommand.addArg(std::nullopt, "------arg", 1);
    EXPECT_TRUE(err == ConfigError::InvalidDoubleDashNamePrefix);
    err = rootCommand.addArg(std::nullopt, "--------------arg", 1);
    EXPECT_TRUE(err == ConfigError::InvalidDoubleDashNamePrefix);
    err = rootCommand.addArg(std::nullopt, "------------------------------------arg", 1);
    EXPECT_TRUE(err == ConfigError::InvalidDoubleDashNamePrefix);
    err = rootCommand.addArg(std::nullopt, "---------------------------a", 1);
    EXPECT_TRUE(err == ConfigError::InvalidDoubleDashNamePrefix);
    err = rootCommand.addArg(std::nullopt, "---------asdf", 1);
    EXPECT_TRUE(err == ConfigError::InvalidDoubleDashNamePrefix);
}

TEST(UtilsCliTest, WhenAddArgFlagWithNonFalseDefaultValue_ThenReturnError)
{
    RootCommand rootCommand("root");
    ConfigError err{ ConfigError::None };
    err = rootCommand.addArg("-f", std::nullopt, true);
    EXPECT_TRUE(err == ConfigError::ArgDefaultValueBoolMustBeFalse);
}

//////////////////////////////////////////////////////////////////////////////////////////
/// Parsing tests
//////////////////////////////////////////////////////////////////////////////////////////

TEST(UtilsCliTest, TestParseRootCommandArgs)
{
    constexpr const char* rootName = "root";

    constexpr const char* argSingleDashName = "-a";
    constexpr const char* argDoubleDashName = "--arg";
    constexpr const char* argDefaultValue = "defaultArgValue";
    constexpr const char* argRawValue = "argValue";

    constexpr const char* boldSingleDashName = "-b";
    constexpr const char* boldDoubleDashName = "--bold";
    const bool boldDefaultValue{ false };
    constexpr bool boldValue{ true };

    constexpr const char* captionSingleDashName = "-c";
    constexpr const char* captionDoubleDashName = "--caption";
    constexpr const char* captionDefaultValue = "defaultCaptionValue";
    constexpr const char* captionRawValue = "sampleCaption";

    constexpr const char* levelSingleDashName = "-l";
    constexpr const char* levelDoubleDashName = "--level";
    const long long levelDefaultValue(0);
    constexpr const char* levelRawValue = "4";
    constexpr long long levelValue{ 4 };

    constexpr const char* heightSingleDashName = "-h";
    constexpr const char* heightDoubleDashName = "--height";
    const double heightDefaultValue(0.0);
    constexpr const char* heightRawValue = "45.83";
    constexpr double heightValue{ 45.83 };

    RootCommand rootCommand(rootName);
    auto err{ ConfigError::None };
    err = rootCommand.addArg(argSingleDashName, argDoubleDashName, argDefaultValue);
    ASSERT_TRUE(err == ConfigError::None);
    err = rootCommand.addArg(boldSingleDashName, boldDoubleDashName, boldDefaultValue);
    ASSERT_TRUE(err == ConfigError::None);
    err = rootCommand.addArg(captionSingleDashName, captionDoubleDashName, captionDefaultValue);
    ASSERT_TRUE(err == ConfigError::None);
    err = rootCommand.addArg(levelSingleDashName, levelDoubleDashName, levelDefaultValue);
    ASSERT_TRUE(err == ConfigError::None);
    err = rootCommand.addArg(heightSingleDashName, heightDoubleDashName, heightDefaultValue);
    ASSERT_TRUE(err == ConfigError::None);

    constexpr std::size_t argc{ 10 };
    constexpr const char* const argv[argc]{ rootName,
                                            argDoubleDashName,
                                            argRawValue,
                                            boldSingleDashName,
                                            captionSingleDashName,
                                            captionRawValue,
                                            levelDoubleDashName,
                                            levelRawValue,
                                            heightSingleDashName,
                                            heightRawValue };

    auto parseErr{ ParseError::None };
    parseErr = parse(rootCommand, argc, argv);
    ASSERT_TRUE(parseErr == ParseError::None);

    // ==========================================================================================
    // After parsing is done

    // arg
    const auto [errOfGetArgArg, argArg] = rootCommand.getArg(argSingleDashName, argDoubleDashName);
    ASSERT_TRUE(errOfGetArgArg == ConfigError::None);
    ASSERT_TRUE(argArg.singleDashName);
    EXPECT_TRUE(argArg.singleDashName.value() == argSingleDashName);
    ASSERT_TRUE(argArg.doubleDashName);
    EXPECT_TRUE(argArg.doubleDashName.value() == argDoubleDashName);
    ASSERT_TRUE(argArg.defaultValue);
    ASSERT_TRUE(std::holds_alternative<std::string>(argArg.defaultValue.value()));
    EXPECT_TRUE(std::get<std::string>(argArg.defaultValue.value()) == argDefaultValue);
    ASSERT_TRUE(argArg.value);
    ASSERT_TRUE(std::holds_alternative<std::string>(argArg.value.value()));
    EXPECT_TRUE(std::get<std::string>(argArg.value.value()) == argRawValue);

    // bold
    const auto [errOfGetArgBold, argBold]
        = rootCommand.getArg(boldSingleDashName, boldDoubleDashName);
    ASSERT_TRUE(errOfGetArgBold == ConfigError::None);
    ASSERT_TRUE(argBold.singleDashName);
    EXPECT_TRUE(argBold.singleDashName.value() == boldSingleDashName);
    ASSERT_TRUE(argBold.doubleDashName);
    EXPECT_TRUE(argBold.doubleDashName.value() == boldDoubleDashName);
    ASSERT_TRUE(argBold.defaultValue);
    ASSERT_TRUE(std::holds_alternative<bool>(argBold.defaultValue.value()));
    EXPECT_TRUE(std::get<bool>(argBold.defaultValue.value()) == boldDefaultValue);
    ASSERT_TRUE(argBold.value);
    ASSERT_TRUE(std::holds_alternative<bool>(argBold.value.value()));
    EXPECT_TRUE(std::get<bool>(argBold.value.value()) == boldValue);

    // caption
    const auto [errOfGetArgCaption, argCaption]
        = rootCommand.getArg(captionSingleDashName, captionDoubleDashName);
    ASSERT_TRUE(errOfGetArgCaption == ConfigError::None);
    ASSERT_TRUE(argCaption.singleDashName);
    EXPECT_TRUE(argCaption.singleDashName.value() == captionSingleDashName);
    ASSERT_TRUE(argCaption.doubleDashName);
    EXPECT_TRUE(argCaption.doubleDashName.value() == captionDoubleDashName);
    ASSERT_TRUE(argCaption.defaultValue);
    ASSERT_TRUE(std::holds_alternative<std::string>(argCaption.defaultValue.value()));
    EXPECT_TRUE(std::get<std::string>(argCaption.defaultValue.value()) == captionDefaultValue);
    ASSERT_TRUE(argCaption.value);
    ASSERT_TRUE(std::holds_alternative<std::string>(argCaption.value.value()));
    EXPECT_TRUE(std::get<std::string>(argCaption.value.value()) == captionRawValue);

    // level
    const auto [errOfGetArgLevel, argLevel]
        = rootCommand.getArg(levelSingleDashName, levelDoubleDashName);
    ASSERT_TRUE(errOfGetArgLevel == ConfigError::None);
    ASSERT_TRUE(argLevel.singleDashName);
    EXPECT_TRUE(argLevel.singleDashName.value() == levelSingleDashName);
    ASSERT_TRUE(argLevel.doubleDashName);
    EXPECT_TRUE(argLevel.doubleDashName.value() == levelDoubleDashName);
    ASSERT_TRUE(argLevel.defaultValue);
    ASSERT_TRUE(std::holds_alternative<long long>(argLevel.defaultValue.value()));
    EXPECT_TRUE(std::get<long long>(argLevel.defaultValue.value()) == levelDefaultValue);
    ASSERT_TRUE(argLevel.value);
    ASSERT_TRUE(std::holds_alternative<long long>(argLevel.value.value()));
    EXPECT_TRUE(std::get<long long>(argLevel.value.value()) == levelValue);

    // height
    const auto [errOfGetArgHeight, argHeight]
        = rootCommand.getArg(heightSingleDashName, heightDoubleDashName);
    ASSERT_TRUE(errOfGetArgHeight == ConfigError::None);
    ASSERT_TRUE(argHeight.singleDashName);
    EXPECT_TRUE(argHeight.singleDashName.value() == heightSingleDashName);
    ASSERT_TRUE(argHeight.doubleDashName);
    EXPECT_TRUE(argHeight.doubleDashName.value() == heightDoubleDashName);
    ASSERT_TRUE(argHeight.defaultValue);
    ASSERT_TRUE(std::holds_alternative<double>(argHeight.defaultValue.value()));
    EXPECT_TRUE(std::get<double>(argHeight.defaultValue.value()) == heightDefaultValue);
    ASSERT_TRUE(argHeight.value);
    ASSERT_TRUE(std::holds_alternative<double>(argHeight.value.value()));
    EXPECT_TRUE(std::get<double>(argHeight.value.value()) == heightValue);
}

TEST(UtilsCliTest, TestParseSubCommandArgs)
{
    constexpr const char* rootName = "root";
    constexpr const char* outputSingleDashName = "-o";
    constexpr const char* outputDoubleDashName = "--output";

    constexpr const char* listCommandName = "list";
    // all
    constexpr const char* allSingleDashName{ "-a" };
    constexpr const char* allDoubleDashName{ "--all" };
    constexpr bool allDefaultValue{ false };
    constexpr bool allValue{ true };
    // filter
    constexpr const char* filterSingleDashName{ "-f" };
    constexpr const char* filterDoubleDashName{ "--filter" };
    constexpr const char* filterRawValue{ "*.cpp" };
    // verbose
    constexpr const char* verboseSingleDashName{ "-v" };
    constexpr const char* verboseDoubleDashName{ "--verbose" };
    constexpr bool verboseDefaultValue{ false };
    constexpr bool verboseValue{ true };
    // pageSize
    constexpr const char* pageSizeSingleDashName{ "-p" };
    constexpr const char* pageSizeDoubleDashName{ "--page-size" };
    constexpr const char* pageSizeRawValue{ "20" };
    const long long pageSizeDefaultValue{ 10 };
    const long long pageSizeValue{ 20 };

    RootCommand rootCommand(rootName);
    auto err{ ConfigError::None };
    err = rootCommand.addArg(outputSingleDashName, outputDoubleDashName, std::nullopt);
    ASSERT_TRUE(err == ConfigError::None);

    auto& listSubCommand{ rootCommand.addSubCommand(listCommandName) };
    err = listSubCommand.addArg(allSingleDashName, allDoubleDashName, false);
    ASSERT_TRUE(err == ConfigError::None);
    err = listSubCommand.addArg(filterSingleDashName, filterDoubleDashName, std::nullopt);
    ASSERT_TRUE(err == ConfigError::None);
    err = listSubCommand.addArg(verboseSingleDashName, verboseDoubleDashName, false);
    ASSERT_TRUE(err == ConfigError::None);
    err = listSubCommand.addArg(pageSizeSingleDashName,
                                pageSizeDoubleDashName,
                                pageSizeDefaultValue);
    ASSERT_TRUE(err == ConfigError::None);

    constexpr std::size_t argc{ 8 };
    constexpr const char* const argv[argc]{ rootName,
                                            listCommandName,
                                            allSingleDashName,
                                            verboseDoubleDashName,
                                            filterSingleDashName,
                                            filterRawValue,
                                            pageSizeDoubleDashName,
                                            pageSizeRawValue };

    auto parseErr{ ParseError::None };
    parseErr = parse(rootCommand, argc, argv);
    ASSERT_TRUE(parseErr == ParseError::None);

    // ==========================================================================================
    // After parsing is done

    const auto* listCommand{ rootCommand.findSubCommandByName(listCommandName) };
    ASSERT_TRUE(listCommand);

    // all
    const auto [errOfGetArgAll, argAll] = listCommand->getArg(allSingleDashName, allDoubleDashName);
    ASSERT_TRUE(errOfGetArgAll == ConfigError::None);
    ASSERT_TRUE(argAll.singleDashName);
    EXPECT_TRUE(argAll.singleDashName.value() == allSingleDashName);
    ASSERT_TRUE(argAll.doubleDashName);
    EXPECT_TRUE(argAll.doubleDashName.value() == allDoubleDashName);
    ASSERT_TRUE(argAll.defaultValue);
    ASSERT_TRUE(std::holds_alternative<bool>(argAll.defaultValue.value()));
    EXPECT_TRUE(std::get<bool>(argAll.defaultValue.value()) == allDefaultValue);
    ASSERT_TRUE(argAll.value);
    ASSERT_TRUE(std::holds_alternative<bool>(argAll.value.value()));
    EXPECT_TRUE(std::get<bool>(argAll.value.value()) == allValue);

    // verbose
    const auto [errOfGetArgVerbose, argVerbose]
        = listCommand->getArg(verboseSingleDashName, verboseDoubleDashName);
    ASSERT_TRUE(errOfGetArgVerbose == ConfigError::None);
    ASSERT_TRUE(argVerbose.singleDashName);
    EXPECT_TRUE(argVerbose.singleDashName.value() == verboseSingleDashName);
    ASSERT_TRUE(argVerbose.doubleDashName);
    EXPECT_TRUE(argVerbose.doubleDashName.value() == verboseDoubleDashName);
    ASSERT_TRUE(argVerbose.defaultValue);
    ASSERT_TRUE(std::holds_alternative<bool>(argVerbose.defaultValue.value()));
    EXPECT_TRUE(std::get<bool>(argVerbose.defaultValue.value()) == verboseDefaultValue);
    ASSERT_TRUE(argVerbose.value);
    ASSERT_TRUE(std::holds_alternative<bool>(argVerbose.value.value()));
    EXPECT_TRUE(std::get<bool>(argVerbose.value.value()) == verboseValue);

    // filter
    const auto [errOfGetArgFilter, argFilter]
        = listCommand->getArg(filterSingleDashName, filterDoubleDashName);
    ASSERT_TRUE(errOfGetArgFilter == ConfigError::None);
    ASSERT_TRUE(argFilter.singleDashName);
    EXPECT_TRUE(argFilter.singleDashName.value() == filterSingleDashName);
    ASSERT_TRUE(argFilter.doubleDashName);
    EXPECT_TRUE(argFilter.doubleDashName.value() == filterDoubleDashName);
    ASSERT_TRUE(!(argFilter.defaultValue));
    ASSERT_TRUE(argFilter.value);
    ASSERT_TRUE(std::holds_alternative<std::string>(argFilter.value.value()));
    EXPECT_TRUE(std::get<std::string>(argFilter.value.value()) == filterRawValue);

    // pageSize
    const auto [errOfGetArgPageSize, argPageSize]
        = listCommand->getArg(pageSizeSingleDashName, pageSizeDoubleDashName);
    ASSERT_TRUE(errOfGetArgPageSize == ConfigError::None);
    ASSERT_TRUE(argPageSize.singleDashName);
    EXPECT_TRUE(argPageSize.singleDashName.value() == pageSizeSingleDashName);
    ASSERT_TRUE(argPageSize.doubleDashName);
    EXPECT_TRUE(argPageSize.doubleDashName.value() == pageSizeDoubleDashName);
    ASSERT_TRUE(argPageSize.defaultValue);
    ASSERT_TRUE(std::holds_alternative<long long>(argPageSize.defaultValue.value()));
    EXPECT_TRUE(std::get<long long>(argPageSize.defaultValue.value()) == pageSizeDefaultValue);
    ASSERT_TRUE(argPageSize.value);
    ASSERT_TRUE(std::holds_alternative<long long>(argPageSize.value.value()));
    EXPECT_TRUE(std::get<long long>(argPageSize.value.value()) == pageSizeValue);
}

// TODO: Test sub command name validation
//
// TODO: Test final verification after the command line argument string array parsing is done (for
//       instance, verifying the required arguments have their values set, all arguments have either
//       a default value or a value set by the command line, etc.).
