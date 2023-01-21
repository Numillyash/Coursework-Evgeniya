#include <string>
#include <string.h>
#include <iostream>
#include <ctime>
#include <stdio.h>
#include <fstream>
#include <windows.h>

// graphical defines

#define bt_quit_id 101
#define bt_start_id 102
#define bt_autosolve_id 103
#define bt_load_sudoku_id 108
#define static_status_id 104
#define bt_check_id 109

#define bt_diff_easy_id 105
#define bt_diff_normal_id 106
#define bt_diff_hard_id 107

#define IDM_FILE_NEW 10
#define IDM_FILE_OPEN 20
#define IDM_FILE_QUIT 30

using namespace std;

// structs

enum difficult {
	easy = 1,
	normal,
	hard
};

struct grid_cells {
	int value;
	int line;
	int row; // like column
	int sector;
	int used; // using while checking used or not
	int number; // from 0 to 80 of all field
};

grid_cells field[9][9];
grid_cells field_for_game[9][9];

bool you_win = 0; // 0 - no, 1 - yes
bool you_use_autosolve = 0; // 0 - no, 1 - yes
bool show_flag_winner = 0; //full board flag

int difficult_of_game = 1; // default easy

// functions for change cells

void transposing() {
	int tmp = 0;
	for (int i = 0; i != 9; i++) {
		for (int j = i; j != 9; j++) {
			swap(field[i][j].value, field[j][i].value);
		}
	}
}

void swap_lines_in_district() {
	// get random district and random lines (district это группы по 3 сектора по горизонтали)

	int district = rand() % 3;
	int line1 = rand() % 3;
	int line2 = rand() % 3;

	while (line1 == line2) {
		line2 = rand() % 3;
	}

	// get really indexes of lines

	if (district == 1) {
		line1 += 3;
		line2 += 3;
	}
	else if (district == 2) {
		line1 += 6;
		line2 += 6;
	}

	// swaping lines
	for (int j = 0; j != 9; j++) {
		swap((*(*(field+line1)+j)).value, (*(*(field + line2) + j)).value);
	}
}

void swap_rows_in_district() {
	// get random district and random row (district это группы по 3 сектора по вертикали)

	int district = rand() % 3;
	int row1 = rand() % 3;
	int row2 = rand() % 3;

	while (row1 == row2) {
		row2 = rand() % 3;
	}

	// get really indexes of rows

	if (district == 1) {
		row1 += 3;
		row2 += 3;
	}
	else if (district == 2) {
		row1 += 6;
		row2 += 6;
	}

	// swaping rows
	for (int i = 0; i != 9; i++) {
		swap(field[i][row1].value, field[i][row2].value);
	}
}

void swap_districts_horizontal() {
	// get 2 random districts to swaping

	int district1 = rand() % 3;
	int district2 = rand() % 3;

	while (district1 == district2) {
		district2 = rand() % 3;
	}

	// swaping lines in districts

	if ((district1 == 0 && district2 == 1) || (district1 == 1 && district2 == 0)) {
		for (int j = 0; j != 9; j++) {
			swap(field[0][j].value, field[3][j].value);
			swap(field[1][j].value, field[4][j].value);
			swap(field[2][j].value, field[5][j].value);
		}
	}
	else if ((district1 == 0 && district2 == 2) || (district1 == 2 && district2 == 0)) {
		for (int j = 0; j != 9; j++) {
			swap(field[0][j].value, field[6][j].value);
			swap(field[1][j].value, field[7][j].value);
			swap(field[2][j].value, field[8][j].value);
		}
	}
	else if ((district1 == 1 && district2 == 2) || (district1 == 2 && district2 == 1)) {
		for (int j = 0; j != 9; j++) {
			swap(field[3][j].value, field[6][j].value);
			swap(field[4][j].value, field[7][j].value);
			swap(field[5][j].value, field[8][j].value);
		}
	}
}

