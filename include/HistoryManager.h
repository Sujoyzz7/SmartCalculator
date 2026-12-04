#ifndef SMART_CALCULATOR_HISTORY_MANAGER_H
#define SMART_CALCULATOR_HISTORY_MANAGER_H

#include <string>
#include <vector>

struct HistoryEntry {
    std::string timestamp;
    std::string expression;
    std::string result;
};

class HistoryManager {
public:
    explicit HistoryManager(const std::string& filePath = "data/history.txt");

    void addEntry(const std::string& expression, const std::string& result);
    void addEntryWithTimestamp(const std::string& timestamp,
                               const std::string& expression,
                               const std::string& result);

    const std::vector<HistoryEntry>& getEntries() const;
    std::vector<HistoryEntry> search(const std::string& keyword) const;

    void clearHistory();
    bool loadFromFile();
    bool saveToFile() const;

    static std::string currentTimestamp();

private:
    std::string filePath_;
    std::vector<HistoryEntry> entries_;

    static std::string escapeField(const std::string& text);
    static std::string unescapeField(const std::string& text);
};

#endif // SMART_CALCULATOR_HISTORY_MANAGER_H
