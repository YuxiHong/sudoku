#include <fstream>
#include <vector>

using namespace std;

class Solution { //您的提交打败了 3.02% 的提交!
public:
  bool isValid(vector<vector<int>> &board, int row, int col, int num) {
    for (int i = 0; i < 9; i++) {
      if ( // 判断board[row,col]所在行是否存在相同的数字num
          board[row][i] == num ||
          // 判断board[row,col]所在列是否存在相同的数字num
          board[i][col] == num ||
          // 判断board[row,col]所在九宫格是否存在相同的数字num
          board[(size_t)(row / 3) * 3 + i / 3][(size_t)(col / 3) * 3 + i % 3] ==
              num) {
        return false;
      }
    }
    //目前board[row,col]填入val合法，返回true
    return true;
  }

  bool backTrack(vector<vector<int>> &board, int i, int j) {
    int m = 9, n = 9;
    // 到达第n列，越界，换到下一行第0列重新开始
    if (j == n) {
      return backTrack(board, i + 1, 0);
    }
    // 到达第m行，说明找到可行解，触发 base case
    if (i == m) {
      return true;
    }

    // 如果有预设数字，不用我们穷举
    if (board[i][j] != 0) {
      return backTrack(board, i, j + 1);
    }

    for (int num = 1; num <= 9; num++) {

      if (isValid(board, i, j, num)) { // 将合法的备选数字填入
        board[i][j] = num;
      } else { // 如果遇到不合法的数字，就跳过
        continue;
      }

      // 如果找到一个可行解，立即结束
      if (backTrack(board, i, j + 1)) {
        return true;
      }
      // 撤回选择
      board[i][j] = 0;
    }
    // 穷举完1~9，依然没有找到可行解，此路不通
    return false;
  }

  /**
   * @param board: the sudoku puzzle
   * @return: nothing
   */
  void solveSudoku(vector<vector<int>> &board) {
    // write your code here
    backTrack(board, 0, 0);
  }
};

vector<vector<int>> readTxt() {
  // *************************读txt文件*******************************
  vector<vector<int>> board(9, vector<int>(9));
  ifstream readFile("./iofile/sudoku.txt");

  //读入数独题
  for (int i = 0; i < 9; i++) {
    for (int j = 0; j < 9; j++) {
      readFile >> board[i][j];
    }
  }

  readFile.close();
  return board;
}

void writeTxt(vector<vector<int>> &board) {
  // *************************写txt文件*******************************

  // ofstream OutFile;            //实例一个写文件对象

  // OutFile.open("Test1.xlsx"); //创建一个Test.txt文本，并且打开Test.txt文件

  ofstream outFile(
      "./iofile/ans.txt"); //利用构造函数创建txt文本，并且打开该文本

  //把board写入txt文件
  outFile << "author:Michael Hong" << endl
          << "remote:https://bitbucket.org/michael_hong/workspace/projects/GAME"
          << endl;
  for (int i = 0; i < 9; i++) {
    for (int j = 0; j < 9; j++) {
      outFile << board[i][j] << " ";
      if (j % 3 == 2) {
        outFile << "   ";
      }
    }
    outFile << endl;
    if (i % 3 == 2) {
      outFile << endl;
    }
  }

  outFile.close();
  //关闭Test.txt文件
  return;
}

int main() {
  vector<vector<int>> board = readTxt();
  Solution().solveSudoku(board);
  writeTxt(board);

  return 0;
}