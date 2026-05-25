#pragma once

//	5. 미로 탈출 게임에 랜덤 인카운터를 추가하여 적과의 턴제 전투 만들기
//		- Homework05_Run(); 함수로 실행 가능해야 함.
//		- HP는 100으로 시작
//		- 공격을 할 때 상대방에게 5~15의 데미지를 준다.
//		- 10 % 의 확률로 크리티컬이 발생해 2배의 데미지를 준다.
//		- 상대방의 HP가 0 이하가 되면 승리한다.

// 실행 함수
void Homework05_Run();

// 시작지점 찾기
void Find_StartPoint(int Array[][20], int Rows, int Cols, int& P_Row, int& P_Col);

// 맵출력
void MazeMap_print(int Array[][20], int Rows, int Cols, int P_Row, int P_Col);

// 이동가능곳 출력
void Check_Maze_CanMove(int Array[][20], int P_Row, int P_Col);

// 플레이어 이동
void Move_Player(char MoPo, int& P_Row, int& P_Col);

// 이동가능한지 체크
int Check_MovePoint(int Array[][20], int P_Row, int P_Col);

// 원래자리로 이동(이동불가해서)
void BackMove_Player(char MoPo, int& P_Row, int& P_Col);

// 적과 전투
int Fight_Monster();