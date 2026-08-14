#define MAX_ACCOUNT 100
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

struct Account
{
	char date[20];
	int money;
	int type;         // 1= 수입, 2 = 지출
	char category[20];
	char memo[50];
};

void inputIncome(
	struct Account account[MAX_ACCOUNT],
	int *accountCount,
	int *cash
){
	int money;
	if (*accountCount >= MAX_ACCOUNT)
	{
		printf("\n수입 내역이 가득 찼습니다.\n");
		return;
	}
	printf("\n날짜와 금액, 분류와 메모를 적어주세요.\n");
	printf("형식 : 26-07-20) 날짜 : ");

	scanf("%19s", account[*accountCount].date); // 날짜 입력

	printf("\n(숫자만 입력하세요. 단위는 원입니다.) \n수입 입력 : ");  // 수입 입력

	scanf("%d", &money); // 수입 입력
	if (money <= 0)
	{
		printf("0보다 큰 금액만 입력 할 수 있습니다.\n");
		return;
	}

	printf("분류 : ");

	scanf("%19s", account[*accountCount].category); // 분류 입력

	printf("메모 : ");

	scanf(" %49[^\n]", account[*accountCount].memo); // 메모 입력
	
	account[*accountCount].money = money;
	account[*accountCount].type = 1;


	(*accountCount)++;
	*cash += money;

	printf("%d원이 입력 되었습니다. \n현재 잔액 : %d원\n", money, *cash);


}

void inputExpense(
	struct Account account[MAX_ACCOUNT],
	int* accountCount,
	int* cash
)
{
	int money;
	if (*accountCount >= MAX_ACCOUNT)
	{
		printf("\n지출 내역이 가득 찼습니다.\n");
		return;
	}

	printf("\n날짜와 금액, 분류와 메모를 적어주세요.\n");
	printf("형식 : 26-07-20) 날짜 : ");

	scanf("%19s", account[*accountCount].date); // 날짜 입력

	printf("\n(숫자만 입력하세요. 단위는 원입니다.) \n지출 입력 : ");

	scanf("%d", &money); // 지출 입력
	if (money <= 0)
	{
		printf("0보다 큰 금액만 입력 할 수 있습니다.\n");
		return;
	}
	if (*cash < money)
	{
		printf("잔액보다 큰 금액은 지출 할 수 없습니다.\n");
		return;
	}


	printf("분류 : ");

	scanf("%19s", account[*accountCount].category); // 분류 입력

	printf("메모 : ");

	scanf(" %49[^\n]", account[*accountCount].memo); // 메모 입력



	account[*accountCount].money = money;
	account[*accountCount].type = 2;

	(*accountCount)++;
	*cash -= money;

	printf("%d원이 지출되었습니다. \n현재 잔액 : %d원\n", money, *cash);
}

void showHistory(struct Account account[], int accountCount)
{
	printf("\n======= 내역 조회 =======\n"); // 내역 조회

	if (accountCount == 0)
	{
		printf("저장된 내역이 없습니다.\n");
		printf("=========================\n");
		return;
	}
	for (int i = 0; i < accountCount; i++)
	{
		if (account[i].type == 1)
		{
			printf("--------------------------------------\n");
			printf("%d.\n", i + 1);
			printf("날짜 : %s\n구분 : 수입\n금액 : %d원\n분류 : %s\n메모 : %s\n", account[i].date, account[i].money, account[i].category, account[i].memo);
			printf("--------------------------------------\n");

		}
		else if (account[i].type == 2)
		{
			printf("--------------------------------------\n");
			printf("%d.\n", i + 1);
			printf("날짜 : %s\n구분 : 지출\n금액 : %d원\n분류 : %s\n메모 : %s\n", account[i].date, account[i].money, account[i].category, account[i].memo);
			printf("--------------------------------------\n");
		}
	}
}

void showTotalIncome(struct Account account[], int accountCount)
{
	printf("\n======== 총 수입 ========\n"); // 총 수입
	int everyIncome = 0;
	for (int i = 0; i < accountCount; i++)
	{
		if (account[i].type == 1)
		{
			everyIncome += account[i].money;

		}
	}
	printf("총 수입 : %d원\n", everyIncome);
};