void swap_districts_vertical() {
	// get 2 random districts to swaping

	int district1 = rand() % 3;
	int district2 = rand() % 3;

	while (district1 == district2) {
		district2 = rand() % 3;
	}

	// swaping rows in districts

	if ((district1 == 0 && district2 == 1) || (district1 == 1 && district2 == 0)) {
		for (int i = 0; i != 9; i++) {
			swap(field[i][0].value, field[i][3].value);
			swap(field[i][1].value, field[i][4].value);
			swap(field[i][2].value, field[i][5].value);
		}
	}
	else if ((district1 == 0 && district2 == 2) || (district1 == 2 && district2 == 0)) {
		for (int i = 0; i != 9; i++) {
			swap(field[i][0].value, field[i][6].value);
			swap(field[i][1].value, field[i][7].value);
			swap(field[i][2].value, field[i][8].value);
		}
	}
	else if ((district1 == 1 && district2 == 2) || (district1 == 2 && district2 == 1)) {
		for (int i = 0; i != 9; i++) {
			swap(field[i][3].value, field[i][6].value);
			swap(field[i][4].value, field[i][7].value);
			swap(field[i][5].value, field[i][8].value);
		}
	}
}

// generate function

void generate_field(int help_var_for_difficult) {

	int number_of_every_cell = 0;

	// initialization field (create base field)   // indexing from 0 to 8 (i - line, j - row)
	for (int i = 0; i != 9; i++) {
		for (int j = 0; j != 9; j++) {
			// init number of cell

			field[i][j].number = number_of_every_cell;
			number_of_every_cell++;

			// init values for base field

			if (i == 0) {
				field[i][j].value = j + 1;
			}
			else if (i == 1) {
				field[i][j].value = (j + 4) % 9;
			}
			else if (i == 2) {
				field[i][j].value = (j + 7) % 9;
			}
			else if (i == 3) {
				field[i][j].value = (j + 2) % 9;
			}
			else if (i == 4) {
				field[i][j].value = (j + 5) % 9;
			}
			else if (i == 5) {
				field[i][j].value = (j + 8) % 9;
			}
			else if (i == 6) {
				field[i][j].value = (j + 3) % 9;
			}
			else if (i == 7) {
				field[i][j].value = (j + 6) % 9;
			}
			else if (i == 8) {
				field[i][j].value = (j + 9) % 9;
			}

			if (field[i][j].value == 0) {
				field[i][j].value = 9;
			}

			// init other

			field[i][j].line = i;
			field[i][j].row = j;
			field[i][j].used = 0; // filled

			// init sectors (from 0 to 8)
			if (i / 3 == 0 && j / 3 == 0) {
				field[i][j].sector = 0;
			}
			else if (i / 3 == 0 && j/3 == 1) {
				field[i][j].sector = 1;
			}
			else if (i / 3 == 0 && j / 3 == 2) {
				field[i][j].sector = 2;
			}
			else if ((i >= 3 && i <= 5) && j <= 2) {
				field[i][j].sector = 3;
			}
			else if ((i >= 3 && i <= 5) && (j >= 3 && j <= 5)) {
				field[i][j].sector = 4;
			}
			else if ((i >= 3 && i <= 5) && (j >= 6 && j <= 8)) {
				field[i][j].sector = 5;
			}
			else if ((i >= 6 && i <= 8) && j <= 2) {
				field[i][j].sector = 6;
			}
			else if ((i >= 6 && i <= 8) && (j >= 3 && j <= 5)) {
				field[i][j].sector = 7;
			}
			else if ((i >= 6 && i <= 8) && (j >= 6 && j <= 8)) {
				field[i][j].sector = 8;
			}
		}
	}

	// change cells in field (тусуем ячейки с помощью функций транспонирования и перемещения)

	int type_of_func = 0;
	int count_changes = (rand() % 10000) + 100; // min 100 iterations

	for (int j = 0; j != count_changes - 50; j++) {
		swap_lines_in_district();
		swap_rows_in_district();
	}

	for (int i = 0; i != count_changes; i++) {
		type_of_func = rand() % 5;

		switch (type_of_func) {
		case 0:
			transposing();
			break;
		case 1:
			swap_lines_in_district();
			break;
		case 2:
			swap_rows_in_district();
			break;
		case 3:
			swap_districts_horizontal();
			break;
		case 4:
			swap_districts_vertical();
			break;
		}
	}

	for (int i = 0; i != 9; i++) {
		for (int j = 0; j != 9; j++) {
			field_for_game[i][j].value = field[i][j].value;
			field_for_game[i][j].line = field[i][j].line;
			field_for_game[i][j].row = field[i][j].row;
			field_for_game[i][j].sector = field[i][j].sector;
			field_for_game[i][j].used = field[i][j].used;
			field_for_game[i][j].number = field[i][j].number;
		}
	}

	// delete random cells with need difficult

	// set up difficult

	enum difficult choosen_difficult; // standart - easy;

	switch (help_var_for_difficult) {
	case 1:
		choosen_difficult = easy;
		break;
	case 2:
		choosen_difficult = normal;
		break;
	case 3:
		choosen_difficult = hard;
		break;
	default:
		choosen_difficult = easy;
		break;
	}

	// deleting with difficult

	int random_line = -1;
	int random_row = -1;
	int cells_to_delete = -1;
	bool flag_empty_line_or_row = 1;
	int counter_empty_lines_or_rows = 0;

	if (choosen_difficult == easy) { // not an empty lines or rows
		cells_to_delete = 81 - ((rand() % 6) + 30);
		for (int k = 0; k != cells_to_delete; k++) { // leave on field only 30 - 35 cells
			random_line = rand() % 9;
			random_row = rand() % 9;

			while (field_for_game[random_line][random_row].used == 1) {
				random_line = rand() % 9;
				random_row = rand() % 9;
			}

			field_for_game[random_line][random_row].used = 1; //unfilled
			field_for_game[random_line][random_row].value = 0; // delete cell
		}

		// now check count of empty lines and rows (in easy - 0)
		flag_empty_line_or_row = 1; // 1 - empty, 0 - no

		for (int i = 0; i != 9; i++) { // first check lines
			flag_empty_line_or_row = 1;
			random_row = -1;
			for (int j = 0; j != 9; j++) {
				if (field_for_game[i][j].value != 0) {
					flag_empty_line_or_row = 0;
					break;
				}
			}
			if (flag_empty_line_or_row == 1) { // line empty, back 1 cell
				random_row = rand() % 9;
				field_for_game[i][random_row].value = field[i][random_row].value;
			}
		}

		for (int j = 0; j != 9; j++) { // second check rows
			flag_empty_line_or_row = 1;
			random_line = -1;
			for (int i = 0; i != 9; i++) {
				if (field_for_game[i][j].value != 0) {
					flag_empty_line_or_row = 0;
					break;
				}
			}
			if (flag_empty_line_or_row == 1) { // row empty, back 1 cell
				random_line = rand() % 9;
				field_for_game[random_line][j].value = field[random_line][j].value;
			}
		}
	}
	else if (choosen_difficult == normal) {
		cells_to_delete = 81 - ((rand() % 6) + 25);
		for (int k = 0; k != cells_to_delete; k++) { // leave on field only 25 - 30 cells
			random_line = rand() % 9;
			random_row = rand() % 9;

			while (field_for_game[random_line][random_row].used == 1) {
				random_line = rand() % 9;
				random_row = rand() % 9;
			}

			field_for_game[random_line][random_row].used = 1;
			field_for_game[random_line][random_row].value = 0; // delete cell
		}

		// now check count of empty lines and rows (in normal - 1)
		flag_empty_line_or_row = 1; // 1 - empty, 0 - no
		counter_empty_lines_or_rows = 0;

		for (int i = 0; i != 9; i++) { // first check lines
			flag_empty_line_or_row = 1;
			random_row = -1;
			for (int j = 0; j != 9; j++) {
				if (field_for_game[i][j].value != 0) {
					flag_empty_line_or_row = 0;
					break;
				}
			}
			if (flag_empty_line_or_row == 1) { // more 1 line empty, back 1 cell
				counter_empty_lines_or_rows++;
				if (counter_empty_lines_or_rows > 1) {
					random_row = rand() % 9;
					field_for_game[i][random_row].value = field[i][random_row].value;
				}
			}
		}

		counter_empty_lines_or_rows = 0;
		for (int j = 0; j != 9; j++) { // second check rows
			flag_empty_line_or_row = 1;
			random_line = -1;
			for (int i = 0; i != 9; i++) {
				if (field_for_game[i][j].value != 0) {
					flag_empty_line_or_row = 0;
					break;
				}
			}
			if (flag_empty_line_or_row == 1) { // more 1 row empty, back 1 cell
				counter_empty_lines_or_rows++;
				if (counter_empty_lines_or_rows > 1) {
					random_line = rand() % 9;
					field_for_game[random_line][j].value = field[random_line][j].value;
				}
			}
		}
	}
	else if (choosen_difficult == hard) {
		cells_to_delete = 81 - ((rand() % 6) + 20);
		for (int k = 0; k != cells_to_delete; k++) { // leave on field only 20 - 25 cells
			random_line = rand() % 9;
			random_row = rand() % 9;

			while (field_for_game[random_line][random_row].used == 1) {
				random_line = rand() % 9;
				random_row = rand() % 9;
			}

			field_for_game[random_line][random_row].used = 1;
			field_for_game[random_line][random_row].value = 0; // delete cell
		}

		// now check count of empty lines and rows (in hard - 2)
		flag_empty_line_or_row = 1; // 1 - empty, 0 - no
		counter_empty_lines_or_rows = 0;

		for (int i = 0; i != 9; i++) { // first check lines
			flag_empty_line_or_row = 1;
			random_row = -1;
			for (int j = 0; j != 9; j++) {
				if (field_for_game[i][j].value != 0) {
					flag_empty_line_or_row = 0;
					break;
				}
			}
			if (flag_empty_line_or_row == 1) { // more 2 line empty, back 1 cell
				counter_empty_lines_or_rows++;
				if (counter_empty_lines_or_rows > 2) {
					random_row = rand() % 9;
					field_for_game[i][random_row].value = field[i][random_row].value;
				}
			}
		}

		counter_empty_lines_or_rows = 0;
		for (int j = 0; j != 9; j++) { // second check rows
			flag_empty_line_or_row = 1;
			random_line = -1;
			for (int i = 0; i != 9; i++) {
				if (field_for_game[i][j].value != 0) {
					flag_empty_line_or_row = 0;
					break;
				}
			}
			if (flag_empty_line_or_row == 1) { // more 2 row empty, back 1 cell
				counter_empty_lines_or_rows++;
				if (counter_empty_lines_or_rows > 2) {
					random_line = rand() % 9;
					field_for_game[random_line][j].value = field[random_line][j].value;
				}
			}
		}
	}

	return;
}

