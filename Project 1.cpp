

#include <iostream>
using namespace std;

enum enGamechoice { Stone = 1, paper = 2, scissours = 3 };
enum enWinner { player = 1, Computer = 2, Draw = 3 };

struct stRoundInfo
{
    short RoundNum = 0;
    enGamechoice Player1Choice;
    enGamechoice ComputerChoice;
    enWinner Winner;
    string WinnerName;
};

struct stGameResult
{
    short GameRound = 0;
    short Player1WinTimes = 0;
    short ComputerWinTimes = 0;
    short DrawTimes = 0;
    enWinner GameWinner;
    string WinnerName = "";
};

int RandNum(int from, int to)
{
    return rand() % (to - from + 1) + from;
}

short ReadHowManyRounds()
{
    short GameRaounds = 1;

    do
    {
        cout << "How Many Rounds 1 to 10 ? \n";
        cin >> GameRaounds;
    } while (GameRaounds < 1 || GameRaounds>10);

    return  GameRaounds;
}

enGamechoice GetComputerChoice()
{
    return enGamechoice(RandNum(1, 3));
}

enWinner WhoWonTheRound(stRoundInfo RoundInfo)
{
    if (RoundInfo.Player1Choice == RoundInfo.ComputerChoice)
    {
        return enWinner::Draw;
    }

    switch (RoundInfo.Player1Choice)
    {
    case enGamechoice::Stone:
        return (RoundInfo.ComputerChoice == enGamechoice::paper) ? enWinner::Computer : enWinner::player;

    case enGamechoice::paper:
        return (RoundInfo.ComputerChoice == enGamechoice::scissours) ? enWinner::Computer : enWinner::player;

    case enGamechoice::scissours:
        return (RoundInfo.ComputerChoice == enGamechoice::Stone) ? enWinner::Computer : enWinner::player;

    }
}

enWinner WhoWonWinerGame(short Player1Times, short CoumputerTimes)
{
    if (Player1Times > CoumputerTimes)
        return enWinner::player;
    else if (Player1Times < CoumputerTimes)
        return enWinner::Computer;
    else
        return enWinner::Draw;
}

string ChoiceName(enGamechoice Choice)
{
    string arrWinnerName[3] = { "Stone","Paper","Scissors" };
    return arrWinnerName[Choice - 1];
}

string WinnerName(enWinner Winner)
{
    string arrWinnerName[3] = { "Player1","Computer","No Winner" };
    return arrWinnerName[Winner - 1];
}

enGamechoice ReadPlayerChoice()
{
    short Choice;
    do
    {
        cout << "\nYour Choice : [1]:stone , [2]:paper , [3]:scissors ? " << endl;
        cin >> Choice;
    } while (Choice < 1 || Choice>3);
    return enGamechoice(Choice);
}

void SetWinnerScreenColor(enWinner Winner)
{
    switch (Winner)
    {
    case enWinner::player:
        system("Color 2F");
        break;
    case enWinner::Computer:
        system("Color 4F");
        cout << "\a";
        break;
    default:
        system("color 6F");
        break;
    }
}

void PrintRoundResults(stRoundInfo RoundInfo)
{
    cout << "\n____________ Round [" << RoundInfo.RoundNum << "] _______________\n\n";
    cout << "Player1 Choice : " << ChoiceName(RoundInfo.Player1Choice) << endl;
    cout << "Computer Choice : " << ChoiceName(RoundInfo.ComputerChoice) << endl;
    cout << "Round Winner : [" << RoundInfo.WinnerName << "] \n";
    cout << "______________________________________\n" << endl;

    SetWinnerScreenColor(RoundInfo.Winner);

}


stGameResult FillGameResult(short GameRounds, short playerWinTime, short CompeuterWimTime, short DrawTime)
{
    stGameResult GameResult;

    GameResult.GameRound = GameRounds;
    GameResult.Player1WinTimes = playerWinTime;
    GameResult.ComputerWinTimes = CompeuterWimTime;
    GameResult.DrawTimes = DrawTime;
    GameResult.GameWinner = WhoWonWinerGame(playerWinTime, CompeuterWimTime);
    GameResult.WinnerName = WinnerName(GameResult.GameWinner);

    return GameResult;
}

stGameResult PlayGame(short HowManyRounds)
{
    stRoundInfo RounInfo;
    short Player1Times = 0, ComputerTimes = 0, DrawTimes = 0;

    for (short GameRound = 1;GameRound <= HowManyRounds;GameRound++)
    {
        cout << "\nRound [" << GameRound << "] begins: \n";
        RounInfo.RoundNum = GameRound;
        RounInfo.Player1Choice = ReadPlayerChoice();
        RounInfo.ComputerChoice = GetComputerChoice();
        RounInfo.Winner = WhoWonTheRound(RounInfo);
        RounInfo.WinnerName = WinnerName(RounInfo.Winner);

        if (RounInfo.Winner == enWinner::player)
            Player1Times++;
        else if (RounInfo.Winner == enWinner::Computer)
            ComputerTimes++;
        else
            DrawTimes++;

        PrintRoundResults(RounInfo);
    }

    return FillGameResult(HowManyRounds, Player1Times, ComputerTimes, DrawTimes);
}

void ResetScreen()
{
    system("cls");
    system("color 0F");

}

string Tabs(short NumberOfTabs)
{
    string t = "";
    for (int i = 1;i < NumberOfTabs;i++)
    {
        t += "\t";
    }
    return t;
}

void ShowGameOverScreen()
{
    cout << Tabs(2) << "____________________________________________________\n\n";
    cout << Tabs(2) << "             +++ G a m e  O v e r +++ \n";
    cout << Tabs(2) << "----------------------------------------------------\n\n";
}

void ShowFinalGameResult(stGameResult GameResults)
{
    cout << Tabs(2) << "------------------[Game Results]--------------------\n\n";
    cout << Tabs(2) << "Game Rounds          :" << GameResults.GameRound << endl;
    cout << Tabs(2) << "Player won times     :" << GameResults.Player1WinTimes << endl;
    cout << Tabs(2) << "Computer won times   :" << GameResults.ComputerWinTimes << endl;
    cout << Tabs(2) << "Draw times           :" << GameResults.DrawTimes << endl;
    cout << Tabs(2) << "Final Winner         :" << GameResults.WinnerName << endl;
    cout << Tabs(2) << "-----------------------------------------------------\n\n";

    SetWinnerScreenColor(GameResults.GameWinner);

}

void StartGame()
{
    char PlayAgain = 'Y';

    do
    {
        ResetScreen();
        stGameResult GameResult = PlayGame(ReadHowManyRounds());
        ShowGameOverScreen();
        ShowFinalGameResult(GameResult);
        cout << "\nDo You want to play again ? (y/N): \n";
        cin >> PlayAgain;
    } while (PlayAgain == 'Y' || PlayAgain == 'y');


}

int main()
{
    srand((unsigned)time(NULL));
    StartGame();

}
