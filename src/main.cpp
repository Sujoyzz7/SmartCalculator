#include "Calculator.h"
#include "HistoryManager.h"
#include "NumberConverter.h"
#include "PercentageCalculator.h"
#include "ScientificCalculator.h"
#include "SettingsManager.h"
#include "UserInterface.h"

#include <iostream>

int main() {
    try {
        SettingsManager settings("data/settings.txt");
        settings.loadFromFile();

        HistoryManager history("data/history.txt");
        history.loadFromFile();

        Calculator basicCalc;
        ScientificCalculator sciCalc(settings.getSettings().angleMode);
        PercentageCalculator pctCalc;
        NumberConverter converter;

        UserInterface ui(basicCalc, sciCalc, pctCalc, converter, history, settings);
        ui.run();
    } catch (const std::exception& ex) {
        std::cerr << "[FATAL] Unhandled error: " << ex.what() << "\n";
        return 1;
    }

    return 0;
}
