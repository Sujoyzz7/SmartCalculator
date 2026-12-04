#include "HistoryManager.h"
#include "InputValidator.h"

#include <chrono>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <sstream>

namespace fs = std::filesystem;

HistoryManager::HistoryManager(const std::string& filePath) : filePath_(filePath) {}

std::string HistoryManager::currentTimestamp() {
    const auto now = std::chrono::system_clock::now();
    const std::time_t nowTime = std::chrono::system_clock::to_time_t(now);

    std::tm tmBuf{};
#if defined(_WIN32)
    localtime_s(&tmBuf, &nowTime);
#else
    localtime_r(&nowTime, &tmBuf);
#endif

    std::ostringstream oss;
    oss << std::put_time(&tmBuf, "%Y-%m-%d %H:%M");
    return oss.str();
}

std::string HistoryManager::escapeField(const std::string& text) {
    std::string out;
    out.reserve(text.size());
    for (char ch : text) {
        if (ch == '\\') {
            out += "\\\\";
        } else if (ch == '\n') {
            out += "\\n";
        } else if (ch == '\r') {
            out += "\\r";
        } else if (ch == '|') {
            out += "\\p";
        } else {
            out.push_back(ch);
        }
    }
    return out;
}

std::string HistoryManager::unescapeField(const std::string& text) {
    std::string out;
    out.reserve(text.size());
    for (size_t i = 0; i < text.size(); ++i) {
        if (text[i] == '\\' && i + 1 < text.size()) {
            const char next = text[i + 1];
            if (next == '\\') {
                out.push_back('\\');
                ++i;
            } else if (next == 'n') {
                out.push_back('\n');
                ++i;
            } else if (next == 'r') {
                out.push_back('\r');
                ++i;
            } else if (next == 'p') {
                out.push_back('|');
                ++i;
            } else {
                out.push_back(text[i]);
            }
        } else {
            out.push_back(text[i]);
        }
    }
    return out;
}

void HistoryManager::addEntry(const std::string& expression, const std::string& result) {
    addEntryWithTimestamp(currentTimestamp(), expression, result);
}

void HistoryManager::addEntryWithTimestamp(const std::string& timestamp,
                                           const std::string& expression,
                                           const std::string& result) {
    HistoryEntry entry;
    entry.timestamp = timestamp;
    entry.expression = expression;
    entry.result = result;
    entries_.push_back(entry);
    saveToFile();
}

const std::vector<HistoryEntry>& HistoryManager::getEntries() const {
    return entries_;
}

std::vector<HistoryEntry> HistoryManager::search(const std::string& keyword) const {
    const std::string needle = InputValidator::toLower(InputValidator::trim(keyword));
    std::vector<HistoryEntry> matches;
    if (needle.empty()) {
        return matches;
    }

    for (const auto& item : entries_) {
        const std::string hayTs = InputValidator::toLower(item.timestamp);
        const std::string hayExpr = InputValidator::toLower(item.expression);
        const std::string hayRes = InputValidator::toLower(item.result);
        if (hayTs.find(needle) != std::string::npos ||
            hayExpr.find(needle) != std::string::npos ||
            hayRes.find(needle) != std::string::npos) {
            matches.push_back(item);
        }
    }
    return matches;
}

void HistoryManager::clearHistory() {
    entries_.clear();
    saveToFile();
}

bool HistoryManager::loadFromFile() {
    entries_.clear();

    const fs::path path(filePath_);
    if (!fs::exists(path)) {
        return true;
    }

    std::ifstream in(filePath_);
    if (!in.is_open()) {
        return false;
    }

    std::string line;
    while (std::getline(in, line)) {
        const std::string trimmed = InputValidator::trim(line);
        if (trimmed.empty()) {
            continue;
        }

        const size_t firstSep = line.find('|');
        if (firstSep == std::string::npos) {
            continue;
        }
        const size_t secondSep = line.find('|', firstSep + 1);
        if (secondSep == std::string::npos) {
            continue;
        }

        HistoryEntry entry;
        entry.timestamp = unescapeField(line.substr(0, firstSep));
        entry.expression = unescapeField(line.substr(firstSep + 1, secondSep - firstSep - 1));
        entry.result = unescapeField(line.substr(secondSep + 1));
        entries_.push_back(entry);
    }

    return true;
}

bool HistoryManager::saveToFile() const {
    const fs::path path(filePath_);
    if (path.has_parent_path()) {
        std::error_code ec;
        fs::create_directories(path.parent_path(), ec);
    }

    std::ofstream out(filePath_, std::ios::trunc);
    if (!out.is_open()) {
        return false;
    }

    for (const auto& entry : entries_) {
        out << escapeField(entry.timestamp) << "|"
            << escapeField(entry.expression) << "|"
            << escapeField(entry.result) << "\n";
    }
    return static_cast<bool>(out);
}
