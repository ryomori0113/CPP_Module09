#ifndef RPN_HPP
#define RPN_HPP

#include <stack>
#include <string>
#include <stdexcept>
#include <iostream>
#include <sstream>
#include <cctype>

class RPN {
private:
    // ex01で使用する唯一のコンテナ（LIFO特性を利用）
    std::stack<int> _stack;

    // ヘルパー関数群（カプセル化のためprivate）
    bool isOperator(const std::string& token) const;
    void performOperation(const std::string& op);

public:
    // Orthodox Canonical Form
    RPN();
    RPN(const RPN& src);
    RPN& operator=(const RPN& rhs);
    ~RPN();

    // 外部から呼ばれる計算実行用メソッド
    void calculate(const std::string& expression);

    // エラーハンドリング用のカスタム例外
    class ErrorException : public std::exception {
    public:
        virtual const char* what() const throw();
    };
};

#endif