// check for win

bool check_win_or_not() {
	// 1 step, check if field == field_for_game
	bool inside_flag = 1;

	for (int i = 0; i != 9; i++) {
		for (int j = 0; j != 9; j++) {
			if (field_for_game[i][j].value != field[i][j].value) {
				inside_flag = 0;
				break;
			}
		}
		if (inside_flag == 0) {
			break;
		}
	}

	if (inside_flag == 1) {
		return 1;
	}

	// 2 step, check sudoku's rules, if all right, then 1, else 0
	int ethalon_array_line_and_row[9] = { 1, 2, 3, 4, 5, 6, 7, 8, 9 };
	int temp_array_line_and_row[9] = { 0 };
	// check lines
	for (int i = 0; i != 9; i++) {
		for (int k = 0; k != 9; k++) {
			temp_array_line_and_row[k] = 0;
		}
		for (int j = 0; j != 9; j++) {
			temp_array_line_and_row[j] = field_for_game[i][j].value;
		}
		// sorting temp array and compare with ethalon
		for (int k = 0; k != 9; k++) {
			for (int h = 0; h != 9; h++) {
				if (temp_array_line_and_row[h] > temp_array_line_and_row[k]) {
					swap(temp_array_line_and_row[h], temp_array_line_and_row[k]);
				}
			}
		}
		for (int k = 0; k != 9; k++) {
			if (temp_array_line_and_row[k] != ethalon_array_line_and_row[k]) {
				return 0;
			}
		}
	}

	// check rows
	for (int j = 0; j != 9; j++) {
		for (int k = 0; k != 9; k++) {
			temp_array_line_and_row[k] = 0;
		}
		for (int i = 0; i != 9; i++) {
			temp_array_line_and_row[i] = field_for_game[i][j].value;
		}
		// sorting temp array and compare with ethalon
		for (int k = 0; k != 9; k++) {
			for (int h = 0; h != 9; h++) {
				if (temp_array_line_and_row[h] > temp_array_line_and_row[k]) {
					swap(temp_array_line_and_row[h], temp_array_line_and_row[k]);
				}
			}
		}
		for (int k = 0; k != 9; k++) {
			if (temp_array_line_and_row[k] != ethalon_array_line_and_row[k]) {
				return 0;
			}
		}
	}

	// check sectors
	int index = 0;
	for (int q = 0; q != 9; q++) { // q - sectors in order from 0 to 8
		index = 0;
		for (int k = 0; k != 9; k++) {
			temp_array_line_and_row[k] = 0;
		}
		//get from sector numbers in array
		for (int i = 0; i != 9; i++) {
			for (int j = 0; j != 9; j++) {
				if (field_for_game[i][j].sector == q) {
					temp_array_line_and_row[index] = field_for_game[i][j].value;
					index++;
				}
			}
		}
		// sorting temp array and compare with ethalon
		for (int k = 0; k != 9; k++) {
			for (int h = 0; h != 9; h++) {
				if (temp_array_line_and_row[h] > temp_array_line_and_row[k]) {
					swap(temp_array_line_and_row[h], temp_array_line_and_row[k]);
				}
			}
		}
		for (int k = 0; k != 9; k++) {
			if (temp_array_line_and_row[k] != ethalon_array_line_and_row[k]) {
				return 0;
			}
		}
	}

	// all done
	return 1;
}