void showTotalExpense(struct Account account[], int accountCount)
{
	printf("\n======== 총 지출 ========\n"); // 총 지출
	int everyExpense = 0;
	for (int i = 0; i < accountCount; i++)
	{
		if (account[i].type == 2)
		{
			everyExpense += account[i].money;
		}
	}
	printf("총 지출 : %d원\n", everyExpense);
}
void showBalance(int *cash)
{
	printf("\n현재 잔액 : %d원\n", *cash); // 현재 잔액
}
void saveData(struct Account account[], int accountCount)
{
	FILE* fp;

	fp = fopen("account.txt", "w");

	if (fp == NULL)
	{
		printf("파일 열기에 실패했습니다.\n");
		return;
	}

	
	for (int i = 0; i < accountCount; i++)
	{
		fprintf(
			fp,
			"%s %d %d %s %s\n",
			account[i].date,
			account[i].money,
			account[i].type,
			account[i].category,
			account[i].memo);
	}
	fclose(fp);
	printf("데이터 저장이 완료되었습니다.\n");
}
void loadData(
	struct Account account[MAX_ACCOUNT],
	int *accountCount,
	int *cash 
)
{
	FILE* fp = fopen("account.txt", "r");

	if (fp == NULL)
	{
		printf("저장된 파일이 없습니다.\n");
		return;
	}

	*accountCount = 0;
	*cash = 0;

	while (
		*accountCount < MAX_ACCOUNT &&
		fscanf(
			fp,
			"%19s %d %d %19s %49[^\n]",
			account[*accountCount].date,
			&account[*accountCount].money,
			&account[*accountCount].type,
			account[*accountCount].category,
			account[*accountCount].memo
		) == 5
		)
	{
		if (account[*accountCount].type == 1)
		{
			*cash += account[*accountCount].money;
		}
		else if (account[*accountCount].type == 2)
		{
			*cash -= account[*accountCount].money;
		}

		(*accountCount)++;
	}

	fclose(fp);

	printf("%d개의 내역을 불러왔습니다.\n", *accountCount);
	printf("현재 잔액: %d원\n", *cash);
}
void deleteAccount(
	struct Account account[MAX_ACCOUNT],
	int* accountCount,
	int* cash
)
{
	int deleteNumber;
	int deleteIndex;

	if (*accountCount == 0)
	{
		printf("삭제할 내역이 없습니다.\n");
		return;
	}

	printf("삭제할 내역 번호 : ");
	scanf("%d", &deleteNumber);

	if (deleteNumber < 1 || deleteNumber > *accountCount)
	{
		printf("정확한 번호를 작성해 주세요. %d번은 없습니다.\n",
			deleteNumber);
		return;
	}

	deleteIndex = deleteNumber - 1;

	if (account[deleteIndex].type == 1)
	{
		*cash -= account[deleteIndex].money;
	}
	else if (account[deleteIndex].type == 2)
	{
		*cash += account[deleteIndex].money;
	}

	for (int i = deleteIndex; i < *accountCount - 1; i++)
	{
		account[i] = account[i + 1];
	}

	(*accountCount)--;

	printf("%d번 내역이 삭제되었습니다.\n", deleteNumber);
	printf("현재 잔액 : %d원\n", *cash);
}
void modifyAccount(
	struct Account account[MAX_ACCOUNT],
	int* accountCount,
	int* cash
)
{
	int modifyNumber;
	int modifyIndex;
	int modifyMenu;

	// 수정할 내역이 있는지 확인
	if (*accountCount == 0)
	{
		printf("수정할 내역이 없습니다.\n");
		return;
	}

	// 수정할 내역 선택
	printf("수정할 내역 번호 : ");
	scanf("%d", &modifyNumber);

	if (modifyNumber < 1 || modifyNumber > *accountCount)
	{
		printf("정확한 번호를 작성해 주세요. %d번은 없습니다.\n",
			modifyNumber);
		return;
	}

	// 사용자 번호 → 배열 인덱스
	modifyIndex = modifyNumber - 1;

	// 선택한 내역 출력
	printf("\n======= 선택한 내역 =======\n");
	printf("날짜 : %s\n", account[modifyIndex].date);

	if (account[modifyIndex].type == 1)
	{
		printf("구분 : 수입\n");
	}
	else if (account[modifyIndex].type == 2)
	{
		printf("구분 : 지출\n");
	}

	printf("금액 : %d원\n", account[modifyIndex].money);
	printf("분류 : %s\n", account[modifyIndex].category);
	printf("메모 : %s\n", account[modifyIndex].memo);
	printf("===========================\n");

	// 수정할 항목 선택
	printf("1. 날짜\n");
	printf("2. 구분\n");
	printf("3. 금액\n");
	printf("4. 분류\n");
	printf("5. 메모\n");
	printf("수정할 항목 : ");
	scanf("%d", &modifyMenu);


	// 1. 날짜 수정
	if (modifyMenu == 1)
	{
		printf("현재 날짜 : %s\n", account[modifyIndex].date);
		printf("새로운 날짜 : ");

		scanf("%19s", account[modifyIndex].date);

		printf("날짜가 수정되었습니다.\n");
	}


	// 2. 구분 수정
	else if (modifyMenu == 2)
	{
		int newType;

		printf("수입이라면 1, 지출이라면 2를 입력해주세요 : ");
		scanf("%d", &newType);

		// 잘못된 값이면 원본을 건드리지 않음
		if (newType != 1 && newType != 2)
		{
			printf("1 또는 2만 입력할 수 있습니다.\n");
			return;
		}

		// 기존 기록 취소
		if (account[modifyIndex].type == 1)
		{
			*cash -= account[modifyIndex].money;
		}
		else if (account[modifyIndex].type == 2)
		{
			*cash += account[modifyIndex].money;
		}

		// 새로운 구분 저장
		account[modifyIndex].type = newType;

		// 새로운 기록 적용
		if (account[modifyIndex].type == 1)
		{
			*cash += account[modifyIndex].money;
		}
		else if (account[modifyIndex].type == 2)
		{
			*cash -= account[modifyIndex].money;
		}

		printf("구분이 수정되었습니다.\n");
	}


	// 3. 금액 수정
	else if (modifyMenu == 3)
	{
		int newMoney;

		printf("현재 금액 : %d원\n", account[modifyIndex].money);
		printf("새로운 금액 : ");
		scanf("%d", &newMoney);

		if (newMoney <= 0)
		{
			printf("0보다 큰 금액만 입력할 수 있습니다.\n");
			return;
		}

		// 기존 기록 취소
		if (account[modifyIndex].type == 1)
		{
			*cash -= account[modifyIndex].money;
		}
		else if (account[modifyIndex].type == 2)
		{
			*cash += account[modifyIndex].money;
		}

		// 새로운 금액 저장
		account[modifyIndex].money = newMoney;

		// 새로운 기록 적용
		if (account[modifyIndex].type == 1)
		{
			*cash += account[modifyIndex].money;
		}
		else if (account[modifyIndex].type == 2)
		{
			*cash -= account[modifyIndex].money;
		}

		printf("금액이 수정되었습니다.\n");
	}


	// 4. 분류 수정
	else if (modifyMenu == 4)
	{
		printf("현재 분류 : %s\n", account[modifyIndex].category);
		printf("분류를 수정하세요 : ");

		scanf("%19s", account[modifyIndex].category);

		printf("분류가 수정되었습니다.\n");
	}


	// 5. 메모 수정
	else if (modifyMenu == 5)
	{
		printf("현재 메모 : %s\n", account[modifyIndex].memo);
		printf("메모를 수정하세요 : ");

		scanf(" %49[^\n]", account[modifyIndex].memo);

		printf("메모가 수정되었습니다.\n");
	}


	// 1~5 이외의 번호
	else
	{
		printf("1부터 5까지의 번호를 입력해주세요.\n");
	}
}
int main()
{
	
	int menu;
	int cash = 0;
	struct Account account[MAX_ACCOUNT];
	int accountCount = 0;

	while (1)
	{
		printf("\n=========================\n");
		printf("     가계부 프로그램\n");
		printf("=========================\n");
		printf("0. 내역 불러오기\n");
		printf("1. 수입 입력\n");
		printf("2. 지출 입력\n");
		printf("3. 내역 조회\n");
		printf("4. 총 수입\n");
		printf("5. 총 지출\n");
		printf("6. 현재 잔액\n");
		printf("7. 저장\n");
		printf("8. 내역 삭제\n");
		printf("9. 내역 수정\n");
		printf("10. 종료\n");
		printf("=========================\n");
		printf("현재 잔액 : %d원", cash);
		printf("\n=========================\n\n\n\n\n");
		if (scanf("%d", &menu) != 1)
		{
			printf("숫자만 입력하세요.\n");

			while (getchar() != '\n');

			continue;
		}


		switch (menu)
		{
			
		case 0:
			loadData(account, &accountCount, &cash); // 불러오기
			break;
		case 1:
			inputIncome(account, &accountCount, &cash); // 수입 입력
			break; 
		case 2: 
			inputExpense(account, &accountCount, &cash); // 지출 입력
			break;
		case 3: 
			showHistory(account, accountCount); //모든 내역
			break;
		case 4: 
			showTotalIncome(account, accountCount); // 총 수입
			break;
		case 5: 
			showTotalExpense(account, accountCount); //총 지출
			break;
		case 6:
			showBalance(&cash); // 총 잔액
			break;
		case 7:
			if (accountCount == 0)
			{
				printf("저장할 데이터가 없습니다.\n");
			}
			else
			{
				saveData(account, accountCount); // 저장
			}
			break;
		case 8:
			deleteAccount(account, &accountCount, &cash); // 내역 삭제
			break;
		case 9:
			modifyAccount(account, &accountCount, &cash); // 내역 수정
			break;

		case 10:  
			printf("\n프로그램을 종료합니다.\n"); // 프로그랩 종료
			return 0;



		default: printf("\n0부터 10까지의 메뉴를 입력해주세요.\n");
			break;
			
		}
	}
}