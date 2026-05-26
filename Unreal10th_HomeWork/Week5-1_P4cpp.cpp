#include <iostream>
#include <time.h>
#include "Week5-1_P4.h"

using namespace std;

void Homework05_Run()
{
	printf("5. 미로 탈출 게임에 랜덤 인카운터를 추가하여 적과의 턴제 전투 만들기\n\n");
	// 미로 크기
	const int MazeRows = 10;
	const int MazeCols = 20;
	// 미로 배열
	int Maze[MazeRows][MazeCols] =
	{
		{1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
		{1,2,0,0,0,1,0,0,0,0,1,0,0,1,0,0,0,1,0,1},
		{1,1,1,1,0,1,0,1,1,0,1,0,1,1,0,1,0,1,0,1},
		{1,0,0,1,0,0,0,1,0,0,0,0,0,0,0,1,0,0,0,1},
		{1,0,1,1,1,1,0,1,1,1,0,1,1,1,0,1,1,1,0,1},
		{1,0,0,0,0,1,0,0,0,1,0,0,0,1,0,0,0,1,0,1},
		{1,1,1,1,0,1,1,1,0,1,1,1,0,1,1,1,0,1,1,1},
		{1,0,0,1,0,0,0,1,0,0,0,1,0,0,0,1,0,0,3,1},
		{1,0,1,1,1,1,0,1,1,1,0,1,1,1,0,1,1,1,0,1},
		{1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
	};
	// 플레이어 좌표
	int PlayerRows = 0, PlayerCols = 0, D = 0;
	// 방향입력
	char Dir;
	// 이동 검사
	int P = 0;
	// 적 조우 확률
	int R = 0, EP = 25;
	// 시작 위치 찾기
	Find_StartPoint(Maze, MazeRows, MazeCols, PlayerRows, PlayerCols);
	// 출력
	printf("=== 텍스트 미로 탈출 게임 ===\n");
	while (1)
	{
		MazeMap_print(Maze, MazeRows, MazeCols, PlayerRows, PlayerCols);
		printf("이동할 수 있는 방향을 선택하세요 (w: 위, s: 아래, a: 왼쪽, d: 오른쪽)\n");
		Check_Maze_CanMove(Maze, PlayerRows, PlayerCols);
		
		printf("방향 입력: ");
		cin >> Dir;
		// 플레이어 이동
		Move_Player(Dir, PlayerRows, PlayerCols);
		// 이동 검사
		P = Check_MovePoint(Maze, PlayerRows, PlayerCols);
		if (P == 1)
		{// 혹시 벽으로 이동하면
			printf("\n그곳은 벽입니다.\n\n");
			BackMove_Player(Dir, PlayerRows, PlayerCols);
		}
		else if (P == 3)
		{// 도착 지점에 도착하면
			break;
		}
		else if (P == 0)
		{// 적과조우
			R = rand() % EP;
			if (R == 1)
			{
				D = Fight_Monster();
				if (D == 1)
				{
					break;
				}
			}
		}
	}
	if (D == 1)
	{
		printf("\n플레이어가 사망하여 게임이 종료됩니다.\n");
	}
	else
	{
		printf("\n축하합니다! 탈출에 성공하였습니다.\n");
	}
}

void Find_StartPoint(int Array[][20], int Rows, int Cols, int& P_Row, int& P_Col)
{
	for (int i = 0; i < Rows; i++)
	{
		for (int j = 0; j < Cols; j++)
		{
			if (Array[i][j] == 2)
			{
				P_Row = i;
				P_Col = j;
			}

		}
	}
}

void MazeMap_print(int Array[][20], int Rows, int Cols, int P_Row, int P_Col)
{
	for (int i = 0; i < Rows; i++)
	{
		for (int j = 0; j < Cols; j++)
		{
			if (i == P_Row && j == P_Col)
			{
				printf("%c", 'P');
				continue;
			}
			switch (Array[i][j])
			{
			case 0:
				printf("%c", '.');
				break;
			case 1:
				printf("%c", '#');
				break;
			case 2:
				printf("%c", 'S');
				break;
			case 3:
				printf("%c", 'E');
				break;
			}
		}
		printf("\n");
	}
	printf("\n");
}

void Check_Maze_CanMove(int Array[][20], int P_Row, int P_Col)
{
	if (Array[P_Row - 1][P_Col] != 1)
	{
		printf("w(↑) ");
	}
	if (Array[P_Row + 1][P_Col] != 1)
	{
		printf("s(↓) ");
	}
	if (Array[P_Row][P_Col - 1] != 1)
	{
		printf("a(←) ");
	}
	if (Array[P_Row][P_Col + 1] != 1)
	{
		printf("d(→) ");
	}
	printf("\n");
}

void Move_Player(char MoPo, int& P_Row, int& P_Col)
{
	if (MoPo == 'w')
	{
		P_Row--;
	}
	else if (MoPo == 's')
	{
		P_Row++;
	}
	else if (MoPo == 'a')
	{
		P_Col--;
	}
	else if (MoPo == 'd')
	{
		P_Col++;
	}
}

int Check_MovePoint(int Array[][20], int P_Row, int P_Col)
{
	int Point = 0;
	if (Array[P_Row][P_Col] == 1)
	{
		Point = 1;
	}
	else if (Array[P_Row][P_Col] == 3)
	{
		Point = 3;
	}
	return Point;
}

void BackMove_Player(char MoPo, int& P_Row, int& P_Col)
{
	if (MoPo == 'w')
	{
		P_Row++;
	}
	else if (MoPo == 's')
	{
		P_Row--;
	}
	else if (MoPo == 'a')
	{
		P_Col++;
	}
	else if (MoPo == 'd')
	{
		P_Col--;
	}
}

int Fight_Monster()
{
	int Cr_P = 10, At_P = 0;
	int P_Hp = 100, E_Hp = 100, P_At = 0, E_At = 0, P_Ch = 0, Cr = 0, D = 0;

	printf("======[적 출현]======\n\n");
	while (P_Hp > 0 && E_Hp > 0)
	{
		At_P = (rand() % 11) + 5;
		P_At = At_P;
		At_P = (rand() % 11);
		E_At = At_P;
		printf("-----------------------\n");
		printf("\t\t적 : %d/1000\n\n", E_Hp);
		printf("플레이어 : %d/1000\n", P_Hp);
		printf("-----------------------\n");
		printf("1. 공격  2. 도망\n");
		printf("무엇을 하시겠습니까? : ");
		cin >> P_Ch;
		if (P_Ch == 2)
		{
			printf("\n도망칠 수 없습니다.\n\n");
			continue;
		}
		else
		{
			Cr = rand() % Cr_P;
			if (Cr == 1)
			{
				printf("\n플레이어가 크리티컬 공격을 하였습니다. 적에게 %d의 피해를 줍니다.\n", P_At * 2);
				E_Hp -= P_At * 2;
			}
			else
			{
				printf("\n플레이어가 공격을 하였습니다. 적에게 %d의 피해를 줍니다.\n", P_At);
				E_Hp -= P_At;
			}
			if (E_Hp > 0)
			{
				printf("\n적이 공격하였습니다. 플레이어에게 %d의 피해를 줍니다.\n\n", E_At);
				P_Hp -= E_At;
			}
		}
	}
	if (E_Hp <= 0)
	{
		printf("적이 사망하였습니다.\n\n");
	}
	else if (P_Hp <= 0)
	{
		printf("플레이어가 사망하였습니다.\n\n");
		D = 1;
	}
	return D;
}
