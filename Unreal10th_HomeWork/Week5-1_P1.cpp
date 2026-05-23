#include <iostream>
#include "Week5-1_P1.h"

using namespace std;

void Homework02_Run()
{
	int Number = 0, Value = 0;
	printf("2. 자리수 분리해서 합치기(입력은 자리 수 제한 없음)\n");
	printf("숫자를 입력해 주세요 : ");
	cin >> Number;
	int Length = HW512_Find_length(Number);
	Value = HW512_Num_Sum(Number, Length);
	printf("모든 자리수의 합은 %d 입니다.", Value);
}

int HW512_Find_length(int Num)
{
	int Len = 0;
	while (Num > 0)
	{
		Num /= 10;
		Len++;
	}
	return Len;
}

int HW512_Num_Sum(int Num, int Len)
{
	int Sum = 0;
	for (int i = 0; i < Len; i++)
	{
		Sum += (Num % 10);
		Num /= 10;
	}
	return Sum;
}
