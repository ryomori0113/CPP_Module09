#include "PmergeMe.hpp"

// static変数の初期化（比較回数カウント用）
int PmergeMe::comparisonCount = 0;

// --- Orthodox Canonical Form ---
PmergeMe::PmergeMe() {}

PmergeMe::PmergeMe(const PmergeMe& other) {
    *this = other;
}

PmergeMe& PmergeMe::operator=(const PmergeMe& other) {
    if (this != &other) {
        this->_rawInput = other._rawInput;
    }
    return *this;
}

PmergeMe::~PmergeMe() {}

// --- 入力値の検証と保存 (オーバーフロー対策済み) ---
bool PmergeMe::validateInput(int argc, char** argv) {
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg.empty()) return false;

        for (size_t j = 0; j < arg.length(); ++j) {
            if (!std::isdigit(arg[j])) return false;
        }

        char* endPtr;
        errno = 0; // errnoをリセット
        // strtolを使って、桁あふれ（オーバーフロー）を厳密に検知する
        long val = std::strtol(arg.c_str(), &endPtr, 10);
        
        // エラー(ERANGE)が発生したか、intの最大値を超えている、または余計な文字があればアウト
        if (errno == ERANGE || val <= 0 || val > INT_MAX || *endPtr != '\0') {
            return false;
        }

        _rawInput.push_back(static_cast<int>(val));
    }

	std::vector<int> tmp = _rawInput;
    std::sort(tmp.begin(), tmp.end());
    for (size_t i = 1; i < tmp.size(); ++i) {
        if (tmp[i] == tmp[i - 1]) {
            return false; // 重複がある場合はエラーにする
        }
    }

    return true;
}

// --- Vector用 Ford-Johnson アルゴリズム ---
void PmergeMe::sortVector(std::vector<int>& vec) {
    if (vec.size() <= 1) return;

    std::vector<std::pair<int, int> > pairs;
    bool hasStraggler = (vec.size() % 2 != 0);
    int straggler = 0;

    if (hasStraggler) {
        straggler = vec.back();
        vec.pop_back();
    }

    CustomCompare comp; // 比較回数をカウントするカスタム比較構造体

    // [Step 1] ペアを作る
    for (size_t i = 0; i < vec.size(); i += 2) {
        // comp を使って大小比較をカウントしながら勝者と敗者を決める
        if (comp(vec[i + 1], vec[i])) { // vec[i+1] < vec[i]
            pairs.push_back(std::make_pair(vec[i], vec[i + 1]));
        } else {
            pairs.push_back(std::make_pair(vec[i + 1], vec[i]));
        }
    }

    // [Step 2] 勝者だけでメインチェーンを作り再帰ソート
    std::vector<int> mainChain;
    for (size_t i = 0; i < pairs.size(); ++i) {
        mainChain.push_back(pairs[i].first);
    }
    
    sortVector(mainChain);

    // ソートされた勝者の順番に合わせてペアを並び直す
    std::vector<std::pair<int, int> > sortedPairs;
    for (size_t i = 0; i < mainChain.size(); ++i) {
        for (size_t j = 0; j < pairs.size(); ++j) {
            if (mainChain[i] == pairs[j].first) {
                sortedPairs.push_back(pairs[j]);
                break;
            }
        }
    }

    // [Step 3] メインチェーンの完成形を作る (b1を先頭に追加)
    std::vector<int> result = mainChain;
    result.insert(result.begin(), sortedPairs[0].second);

    // [Step 4] ヤコブスタール数を使った敗者の二分探索挿入
    int jacobsthal[] = {1, 3, 5, 11, 21, 43, 85, 171, 341, 683, 1365, 2731, 5461, 10923};
    size_t numPairs = sortedPairs.size();
    size_t lastInserted = 1;

    for (int k = 1; k < 14; ++k) {
        size_t targetIndex = jacobsthal[k];
        if (targetIndex > numPairs) targetIndex = numPairs;

        for (size_t i = targetIndex; i > lastInserted; --i) {
            int loser = sortedPairs[i - 1].second;
            int winner = sortedPairs[i - 1].first;

            // upper_bound(大小比較を使う)の代わりに、find(一致比較のみ)を使って勝者の位置を探す
            std::vector<int>::iterator winnerPos = std::find(result.begin(), result.end(), winner);
            
            // 勝者の位置より左側を探索範囲として、二分探索で挿入位置を見つける(ここで大小比較がカウントされる)
            std::vector<int>::iterator pos = std::lower_bound(result.begin(), winnerPos, loser, comp);
            result.insert(pos, loser);
        }
        lastInserted = targetIndex;
        if (lastInserted >= numPairs) break;
    }

    // 余りの要素があれば、全体を対象に二分探索で挿入
    if (hasStraggler) {
        std::vector<int>::iterator pos = std::lower_bound(result.begin(), result.end(), straggler, comp);
        result.insert(pos, straggler);
    }

    vec = result;
}

