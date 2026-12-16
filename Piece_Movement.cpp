#include "Shogi.h"


bool senete(char ch) {
	return (ch >= 'a' && ch <= 'z');
}

bool gote(char ch) {
	return (ch >= 'A' && ch <= 'Z');
}

bool currentplayer(char player,char piece) {
	if (player == 'S') return senete(piece);
	if (player == 'G') return gote(piece);
	return false;
}

bool pathclear(const Shogi* sh, int r1, int c1, int r2, int c2) {
	int dr = 0;
	int dc = 0;
	if (r2 > r1) dr = 1;
	if (r2 < r1) dr = -1;
	if (c2 > c1) dc = 1;
	if (c2 < c1) dc = -1;
	int r = r1 + dr;
	int c = c1 + dc;
	while (r != r2 || c != c2) {
		if (sh->BOARD[r][c] != ' ') {
			return false;
		}
		r = r + dr;
		c = c + dc;
	}
	return true;
}

bool validpawnmove(char piece, int r1, int c1, int r2, int c2) {
	int dr = r2 - r1;
	int dc = c2 - c1;
	if (piece == 'p') return (dr == -1 && dc == 0);
	if (piece == 'P') return (dr == 1 && dc == 0);
	return false;
}

bool validkingmove(char piece, int r1, int c1, int r2, int c2) {
	int dr = r2 - r1;
	int dc = c2 - c1;
	
	return(dr >= -1 && (dr <= 1 && dc >= -1) && (dc <= 1 && (dr != 0 || dc != 0)));
}

bool validlancemove(char piece, int r1, int c1, int r2, int c2) {
	int dr = r2 - r1;
	int dc = c2 - c1;
	if (piece == 'l') return (dr < 0 && dc == 0);
	if (piece == 'L') return (dr > 0 && dc == 0);
	return false;
}

bool validknightmove(char piece, int r1, int c1, int r2, int c2) {
	int dr = r2 - r1;
	int dc = c2 - c1;
	if (piece == 'n') return (dr == -2 && (dc == 1 || dc == -1));
	if (piece == 'N') return (dr == 2 && (dc == 1 || dc == -1));
	return false;
}

bool validsilvermove(char piece, int r1, int c1, int r2, int c2) {
	int dr = r2 - r1;
	int dc = c2 - c1;
	if (piece == 's') return ((dr == -1 && (dc >= -1 && dc <= 1)) || (dr == 1 && (dc == -1 || dc == 1)));
	if (piece == 'S') return ((dr == 1 && (dc >= -1 && dc <= 1)) || (dr == -1 && (dc == -1 || dc == 1)));
	return false;
}

bool validgoldmove(char piece, int r1, int c1, int r2, int c2) {
	int dr = r2 - r1;
	int dc = c2 - c1;
	if (piece == 'g') return ((dr == -1 && (dc >= -1 && dc <= 1)) || (dr == 0 && (dc == -1 || dc == 1)) || (dr == 1 && dc == 0));
	if (piece == 'G') return ((dr == 1 && (dc >= -1 && dc <= 1)) || (dr == 0 && (dc == -1 || dc == 1)) || (dr == -1 && dc == 0));
	return false;
}

bool validrookmove(char piece, int r1, int c1, int r2, int c2) {
	int dr = r2 - r1;
	int dc = c2 - c1;
	return((dr != 0 && dc == 0) || (dr == 0 && dc != 0));
}

bool validbishopmove(char piece, int r1, int c1, int r2, int c2) {
	int dr = r2 - r1;
	int dc = c2 - c1;
	return ((dr != 0 && dc != 0) && (dr == dc || dr == -dc));
}


bool piecereach(const Shogi* sh, char start, int r1, int c1, int r2, int c2) {
	if (sh->promoted[r1][c1]) return promotedReach(sh, start, r1, c1, r2, c2);
	switch (start) {
	case 'p': {
	case 'P':
		return validpawnmove(start, r1, c1, r2, c2);
	}
	case 'k': {
	case 'K':
		return validkingmove(start, r1, c1, r2, c2);
	}
	case 'l': {
	case 'L':
		if (validlancemove(start, r1, c1, r2, c2)) {
			return pathclear(sh, r1, c1, r2, c2);
		}
		break;
	}
	case 'n': {
	case 'N':
		return validknightmove(start, r1, c1, r2, c2);
	}
	case 's': {
	case 'S':
		return validsilvermove(start, r1, c1, r2, c2);
	}
	case 'g': {
	case 'G':
		return validgoldmove(start, r1, c1, r2, c2);
	}
	case 'r': {
	case 'R':
		if (validrookmove(start, r1, c1, r2, c2)) {
			return pathclear(sh, r1, c1, r2, c2);
		}
		break;
	case 'b': {
	case 'B':
		if (validbishopmove(start, r1, c1, r2, c2)) {
			return pathclear(sh, r1, c1, r2, c2);
		}
		break;
	}
	}
	default:
		break;
	}
	return false;
}