// solver with counter of solves and funcs for checking cell

int checker(int x, int y, int number) { // x - line, y - row; number can't be a 0
	// check horizontal line
	for (int j = 0; j != 9; j++) {
		if (number == field_for_game[x][j].value) {
			return 0;
		}
	}

	// check vertical row
	for (int i = 0; i != 9; i++) {
		if (number == field_for_game[i][y].value) {
			return 0;
		}
	}

	// check sector
	for (int i = 0; i != 9; i++) {
		for (int j = 0; j != 9; j++) {
			if ((field_for_game[i][j].sector == field_for_game[x][y].sector) && (field_for_game[i][j].value == number)) {
				return 0;
			}
		}
	}

	return 1;
}


int solver_try() { // x - line, y - row
	/*bool flag_not_a_full_solve = false;

	int x = 0;
	int y = 0;*/
	////ищем пустую клутку
	//for (int i = 0; i != 9; i++) {
	//	for (int j = 0; j != 9; j++) {
	//		if (!field_for_game[i][j].value) {
	//			x = i;
	//			y = j;
	//			flag_not_a_full_solve = true;
	//			break;
	//		}
	//	}
	//	if (flag_not_a_full_solve) {
	//		break;
	//	}
	//}
	//// Можно сделать список с пустыми клетками

	////если флаг не был поднят - решение полное
	//if (!flag_not_a_full_solve) {
	//	return 1;
	//}

	int flag_not_a_full_solve = 0;

	int x = 0;
	int y = 0;
	//ищем пустую клутку
	for (int i = 0; i != 9; i++) {
		for (int j = 0; j != 9; j++) {
			if (field_for_game[i][j].value == 0) {
				x = i;
				y = j;
			}
		}
	}



	//если клетка найдена то поднимаем флаг неполного решения
	flag_not_a_full_solve = 0;
	for (int i = 0; i != 9; i++) {
		for (int j = 0; j != 9; j++) {
			if (field_for_game[i][j].value == 0) {
				flag_not_a_full_solve = 1;
				break;
			}
		}
		if (flag_not_a_full_solve == 1) {
			break;
		}
	}

	//если флаг не был поднят - решение полное
	if (flag_not_a_full_solve == 0) {
		return 1;
	}

	//флаг был поднят, подставляем число, проверяем на соотвестствие правилам судоку
	//опять заходим в фунцию перебора:
	//возвращает 0 - обнуляем текущее значение возвращаемся на шаг назад 
	//возвращает 1 - или выход из функции или переход на след чило (зависит от стека вызовов)
	for (int num = 1; num <= 9; num++) {
		if (checker(x, y, num) == 1) {
			field_for_game[x][y].value = num;

			if (solver_try() == 1) {
				return 1;
			}

			field_for_game[x][y].value = 0;
		}
	}
	// концепция "что сюда можно поставить"
	// добавить замер времени
	return 0;
}