// --- Deque用 Ford-Johnson アルゴリズム ---
void PmergeMe::sortDeque(std::deque<int>& deq) {
    if (deq.size() <= 1) return;

    std::deque<std::pair<int, int> > pairs;
    bool hasStraggler = (deq.size() % 2 != 0);
    int straggler = 0;

    if (hasStraggler) {
        straggler = deq.back();
        deq.pop_back();
    }

    CustomCompare comp;

    for (size_t i = 0; i < deq.size(); i += 2) {
        if (comp(deq[i + 1], deq[i])) {
            pairs.push_back(std::make_pair(deq[i], deq[i + 1]));
        } else {
            pairs.push_back(std::make_pair(deq[i + 1], deq[i]));
        }
    }

    std::deque<int> mainChain;
    for (size_t i = 0; i < pairs.size(); ++i) {
        mainChain.push_back(pairs[i].first);
    }
    
    sortDeque(mainChain);

    std::deque<std::pair<int, int> > sortedPairs;
    for (size_t i = 0; i < mainChain.size(); ++i) {
        for (size_t j = 0; j < pairs.size(); ++j) {
            if (mainChain[i] == pairs[j].first) {
                sortedPairs.push_back(pairs[j]);
                break;
            }
        }
    }

    std::deque<int> result = mainChain;
    result.push_front(sortedPairs[0].second); // Deque特有の高速な先頭挿入

    int jacobsthal[] = {1, 3, 5, 11, 21, 43, 85, 171, 341, 683, 1365, 2731, 5461, 10923};
    size_t numPairs = sortedPairs.size();
    size_t lastInserted = 1;

    for (int k = 1; k < 14; ++k) {
        size_t targetIndex = jacobsthal[k];
        if (targetIndex > numPairs) targetIndex = numPairs;

        for (size_t i = targetIndex; i > lastInserted; --i) {
            int loser = sortedPairs[i - 1].second;
            int winner = sortedPairs[i - 1].first;

            std::deque<int>::iterator winnerPos = std::find(result.begin(), result.end(), winner);
            std::deque<int>::iterator pos = std::lower_bound(result.begin(), winnerPos, loser, comp);
            result.insert(pos, loser);
        }
        lastInserted = targetIndex;
        if (lastInserted >= numPairs) break;
    }

    if (hasStraggler) {
        std::deque<int>::iterator pos = std::lower_bound(result.begin(), result.end(), straggler, comp);
        result.insert(pos, straggler);
    }

    deq = result;
}

// --- プログラムのメインフロー ---
void PmergeMe::execute(int argc, char** argv) {
    if (!validateInput(argc, argv)) {
        std::cerr << "Error" << std::endl;
        return;
    }

    std::cout << "Before: ";
    for (size_t i = 0; i < _rawInput.size(); ++i) {
        std::cout << _rawInput[i] << (i + 1 == _rawInput.size() ? "" : " ");
    }
    std::cout << std::endl;

    // --- Vectorの計測 ---
    PmergeMe::comparisonCount = 0; // Vectorのソート前にカウントをリセット
    struct timeval startVec, endVec;
    gettimeofday(&startVec, NULL);
    std::vector<int> vecInput(_rawInput.begin(), _rawInput.end());
    sortVector(vecInput);
    gettimeofday(&endVec, NULL);
    long timeVec = (endVec.tv_sec - startVec.tv_sec) * 1000000 + (endVec.tv_usec - startVec.tv_usec);
    int comparisonsVec = PmergeMe::comparisonCount; // Vectorでの比較回数を保存

    // --- Dequeの計測 ---
    PmergeMe::comparisonCount = 0; // Dequeのソート前にカウントをリセット
    struct timeval startDeq, endDeq;
    gettimeofday(&startDeq, NULL);
    std::deque<int> deqInput(_rawInput.begin(), _rawInput.end());
    sortDeque(deqInput);
    gettimeofday(&endDeq, NULL);
    long timeDeq = (endDeq.tv_sec - startDeq.tv_sec) * 1000000 + (endDeq.tv_usec - startDeq.tv_usec);
    int comparisonsDeq = PmergeMe::comparisonCount; // Dequeでの比較回数を保存

    // --- 結果の出力 ---
    std::cout << "After:  ";
    for (size_t i = 0; i < vecInput.size(); ++i) {
        std::cout << vecInput[i] << (i + 1 == vecInput.size() ? "" : " ");
    }
    std::cout << std::endl;

    std::cout << "Time to process a range of " << vecInput.size()
              << " elements with std::vector : " << timeVec << " us" << std::endl;
    std::cout << "Time to process a range of " << deqInput.size()
              << " elements with std::deque  : " << timeDeq << " us" << std::endl;

    // （比較回数の表示）
    // std::cout << "[Debug] Comparisons made (Vector): " << comparisonsVec << std::endl;
    // std::cout << "[Debug] Comparisons made (Deque):  " << comparisonsDeq << std::endl;
}