#ifndef SMART_CALCULATOR_USER_INTERFACE_H
#define SMART_CALCULATOR_USER_INTERFACE_H

#include "Calculator.h"
#include "HistoryManager.h"
#include "NumberConverter.h"
#include "PercentageCalculator.h"
#include "ScientificCalculator.h"
#include "SettingsManager.h"
#include <string>

class UserInterface {
public:
    UserInterface(Calculator& calc,
                  ScientificCalculator& sciCalc,
                  PercentageCalculator& pctCalc,
                  NumberConverter& converter,
                  HistoryManager& history,
                  SettingsManager& settings);

    void run();

private:
    Calculator& calc_;
    ScientificCalculator& sciCalc_;
    PercentageCalculator& pctCalc_;
    NumberConverter& converter_;
    HistoryManager& history_;
    SettingsManager& settings_;

    // Console color & formatting helpers
    void enableWindowsAnsiColors() const;
    std::string colorize(const std::string& text, const std::string& ansiCode) const;
    void printBanner() const;
    void printMainMenu() const;
    void printInfo(const std::string& msg) const;
    void printSuccess(const std::string& msg) const;
    void printWarning(const std::string& msg) const;
    void printError(const std::string& msg) const;
    std::string formatNumber(double value) const;
    void pauseForEnter() const;

    // Menu handlers
    void handleBasicMenu();
    void handleScientificMenu();
    void handlePercentageMenu();
    void handlePowerRootMenu();
    void handleConverterMenu();
    void handleHistoryMenu();
    void handleSettingsMenu();
    void handleAboutScreen() const;
};

#endif // SMART_CALCULATOR_USER_INTERFACE_H
