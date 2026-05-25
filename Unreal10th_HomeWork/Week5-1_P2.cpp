#include <iostream>
#include <time.h>
#include "Week5-1_P2.h"

using namespace std;

void Homework03_Run()
{
	srand(time(0));
	printf("3. 슬롯 머신 게임 만들기\n\n");
	int P_Money = 0, B_Money = 0;
	printf("시작 금액 10000원이 지급 됩니다.\n+10000\n\n");
	P_Money += 10000;
	printf("[소지금 : %d]\n", P_Money);
	while (P_Money > 100)
	{
		printf("\n얼마를 배팅하시겠습니까? (최소 배팅 100원)\n");
		cin >> B_Money;
		if (B_Money < 100)
		{
			printf("\n배팅 금액은 최소 100원입니다. 다시 배팅해주세요.\n");
			continue;
		}
		else if (B_Money > P_Money)
		{
			printf("\n배팅 금액이 소지금액을 넘었습니다. 다시 배팅해주세요.\n");
			continue;
		}
		printf("\n-%d\n\n[배팅금 : %d]\n", B_Money, B_Money);
		P_Money -= B_Money;
		printf("[소지금 : %d]\n\n", P_Money);
		printf("-----게임을 시작합니다.-----\n\n");
		P_Money += HW513_Play_Game(B_Money);
		printf("[소지금 : %d]\n", P_Money);
	}
	printf("\n소지금이 부족하여 게임이 종료 됩니다.\n");
}


int HW513_Play_Game(int Bet)
{
	int N1 = 0, N2 = 0, N3 = 0;
	N1 = rand() % 9 + 1;
	N2 = rand() % 9 + 1;
	N3 = rand() % 9 + 1;

	printf("=========================\n");
	printf("     %d      %d      %d\n", N1, N2, N3);
	printf("=========================\n");

	if (N1 == 7 && N2 == 7 && N3 == 7)
	{
		printf("축하합니다! 잭팟입니다!! 배팅금의 10000배가 지급됩니다.\n");
		Bet *= 10000;
		printf("+%d\n\n", Bet);
	}
	else if (N1 == N2 && N2 == N3)
	{
		printf("축하합니다! 배팅금의 50배가 지급됩니다.\n");
		Bet *= 50;
		printf("+%d\n\n", Bet);
	}
	else
	{
		printf("꽝입니다! 다시 도전해 주세요.\n\n");
		Bet *= 0;
	}

	return Bet;
}
