#include<iostream>
#include<string>
#include<ctime>
#include<cstdlib>

using namespace std;



enum enGameChoice { stone = 1, paper = 2, scissors = 3 };
enum enWinner { Player1 = 1, coputer = 2, Draw = 3 };

struct stRoundInfo
{
	short RoundNumber = 0;
	enGameChoice Play1Choice;
	enGameChoice ComputerChoics;
	enWinner Winner;
	string WinnerName;
};

struct stGameResult
{
	short GameRound = 0;
	short Player1WinTime = 0;
	short ComputerWinTime = 0;
	short DrawTime = 0;
	enWinner GameWinner;
	string WinnerName = "";
};

int RandomNumber(int From, int To)
{
	int RandomNumber = rand() % (To - From + 1) + From;
	return RandomNumber;
}

string WinnerName(enWinner Winner)
{
	string arrWinnerName[3] = { "Player1","Computer","No winner" };
	return arrWinnerName[Winner - 1];
}

enWinner WhoWonTheRound(stRoundInfo RoundInfo)
{
	if (RoundInfo.Play1Choice == RoundInfo.ComputerChoics)
	{
		return enWinner::Draw;
	}

	switch (RoundInfo.Play1Choice)
	{
	case enGameChoice::stone:

		if (RoundInfo.ComputerChoics == enGameChoice::paper)
		{
			return enWinner::coputer;
		}

		break;

	case enGameChoice::paper:

		if (RoundInfo.ComputerChoics == enGameChoice::scissors)
		{
			return enWinner::coputer;

		}
		break;

	case enGameChoice::scissors:

		if (RoundInfo.ComputerChoics == enGameChoice::stone)
		{
			return enWinner::coputer;
		}
		break;
	}


	return enWinner::Player1;
}

string ChoiceName(enGameChoice GameChoice)
{
	string arrGameChoice[3] = { "Stone","Paper","Scissors" };
	return arrGameChoice[GameChoice - 1];
}

void SetWinnerSecreenColor(enWinner Winner)
{
	switch (Winner)
	{
	case enWinner::Player1:
		system("color 2F");
		break;

	case enWinner::coputer:
		system("color 4F");
		break;

	case enWinner::Draw:
		system("color 6F");
		break;
	}
}

void PrintRoundResult(stRoundInfo RoundInfo)
{
	cout << "\n________________Round [" << RoundInfo.RoundNumber << "]________________\n\n";
	cout << "Player1 Choice  : " << ChoiceName(RoundInfo.Play1Choice) << endl;

	cout << "Computer Choice : " << ChoiceName(RoundInfo.ComputerChoics) << endl;

	cout << "Round Winner      : [" << RoundInfo.WinnerName << "]" << endl;

	cout << "__________________________________________________________________\n";

	SetWinnerSecreenColor(RoundInfo.Winner);
}

enWinner WhoWonTheGame(short Player1WinTime, short ComputerWinTime)
{
	if (Player1WinTime > ComputerWinTime)
		return enWinner::Player1;
	else if (ComputerWinTime > Player1WinTime)
		return enWinner::coputer;
	else
		return enWinner::Draw;
}

stGameResult FillGameResults(int GameRounds, short Player1WinTime, short ComputerWinTime, short DrawTime)
{
	stGameResult GameResult;

	GameResult.GameRound = GameRounds;
	GameResult.Player1WinTime = Player1WinTime;
	GameResult.ComputerWinTime = ComputerWinTime;
	GameResult.DrawTime = DrawTime;
	GameResult.GameWinner = WhoWonTheGame(Player1WinTime, ComputerWinTime);
	GameResult.WinnerName = WinnerName(GameResult.GameWinner);

	return GameResult;
}

enGameChoice ReadPlayer1Choice()
{
	short Choice = 0;
	do
	{
		cout << "\nYour Choice : [1]:Stone,[2]:Paper,[3]:Scissors ? " << endl;
		cin >> Choice;
	} while (Choice <= 0 || Choice > 3);

	return (enGameChoice)Choice;
}

enGameChoice GetComputerChoice()
{
	return (enGameChoice)RandomNumber(1, 3);
}

stGameResult PlayGame(short HowManyRound)
{
	stRoundInfo RoundInfo;

	short Player1WinTime = 0, CompterWinTime = 0, DrawTime = 0;

	for (short GameRound = 1;GameRound <= HowManyRound;GameRound++)
	{
		cout << "\nRound [" << GameRound << "] begins :\n";
		RoundInfo.RoundNumber = GameRound;
		RoundInfo.Play1Choice = ReadPlayer1Choice();
		RoundInfo.ComputerChoics = GetComputerChoice();
		RoundInfo.Winner = WhoWonTheRound(RoundInfo);
		RoundInfo.WinnerName = WinnerName(RoundInfo.Winner);

		if (RoundInfo.Winner == enWinner::Player1)
			Player1WinTime++;
		else if (RoundInfo.Winner == enWinner::coputer)
			CompterWinTime++;
		else
			DrawTime++;

		PrintRoundResult(RoundInfo);
	}

	return FillGameResults(HowManyRound, Player1WinTime, CompterWinTime, DrawTime);

}

string Tabs(short NumberOfTabs)
{
	string t = "";

	for (int i = 1;i < NumberOfTabs;i++)
	{
		t = t + "\t";
		cout << t;
	}
	return t;
}

void ShowGameOverSecreen()
{
	cout << Tabs(2) << "_____________________________________________________________________________\n\n";
	cout << Tabs(2) << "                          +++ G a m e  O v e r +++ \n";
	cout << Tabs(2) << "_____________________________________________________________________________\n\n";

}

void ShowFinalGameResults(stGameResult GameResult)
{
	cout << Tabs(2) << "____________________________________[Game Results]____________________________________\n\n";
	cout << Tabs(2) << "Game Round          : " << GameResult.GameRound << endl;
	cout << Tabs(2) << "Player1 won times   : " << GameResult.Player1WinTime << endl;
	cout << Tabs(2) << "Computer won times  : " << GameResult.ComputerWinTime << endl;
	cout << Tabs(2) << "Draw times          : " << GameResult.DrawTime << endl;
	cout << Tabs(2) << "Final winner        : " << GameResult.WinnerName << endl;
	cout << Tabs(2) << "_____________________________________________________________________________\n";

	SetWinnerSecreenColor(GameResult.GameWinner);
}

short ReadHowManyRounds()
{
	short GameRounds = 1;

	do
	{
		cout << "How Many Rounds 1 to 10 ? \n";
		cin >> GameRounds;
	} while (GameRounds <= 0 || GameRounds > 10);

	return GameRounds;

}

void ResetScreen()
{
	system("cls");
	system("color 0F");
}

void StartGame()
{
	char PlayAgain = 'Y';

	do
	{
		ResetScreen();
		stGameResult GameResult = PlayGame(ReadHowManyRounds());
		ShowGameOverSecreen();
		ShowFinalGameResults(GameResult);

		cout << endl << Tabs(3) << "Do you want to Play again ? Y/N ? ";
		cin >> PlayAgain;
	} while (PlayAgain == 'Y' || PlayAgain == 'y');
}

int main()
{
	srand((unsigned)time(NULL));

	StartGame();

	return 0;
}





