#ifndef PMERGEME_HPP
# define PMERGEME_HPP

# include <iostream>
# include <vector>
# include <deque>
# include <string>
# include <cstdlib>
# include <sys/time.h>
# include <algorithm>
# include <cerrno>  // errnoを使うため追加
# include <climits> // INT_MAXを使うため追加
# include <cctype>

class PmergeMe {
public:
    PmergeMe();
    PmergeMe(const PmergeMe& other);
    PmergeMe& operator=(const PmergeMe& other);
    ~PmergeMe();

    void execute(int argc, char** argv);

    // 比較回数をカウントするための変数
    static int comparisonCount;

private:
    std::vector<int> _rawInput;

    void sortVector(std::vector<int>& vec);
    void sortDeque(std::deque<int>& deq);

    bool validateInput(int argc, char** argv);
};

//大小比較をカウントするためのカスタム比較構造体
struct CustomCompare {
    bool operator()(int a, int b) const {
        PmergeMe::comparisonCount++;
        return a < b;
    }
};

#endif