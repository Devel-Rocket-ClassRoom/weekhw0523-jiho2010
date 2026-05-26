#include <iostream>
#include <time.h>
#include "Week5-1_P3.h"

using namespace std;

void Homework04_Run()
{
	srand(time(0));
	printf("4. 도둑 잡기 만들기\n\n");
	int P_Money = 0, B_Money = 0, P_Select = 0, C = 0, N = 0, W = 0;
	printf("시작 금액 10000원이 지급 됩니다.\n+10000\n\n");
	P_Money += 10000;
	printf("[소지금 : %d]\n", P_Money);
	while (P_Money > 100)
	{
		if (W == 0)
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

			printf("\n[배팅금 : %d]\n", B_Money);
			P_Money -= B_Money;
		}
		else if (W == 1)
		{
			if (B_Money * 2 > P_Money)
			{
				printf("\n추가로 지불할 금액이 없습니다. 다음 게임을 진행해주세요.\n");
				W = 0;
				continue;
			}
			else if (B_Money > P_Money)
			{
				printf("\n배팅 금액이 소지금액을 넘었습니다. 다시 배팅해주세요.\n");
				continue;
			}
			P_Money -= B_Money * 2;
			B_Money += B_Money * 2;
			printf("\n[배팅금:% d]\n", B_Money);
		}

		printf("[소지금 : %d]\n\n", P_Money);
		printf("-----게임을 시작합니다.-----\n\n");
		printf("=========================\n");
		printf("     1      2      3\n");
		printf("=========================\n");
		printf("카드를 골라주세요. : ");
		cin >> P_Select;

		char DrawCrad[3] = { 0, };
		HW514_Draw_Card(DrawCrad);
		C = HW514_Check_Card(DrawCrad, P_Select);
		if ( C == 0)
		{
			printf("승리\n배팅금의 2배로 지급됩니다.\n");
			P_Money += (B_Money * 2);
			printf("[소지금 : %d]\n", P_Money);
			W = 0;
		}
		else if(C == 1)
		{
			printf("패배\n1. 다음 게임을 시작한다.\n2. 배팅금의 2배를 추가로 지불하고 한번 더 한다.\n");
			cin >> N;
			if (N == 1)
			{
				B_Money = 0;
				printf("[소지금 : %d]\n", P_Money);
				W = 0;
			}
			else if (N == 2)
			{
				printf("[소지금 : %d]\n", P_Money);
				W = 1;
			}
		}
	}
	printf("\n소지금이 부족하여 게임이 종료 됩니다.\n");
}

void HW514_Draw_Card(char* Car)
{
	char Card[12] = { 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', '@'};
	char DrawCard[3] = { 0, };
	int i = 0, Draw = 0;

	do
	{
		Draw = rand() % 11;
		if (i > 0 && DrawCard[i - 1] == Card[Draw])
		{
			continue;
		}
		DrawCard[i] = Card[Draw];
		i++;
	} while (i != 2);
	DrawCard[2] = Card[11];

	HW514_Shuffle_Card(DrawCard);

	printf("\n=========================\n");
	printf("     %c      %c      %c\n", DrawCard[0], DrawCard[1], DrawCard[2]);
	printf("========================= (조커 = @)\n");

	Car[0] = DrawCard[0];
	Car[1] = DrawCard[1];
	Car[2] = DrawCard[2];
}

void HW514_Shuffle_Card(char* Card)
{
	int x = 0, r = 0;
	for (int i = 3 - 1; i >= 0; i--)
	{
		r = rand() % (i + 1);
		x = Card[i];
		Card[i] = Card[r];
		Card[r] = x;
	}
}

int HW514_Check_Card(char Car[], int Sel)
{
	int S = Sel, V = 0;
	if (Car[S - 1] == '@')
	{
		V = 0;
	}
	else
	{
		V = 1;
	}
	return V;
}