// about 
void About(HWND hwnd) {

	HMENU hMenubar;
	HMENU hMenu;

	hMenubar = CreateMenu();
	hMenu = CreateMenu();

	AppendMenuW(hMenu, MF_STRING, IDM_FILE_NEW, L"Autors:");
	AppendMenuW(hMenu, MF_STRING, IDM_FILE_OPEN, L"Ratkova Evgeniya ");
	AppendMenuW(hMenu, MF_STRING, IDM_FILE_QUIT, L"2022");
	AppendMenuW(hMenu, MF_SEPARATOR, 0, NULL);
	AppendMenuW(hMenu, MF_STRING, IDM_FILE_QUIT, L"Group: 4851001/10001");

	AppendMenuW(hMenubar, MF_POPUP, (UINT_PTR)hMenu, L"About program");
	SetMenu(hwnd, hMenubar);
}

// graphical messages interpretator
LRESULT WINAPI WndProc(HWND hwnd, UINT message, WPARAM wparam, LPARAM lparam) {
	if (message == WM_DESTROY) { // close a window
		PostQuitMessage(0);
	}
	else if (message == WM_CREATE) {
		About(hwnd);
	}
	else if (message == WM_COMMAND) {
		if (LOWORD(wparam) == bt_quit_id) { // quit game === close window
			PostQuitMessage(0);
		}
		if (LOWORD(wparam) == bt_start_id) { // start new game (generate new field)
			// make FALSE all flags
			you_win = 0;
			you_use_autosolve = 0;
			show_flag_winner = 0;

			// destroy "YOU WIN!" text
			HWND temp_hwnd = GetDlgItem(hwnd, static_status_id);
			SetWindowTextA(temp_hwnd, "");

			// regenerate field
			generate_field(difficult_of_game);

			int id_of_cells = 0;
			for (int i = 0; i != 9; i++) {
				for (int j = 0; j != 9; j++) {
					temp_hwnd = GetDlgItem(hwnd, id_of_cells);

					if (field_for_game[i][j].value == 0) {
						SendMessageA(temp_hwnd, EM_SETREADONLY, 0, 0);
						SetWindowTextA(temp_hwnd, "");
					}
					else {
						SendMessageA(temp_hwnd, EM_SETREADONLY, 1, 0);
						SetWindowTextA(temp_hwnd, to_string(field_for_game[i][j].value).c_str());
					}

					__asm {
						mov eax, id_of_cells
						add eax, 1 //inc eax
						mov id_of_cells, eax
					}
				}
			}
		}
		if (LOWORD(wparam) == bt_load_sudoku_id) {
			ifstream users_sudoku("users_sudoku.txt");

			// check if file open without errors
			if (!users_sudoku) {
				PostQuitMessage(0);
			}

			// make FALSE all flags
			you_win = 0;
			you_use_autosolve = 0;
			show_flag_winner = 0;

			// destroy "YOU WIN!" text
			HWND temp_hwnd = GetDlgItem(hwnd, static_status_id);
			SetWindowTextA(temp_hwnd, "");

			// reading from file and load to field_for_game !!!!!!!!! only in special format
			string line_of_users_sudoku = "";
			string temp = "";

			int x = 0;
			int y = 0;
			while (getline(users_sudoku, line_of_users_sudoku)) {
				for (int i = 0; i < line_of_users_sudoku.length(); i++) {
					if (isdigit(line_of_users_sudoku[i]) != 0 && line_of_users_sudoku[i] != ' ') {
						temp = line_of_users_sudoku[i];
						field_for_game[x][y].value = stoi(temp);
					}
					else if (line_of_users_sudoku[i] == ' ') {
						y++;
					}
					else {
						PostQuitMessage(0);
					}
				}
				y = 0;
				__asm {
					mov eax, x
					add eax, 1
					mov x, eax
				}

				line_of_users_sudoku = "";
			}

			users_sudoku.close();

			// draw users sudoku in field
			int id_of_cells = 0;
			for (int i = 0; i != 9; i++) {
				for (int j = 0; j != 9; j++) {
					temp_hwnd = GetDlgItem(hwnd, id_of_cells);

					if (field_for_game[i][j].value == 0) {
						SendMessageA(temp_hwnd, EM_SETREADONLY, 0, 0);
						SetWindowTextA(temp_hwnd, "");
					}
					else {
						SendMessageA(temp_hwnd, EM_SETREADONLY, 1, 0);
						SetWindowTextA(temp_hwnd, to_string(field_for_game[i][j].value).c_str());
					}

					id_of_cells++;
				}
			}
		}
		if (LOWORD(wparam) == bt_check_id) {

			bool full_field_or_not = 1;

			for (int i = 0; i < 9; i++) {
				for (int j = 0; j < 9; j++) {

					if (field_for_game[i][j].value == 0) {
						full_field_or_not = 0;
						break;
					}
				}
				if (full_field_or_not == 0) {
					break;
				}
			}
			show_flag_winner = full_field_or_not;
			if (full_field_or_not == 1) {
				you_win = check_win_or_not();
			}

		}
		if (LOWORD(wparam) == bt_autosolve_id) { // using autosolve
			you_use_autosolve = 1;
			if (solver_try() == 0) {
				HWND temp_hwnd;
				int id_of_cells = 0;
				for (int i = 0; i != 9; i++) {
					for (int j = 0; j != 9; j++) {
						temp_hwnd = GetDlgItem(hwnd, id_of_cells);

						SendMessageA(temp_hwnd, EM_SETREADONLY, 1, 0);
						SetWindowTextA(temp_hwnd, "");

						id_of_cells++;
					}
				}

				temp_hwnd = GetDlgItem(hwnd, static_status_id);
				SetWindowTextA(temp_hwnd, "CAN'T SOLVE");
			}
			else {
				HWND temp_hwnd;
				int id_of_cells = 0;
				for (int i = 0; i != 9; i++) {
					for (int j = 0; j != 9; j++) {
						temp_hwnd = GetDlgItem(hwnd, id_of_cells);

						SendMessageA(temp_hwnd, EM_SETREADONLY, 1, 0);
						SetWindowTextA(temp_hwnd, to_string(field_for_game[i][j].value).c_str());

						id_of_cells++;
					}
				}

				temp_hwnd = GetDlgItem(hwnd, static_status_id);
				SetWindowTextA(temp_hwnd, "AUTOSOLVE");
			}
		}
		if (LOWORD(wparam) == bt_diff_easy_id) {
			difficult_of_game = 1;
		}
		if (LOWORD(wparam) == bt_diff_normal_id) {
			difficult_of_game = 2;
		}
		if (LOWORD(wparam) == bt_diff_hard_id) {
			difficult_of_game = 3;
		}
		for (int i = 0; i != 9; i++) { // inputing numbers
			for (int j = 0; j != 9; j++) {
				if (field_for_game[i][j].number == LOWORD(wparam)) {
					// read input value
					int nc = HIWORD(wparam);

					char buffer[4];
					GetWindowTextA(HWND(lparam), buffer, 4);

					if (nc == EN_UPDATE) {
						field_for_game[i][j].value = atoi(buffer);

						bool full_field_or_not = 1;

						// check to fill or not all field
						for (int k = 0; k != 9; k++) {
							for (int h = 0; h != 9; h++) {
								if (field_for_game[k][h].value == 0) {
									full_field_or_not = 0;
									break;
								}
							}
							if (full_field_or_not == 0) {
								break;
							}
						}
						// start check winner if not a 0 in field
						if (full_field_or_not == 1) {
							you_win = check_win_or_not();
						}
					}
				}
			}
		}
	}
	else {
		return DefWindowProcA(hwnd, message, wparam, lparam);
	}
}

