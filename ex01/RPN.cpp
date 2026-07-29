#include "RPN.hpp"

// Orthodox Canonical Form
RPN::RPN() {}

RPN::RPN(const RPN& src) {
    *this = src;
}

RPN& RPN::operator=(const RPN& rhs) {
    if (this != &rhs) {
        this->_stack = rhs._stack;
    }
    return *this;
}

RPN::~RPN() {}

// 例外クラスのオーバーライド（"Error"を返す）
const char* RPN::ErrorException::what() const throw() {
    return "Error";
}

// 演算子かどうかの判定
bool RPN::isOperator(const std::string& token) const {
    return (token == "+" || token == "-" || token == "*" || token == "/");
}

// スタックから値を2つ取り出して計算する処理
void RPN::performOperation(const std::string& op) {
    // 値が2つ未満なら計算不可のためエラー
    if (_stack.size() < 2) {
        throw ErrorException();
    }

    // LIFOなので、最初に取り出したものが右辺、次が左辺
    int right = _stack.top();
    _stack.pop();
    int left = _stack.top();
    _stack.pop();

    int result = 0;

    // 演算子ごとの計算処理
    if (op == "+") {
        result = left + right;
    } else if (op == "-") {
        result = left - right;
    } else if (op == "*") {
        result = left * right;
    } else if (op == "/") {
        // ゼロ除算のチェック
        if (right == 0) {
            throw ErrorException();
        }
        result = left / right;
    }

    // 計算結果をスタックに戻す
    _stack.push(result);
}

// 文字列をパースして計算を実行するメイン処理
void RPN::calculate(const std::string& expression) {
    std::istringstream iss(expression);
    std::string token;

    // スペース区切りで1つずつ読み込む
    while (iss >> token) {
        // トークンが1文字でない場合はエラー（例: "10" などは弾く）
        if (token.length() != 1) {
            throw ErrorException();
        }

        char c = token[0];

        // 1桁の数字の場合
        if (std::isdigit(c)) {
            // 文字から数値へ変換してスタックに積む
            _stack.push(c - '0');
        } 
        // 演算子の場合
        else if (isOperator(token)) {
            performOperation(token);
        } 
        // 許可されていない文字の場合
        else {
            throw ErrorException();
        }
    }

    // すべての処理終了後、スタックに値が1つだけ残っていれば正常
    if (_stack.size() != 1) {
        throw ErrorException();
    }

    // 最終結果を標準出力
    std::cout << _stack.top() << std::endl;
}