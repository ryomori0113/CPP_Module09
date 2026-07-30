#include "BitcoinExchange.hpp"
#include <iostream>
#include <exception>

int main(int argc, char **argv) {
	// 引数が1つ（プログラム名以外に1つ）でない場合はエラー
	if (argc != 2) {
		std::cerr << "Error: could not open file." << std::endl;
		return 1;
	}

	try {
		BitcoinExchange btc;
		
		// データベース(data.csv)を読み込んでmapに格納
		btc.loadDatabase("data.csv");
		
		//引数で渡された入力ファイル(input.txtなど)を処理して結果を出力
		btc.processInput(argv[1]);
		
	} catch (const std::exception& e) {
		// 例外（ファイルが開けない等）が発生した場合はエラーメッセージを出力
		std::cerr << e.what() << std::endl;
		return 1;
	}

	return 0;
}