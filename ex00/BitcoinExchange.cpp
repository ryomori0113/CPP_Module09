#include "BitcoinExchange.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <cstdlib> // std::strtod (C++98準拠の数値変換補助)

// --- Orthodox Canonical Form ---
BitcoinExchange::BitcoinExchange() {}

BitcoinExchange::BitcoinExchange(const BitcoinExchange& other) {
    *this = other;
}

BitcoinExchange& BitcoinExchange::operator=(const BitcoinExchange& other) {
    if (this != &other) {
        this->_database = other._database;
    }
    return *this;
}

BitcoinExchange::~BitcoinExchange() {}

// --- バリデーション処理 ---

// 日付の妥当性（うるう年・月末対応）
bool BitcoinExchange::isValidDate(const std::string& date) const {
    if (date.length() != 10 || date[4] != '-' || date[7] != '-') return false;

    std::istringstream ySs(date.substr(0, 4));
    std::istringstream mSs(date.substr(5, 2));
    std::istringstream dSs(date.substr(8, 2));
    
    int year, month, day;
    if (!(ySs >> year) || !(mSs >> month) || !(dSs >> day)) return false;

    if (month < 1 || month > 12 || day < 1 || day > 31) return false;

    // 各月の最大日数を定義
    int daysInMonth[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    
    // うるう年の判定 (4で割り切れ、100で割り切れない。ただし400で割り切れる場合はうるう年)
    if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) {
        daysInMonth[2] = 29;
    }

    return day <= daysInMonth[month];
}

// 入力値の妥当性 (0〜1000の範囲)
bool BitcoinExchange::isValidInputValue(const std::string& valueStr, double& outValue) const {

	if (valueStr.empty()) return false;

    char* endptr;
    double val = std::strtod(valueStr.c_str(), &endptr);

	if (endptr == valueStr.c_str()) return false;

    // 文字列の末尾まで正常に変換できたか確認
    if (*endptr != '\0') return false; 

    if (val < 0) {
        std::cerr << "Error: not a positive number." << std::endl;
        return false;
    }
    if (val > 1000) {
        std::cerr << "Error: too large a number." << std::endl;
        return false;
    }

    outValue = val;
    return true;
}

// --- メインロジック ---

// data.csvの読み込み
void BitcoinExchange::loadDatabase(const std::string& dbPath) {
    std::ifstream file(dbPath.c_str());
    if (!file.is_open()) {
        throw std::runtime_error("Error: could not open database file.");
    }

    std::string line;
    std::getline(file, line); // 1行目(ヘッダー)をスキップ

    while (std::getline(file, line)) {
		
		if (!line.empty() && line[line.length() - 1] == '\r') {
            line.erase(line.length() - 1);
        }
		
        size_t commaPos = line.find(',');
        if (commaPos != std::string::npos) {
            std::string date = line.substr(0, commaPos);
            std::string valueStr = line.substr(commaPos + 1);
            
            // CSVの値は上限なしなので直接変換してmapに保存
            char* endptr;
            double value = std::strtod(valueStr.c_str(), &endptr);
            _database[date] = value;
        }
    }
}

// input.txtの処理
void BitcoinExchange::processInput(const std::string& inputPath) const {
    std::ifstream file(inputPath.c_str());
    if (!file.is_open()) {
        std::cerr << "Error: could not open file." << std::endl;
        return;
    }

    std::string line;
    std::getline(file, line); // 1行目(date | value)をスキップ

    while (std::getline(file, line)) {
        size_t delimPos = line.find(" | ");
        if (delimPos == std::string::npos) { // フォーマットエラー
            std::cerr << "Error: bad input => " << line << std::endl;
            continue;
        }

        std::string date = line.substr(0, delimPos);
        std::string valueStr = line.substr(delimPos + 3);

        if (!isValidDate(date)) {
            std::cerr << "Error: bad input => " << date << std::endl;
            continue;
        }

        double inputValue;
        if (!isValidInputValue(valueStr, inputValue)) {
            continue; // エラーメッセージは isValidInputValue 内で出力済み
        }

        // --- mapを用いた日付検索 (重要部分) ---
        std::map<std::string, double>::const_iterator it = _database.lower_bound(date);

        if (it != _database.end() && it->first == date) {
            // 完全一致
            std::cout << date << " => " << inputValue << " = " << inputValue * it->second << std::endl;
        } else {
            if (it == _database.begin()) {
                // 最も古いデータよりさらに昔の日付が入力された場合
                std::cerr << "Error: no data available before " << date << std::endl;
            } else {
                // 直近の過去のデータへ戻る
                --it;
                std::cout << date << " => " << inputValue << " = " << inputValue * it->second << std::endl;
            }
        }
    }
}