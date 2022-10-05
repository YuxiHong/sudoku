#include "pch.h"
#include "Algorithm.h"

bool Sudoku::isValid(std::vector<std::vector<int>> board, int row, int col, int num) {
	for (int i = 0; i < 9; i++) {
		if (// 判断board[row,col]所在行是否存在相同的数字num
			board[row][i] == num ||
			// 判断board[row,col]所在列是否存在相同的数字num
			board[i][col] == num ||
			// 判断board[row,col]所在九宫格是否存在相同的数字num
			board[(size_t)(row / 3) * 3 + i / 3][(size_t)(col / 3) * 3 + i % 3] == num) {
			return false;
		}
	}
	//目前board[row,col]填入val合法，返回true
	return true;
}

bool Sudoku::backTrack(std::vector<std::vector<int>>& board, int i, int j) {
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

		if (isValid(board, i, j, num)) {// 将合法的备选数字填入				
			board[i][j] = num;
		}
		else {// 如果遇到不合法的数字，就跳过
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
void Sudoku::solveSudoku(std::vector<std::vector<int>>& board) {
	// write your code here
	backTrack(board, 0, 0);
}
