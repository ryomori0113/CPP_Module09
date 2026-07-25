#ifndef BITCOINEXCHANGE_HPP
# define BITCOINEXCHANGE_HPP

# include <iostream>
# include <fstream>
# include <sstream>
# include <string>
# include <map>
# include <cstdlib>

class BitcoinExchange
{
	private:
		std::map<std::string, float> _database;

		bool isValidDate(const std::string& date) const;
		bool isValidValue(const std::string& valueStr, float& value, bool isDatabase) const;
		void trimWhitespace(std::string& str) const;
#include "BitcoinExchange.hpp"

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

// --- ヘルパー関数 ---

// 文字列の前後の空白を削除
void BitcoinExchange::trimWhitespace(std::string& str) const {
    size_t first = str.find_first_not_of(" \t\n\r");
    if (first == std::string::npos) {
        str = "";
        return;
    }
    size_t last = str.find_last_not_of(" \t\n\r");
    str = str.substr(first, (last - first + 1));
}

// 日付の妥当性チェック (YYYY-MM-DD)
bool BitcoinExchange::isValidDate(const std::string& date) const {
    if (date.length() != 10 || date[4] != '-' || date[7] != '-')
        return false;

    std::stringstream ss(date);
    int year, month, day;
    char dash1, dash2;

    ss >> year >> dash1 >> month >> dash2 >> day;

    if (ss.fail() || !ss.eof()) return false;
    if (year < 2009 || month < 1 || month > 12 || day < 1 || day > 31) return false;

    // 簡易的な月の日数チェック（うるう年は簡易判定）
    int daysInMonth[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) {
        daysInMonth[2] = 29;
    }
    
    if (day > daysInMonth[month]) return false;

    return true;
}

// 値の妥当性チェック
bool BitcoinExchange::isValidValue(const std::string& valueStr, float& value, bool isInput) const {
    char* end;
    double val = std::strtod(valueStr.c_str(), &end);

    if (end == valueStr.c_str() || *end != '\0') return false; // 数値に変換できない場合
    
    if (isInput) {
        if (val < 0) {
            std::cerr << "Error: not a positive number." << std::endl;
            return false;
        }
        if (val > 1000) {
            std::cerr << "Error: too large a number." << std::endl;
            return false;
        }
    } else {
        if (val < 0) return false; // データベース用は負の数だけ弾く
    }

    value = static_cast<float>(val);
    return true;
}

// --- メインロジック ---

// data.csvの読み込み
void BitcoinExchange::loadDatabase(const std::string& filename) {
    std::ifstream file(filename.c_str());
    if (!file.is_open()) {
        std::cerr << "Error: could not open database file." << std::endl;
        std::exit(1);
    }

    std::string line;
    std::getline(file, line); // ヘッダー(date,exchange_rate)を読み飛ばす

    while (std::getline(file, line)) {
        size_t commaPos = line.find(',');
        if (commaPos != std::string::npos) {
            std::string date = line.substr(0, commaPos);
            std::string valueStr = line.substr(commaPos + 1);
            
            float value;
            if (isValidDate(date) && isValidValue(valueStr, value, false)) {
                _database[date] = value;
            }
        }
    }
    file.close();
}

// input.txtの読み込みと計算
void BitcoinExchange::processInput(const std::string& filename) const {
    std::ifstream file(filename.c_str());
    if (!file.is_open()) {
        std::cerr << "Error: could not open file." << std::endl;
        return;
    }

    std::string line;
    std::getline(file, line); // ヘッダーを読み飛ばす

    while (std::getline(file, line)) {
        size_t pipePos = line.find('|');
        if (pipePos == std::string::npos) {
            std::cerr << "Error: bad input => " << line << std::endl;
            continue;
        }

        std::string date = line.substr(0, pipePos);
        std::string valueStr = line.substr(pipePos + 1);
        
        trimWhitespace(date);
        trimWhitespace(valueStr);

        if (!isValidDate(date)) {
            std::cerr << "Error: bad input => " << date << std::endl;
            continue;
        }

        float value;
        if (!isValidValue(valueStr, value, true)) {
            continue; // エラーメッセージは isValidValue 内で出力済み
        }

        // --- ココが重要：lower_boundによる検索 ---
        std::map<std::string, float>::const_iterator it = _database.lower_bound(date);
        
        // 完全に一致した日付が見つかった場合、または最も近い過去の日付を探す
        if (it == _database.end() || it->first != date) {
            if (it == _database.begin()) {
                std::cerr << "Error: no older date found in database for => " << date << std::endl;
                continue;
            }
            --it; // 一つ前の日付（過去）に戻る
        }

        std::cout << date << " => " << value << " = " << (value * it->second) << std::endl;
    }
    file.close();
}

		public:
		BitcoinExchange();
		BitcoinExchange(const BitcoinExchange& other);
		BitcoinExchange& operator=(const BitcoinExchange& other);
		~BitcoinExchange();

		void loadDatabase(const std::string& filename);
		void processInput(const std::string& filename) const;
};

#endif