#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <string>
#include <map>

class BitcoinExchange {
private:
    std::map<std::string, double> _database;

    // 内部用のバリデーション関数
    bool isValidDate(const std::string& date) const;
    bool isValidInputValue(const std::string& valueStr, double& outValue) const;

public:
    // Orthodox Canonical Form (必須)
    BitcoinExchange();
    BitcoinExchange(const BitcoinExchange& other);
    BitcoinExchange& operator=(const BitcoinExchange& other);
    ~BitcoinExchange();

    // メインの処理
    void loadDatabase(const std::string& dbPath);
    void processInput(const std::string& inputPath) const;
};

#endif