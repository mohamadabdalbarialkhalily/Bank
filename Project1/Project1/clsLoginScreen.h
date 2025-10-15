#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
#include <iomanip>
#include "clsMainScreen.h"
#include "Global.h"
#include"clsLoginRegister.h"
class clsLoginScreen :protected clsScreen
{
private:
	static bool _Login()
	{
		bool LoginFaild = false;
		string Username, Password;
		short TrialsToLock = 3;
		do
		{
			if (LoginFaild)
			{
				cout << "\nInvlaid Username/Password!";
				cout << "\nYou have "<< --TrialsToLock <<"Trials to login\n\n";
			}
			if (TrialsToLock == 0)
			{
				cout << "\nYou are Locked after 3 failed trails";
				return false;
				
			}
			cout << "Enter Username? ";
			cin >> Username;
			cout << "Enter Password? ";
			cin >> Password;
			CurrentUser = clsUser::Find(Username, Password);
			LoginFaild = CurrentUser.IsEmpty();
		} while (LoginFaild);
		clsLoginRegister::TransferLogin(CurrentUser);
		clsMainScreen::ShowMainMenue();
	return true;
	}
public:
	static bool ShowLoginScreen()
	{
		system("cls");
		_DrawScreenHeader("\t Login Screen", "");
		return _Login();
	}
};