// main code (graphical with call generate and checker)

int main() {
	srand(time(NULL));

	// generate first field from start game (with easy difficult)
	generate_field(difficult_of_game);

	// graphical block
	//create all windows, buttons, cells and other

	WNDCLASSA wcl;
	memset(&wcl, 0, sizeof(WNDCLASSA));
	wcl.lpszClassName = "Sudoku_window";
	wcl.lpfnWndProc = WndProc;

	RegisterClassA(&wcl);

	HWND hwnd;
	hwnd = CreateWindowA("Sudoku_window", "Sudoku", WS_OVERLAPPEDWINDOW ^ WS_THICKFRAME ^ WS_MAXIMIZEBOX,
		600, 300, 405, 560, NULL, NULL, NULL, NULL);

	HDC dc = GetDC(hwnd);
	SelectObject(dc, GetStockObject(DC_BRUSH));
	SetDCBrushColor(dc, RGB(255, 204, 229));
	ShowWindow(hwnd, SW_SHOWNORMAL);
	SelectObject(dc, GetStockObject(DC_PEN));
	SetDCPenColor(dc, RGB(255, 204, 229));
	Rectangle(dc, 0, 0, 405, 560);
	ShowWindow(hwnd, SW_SHOWNORMAL);

	// all graph elements

	HWND bt_quit = CreateWindowA("button", "Quit",
		WS_VISIBLE | WS_CHILD,
		10, 10, 110, 20,
		hwnd, HMENU(bt_quit_id), NULL, NULL);

	HWND bt_start = CreateWindowA("button", "Start new game",
		WS_VISIBLE | WS_CHILD,
		140, 10, 110, 20,
		hwnd, HMENU(bt_start_id), NULL, NULL);

	HWND bt_ckeck = CreateWindowA("button", "Check",
		WS_VISIBLE | WS_CHILD,
		140, 40, 110, 20,
		hwnd, HMENU(bt_check_id), NULL, NULL);

	HWND bt_autosolve = CreateWindowA("button", "Autosolve",
		WS_VISIBLE | WS_CHILD,
		270, 10, 110, 20,
		hwnd, HMENU(bt_autosolve_id), NULL, NULL);

	HWND bt_load_sudoku = CreateWindowA("button", "Load sudoku",
		WS_VISIBLE | WS_CHILD,
		150, 460, 90, 20,
		hwnd, HMENU(bt_load_sudoku_id), NULL, NULL);

	// create winner status
	HWND static_status = CreateWindowA("static", "",
		WS_VISIBLE | WS_CHILD | WS_BORDER | ES_CENTER,
		150, 380, 90, 20,
		hwnd, HMENU(static_status_id), NULL, NULL);

	// create difficult radiobutton
	HWND bt_easy = CreateWindowA("button", "Easy", // default
		WS_VISIBLE | WS_CHILD | WS_BORDER | ES_CENTER | BS_AUTORADIOBUTTON,
		25, 420, 90, 20,
		hwnd, HMENU(bt_diff_easy_id), NULL, NULL);

	HWND bt_normal = CreateWindowA("button", "Normal",
		WS_VISIBLE | WS_CHILD | WS_BORDER | ES_CENTER | BS_AUTORADIOBUTTON,
		150, 420, 90, 20,
		hwnd, HMENU(bt_diff_normal_id), NULL, NULL);

	HWND bt_hard = CreateWindowA("button", "Hard",
		WS_VISIBLE | WS_CHILD | WS_BORDER | ES_CENTER | BS_AUTORADIOBUTTON,
		275, 420, 90, 20,
		hwnd, HMENU(bt_diff_hard_id), NULL, NULL);

	int id_of_every_cell = 0; // number of every cell from 0 to 80

	// create graphical field
	for (int i = 80; i != 350; i += 30) {
		for (int j = 50; j != 320; j += 30) {
			if (field_for_game[(i - 80) / 30][(j - 50) / 30].value == 0) {
				CreateWindowA("edit", "",
					WS_VISIBLE | WS_CHILD | WS_BORDER | ES_CENTER | ES_NUMBER,
					j, i, 30, 30,
					hwnd, HMENU(id_of_every_cell), NULL, NULL);
			}
			else {
				CreateWindowA("edit", to_string(field_for_game[(i - 80) / 30][(j - 50) / 30].value).c_str(),
					WS_VISIBLE | WS_CHILD | WS_BORDER | ES_CENTER | ES_NUMBER | ES_READONLY,
					j, i, 30, 30,
					hwnd, HMENU(id_of_every_cell), NULL, NULL);
			}
			id_of_every_cell++;
		}
	}

	// messages interpreter

	MSG msg;
	while (GetMessage(&msg, NULL, 0, 0)) {
		TranslateMessage(&msg);
		DispatchMessage(&msg);

		// set status of winner
		if (you_win && !you_use_autosolve) {
			SetWindowTextA(static_status, "CORRECT");
		}
		else if (!you_win && !you_use_autosolve && show_flag_winner) {
			SetWindowTextA(static_status, "MISTAKES");
		}
	}

	return 0;
}