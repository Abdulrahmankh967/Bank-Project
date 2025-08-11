#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
#include "clsMainScreen.h"
#include "Global.h"

class clsShowLoginScreen:clsScreen
{
	static void _Login()
	{
	bool LoginFailed = false;
	string UserName, Password;
	do
	{
		if (LoginFailed)
		{
			Chance--;
		   cout << "\nInvlaid Username/Password!\n\n";
		   cout << "\nYou have " << Chance << " Trials to login.\n";
		}
		if (Chance == 0)
		{
			cout << "You are locked after 3 Failed Trials\n";
			return;
		}
		
			cout << "Enter UserName?";
			cin >> UserName;
			cout << "Enter Password?";
			cin >> Password;
			CurrentUser = clsUser::Find(UserName,Password);
			LoginFailed = CurrentUser.IsEmpty();
	} while (LoginFailed);
	   
	CurrentUser.RegisterLogIn();
	clsMainScreen::ShowMainMenue();

	}
public:
	static void ShowLoginScreen()
	{
		system("cls");
		_DrawScreenHeader("\t Login Screen");
		_Login();
	}
};

