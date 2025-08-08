#include <iostream>
#include <vector>
#include <algorithm>

class Mine {
public:
    int n, m, k;
    std::vector<std::vector<char>> matrix;

    Mine(int rows, int cols, int range) {
        n = rows;
        m = cols;
        k = range;
        matrix.resize(n, std::vector<char>(m));
    }

    void input() {
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                std::cin >> matrix[i][j];
            }
        }
    }

    bool isEmpty(int x, int y) {
        return matrix[x][y] == '.';
    }

    int countBoundaryGold(int cx, int cy) {
        int collected = 0;
        int top = std::max(0, cx - k);
        int bottom = std::min(n - 1, cx + k);
        int left = std::max(0, cy - k);
        int right = std::min(m - 1, cy + k);

        for (int i = top; i <= bottom; ++i) {
            for (int j = left; j <= right; ++j) {
                if (matrix[i][j] == 'g') {
                    if (i == cx - k || i == cx + k || j == cy - k || j == cy + k) {
                        collected++;
                    }
                }
            }
        }
        return collected;
    }
};

class TNT {
public:
    int maxGold = 0;

    void explosion(Mine& mine) {
        maxGold = 0;  
        for (int i = 0; i < mine.n; ++i) {
            for (int j = 0; j < mine.m; ++j) {
                if (mine.isEmpty(i, j)) {
                    int gold = mine.countBoundaryGold(i, j);
                    maxGold = std::max(maxGold, gold);
                }
            }
        }
    }

    void printResult() {
        std::cout << maxGold << std::endl;
    }
};

int main() {
    int T;
    std::cin >> T;

    while (T--) {
        int n, m, k;
        std::cin >> n >> m >> k;

        Mine mine(n, m, k);
        mine.input();

        TNT tnt;
        tnt.explosion(mine);
        tnt.printResult();
    }

    return 0;
}
