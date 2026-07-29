#include "RPN.hpp"

int main(int argc, char **argv) {
    // 引数が1つ（プログラム名含めて2つ）でない場合はエラー
    if (argc != 2) {
        std::cerr << "Error" << std::endl;
        return 1;
    }

    try {
        RPN rpn;
        // 渡された数式文字列を計算する
        rpn.calculate(argv[1]);
    } 
    catch (const std::exception& e) {
        // 何らかの不正な入力やエラーがあれば標準エラー出力に出力
        std::cerr << e.what() << std::endl;
        return 1;
    }

    return 0;
}