bool kingincheck(const Shogi* sh, char player) {
	char myking = (player == 'S') ? 'k' : 'K';
	char opponent = (player == 'S') ? 'G' : 'S';
	int kingR = -1;
	int kingC = -1;
	for (int r = 0;r < MAX_TILES;r++) {
		for (int c = 0;c < MAX_TILES;c++) {
			if (sh->BOARD[r][c] == myking) {
				kingR = r;
				kingC = c;
				break;
			}
		}
		if (kingR != -1)
			break;
	}
	if (kingR == -1)
		return false;
	for (int r = 0;r < MAX_TILES;r++) {
		for (int c = 0;c < MAX_TILES;c++) {
			char piece = sh->BOARD[r][c];
			if (currentplayer(opponent, piece)) {
				if (piecereach(sh, piece, r, c, kingR, kingC)) {
					return true;
				}
			}
		}
	}
	return false;
}


int gethandIndex(char piece) {
	if (piece >= 'A' && piece <= 'Z') {
		piece = piece - 'A' + 'a';
	}
	switch (piece) {
	case 'p':
		return 0;
	case 'l':
		return 1;
	case 'n':
		return 2;
	case 's':
		return 3;
	case 'g':
		return 4;
	case 'b':
		return 5;
	case 'r':
		return 6;
	default: 
		return -1;
	}
}


bool validmove(const Shogi* sh, int r1, int c1, int r2, int c2) {
	if (r1 < 0 || r1 >= MAX_TILES || c1 < 0 || c1 >= MAX_TILES) return false;
	if (r2 < 0 || r2 >= MAX_TILES || c2 < 0 || c2 >= MAX_TILES) return false;
	if (r1 == r2 && c1 == c2) return false;
	char start = sh->BOARD[r1][c1];
	char target = sh->BOARD[r2][c2];
	if (!currentplayer(sh->Current_Player, start)) return false;
	if (currentplayer(sh->Current_Player, target)) return false;
	if (!piecereach(sh, start, r1, c1, r2, c2)) return false;

	Shogi temp = *sh;
	temp.promoted[r2][c2] = temp.promoted[r1][c1];
	temp.promoted[r1][c1] = false;
	temp.BOARD[r2][c2] = temp.BOARD[r1][c1];
	temp.BOARD[r1][c1] = ' ';
	if (kingincheck(&temp, sh->Current_Player)) {
		cout << "King is in check (Learn to play dumbahh)" << endl;
		return false;
	}
	return true;
}

void boardclick(Shogi* sh, int r, int c) {
	if (r < 0 || r >= MAX_TILES || c < 0 || c >= MAX_TILES) return;
	char selectedpiece = sh->BOARD[r][c];
	if (!sh->selectel){
		if (currentplayer(sh->Current_Player, selectedpiece)) {
			sh->selectrow = r;
			sh->selectcol = c;
			sh->selectel = true;
			cout << "Piece Has been selected at " << r << "," << c << endl;
		}
		return;
	}
	if (currentplayer(sh->Current_Player, selectedpiece)) {
		sh->selectrow = r;
		sh->selectcol = c;
		cout << "Piece changed to " << r << "," << c << endl;
		return;
	}
	if (validmove(sh, sh->selectrow, sh->selectcol, r, c)) {
		char capturedpiece = sh->BOARD[r][c];
		if (capturedpiece != ' ') {
			int id = gethandIndex(capturedpiece);
			if (id != -1) {
				if (sh->Current_Player == 'S') {
					sh->sentehand[id]++;
				}
				else {
					sh->gotehand[id]++;
				}
			}
		}
		bool promote = decidePromotion(sh, sh->selectrow, sh->selectcol, r, c);
		sh->BOARD[r][c] = sh->BOARD[sh->selectrow][sh->selectcol];
		sh->BOARD[sh->selectrow][sh->selectcol] = ' ';
		sh->promoted[r][c] = promote;
		sh->promoted[sh->selectrow][sh->selectcol] = false;
		sh->Current_Player = (sh->Current_Player == 'S') ? 'G' : 'S';
		cout << "Piece moved to " << r << " , " << c << endl;
		cout << "Next turn is " << sh->Current_Player << endl;
	}
	else {
		cout << "Boink You made a wrong move" << endl;
	}
	sh->selectel = false;
	sh->selectrow = -1;
	sh->selectcol = -1;
}