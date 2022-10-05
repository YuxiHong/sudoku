#pragma once
#include <vector>

class Sudoku
{
public:
	bool isValid(std::vector<std::vector<int>> board, int row, int col, int num);
	bool backTrack(std::vector<std::vector<int>>& board, int i, int j);
	void solveSudoku(std::vector<std::vector<int>>& board);
};

