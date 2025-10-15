#pragma once
#include"clsScreen.h"
#include"clsLoginRegister.h"
#include"clsTransferLogin.h"
class clsTransferLoginScreen :protected clsScreen
{
private:
	static void _PrintTarnsferLoginRecordLine(clsTransferLogin TransferLogin)
	{
		cout << setw(8) << left << "" << "| " << setw(25) << left << TransferLogin.Date();
		cout << "| " << left << setw(15) << TransferLogin.AccountNumber1();
		cout << "| " << left << setw(15) << TransferLogin.AccountNumber2();
		cout << "| " << left << setw(15) << TransferLogin.Amount();
		cout << "| " << left << setw(15) << TransferLogin.AccountBalance1();
		cout << "| " << left << setw(15) << TransferLogin.AccountBalance2();
		cout << "| " << left << setw(15) << TransferLogin.User();

	}
public:
	static void ShowTransferLogScreen()
	{
		vector <clsTransferLogin> vTransferLogin = clsTransferLogin::GetTransferLog();
		string Title = "\t Transfer Log Screen";
		string SubTitle = "\t (" + to_string(vTransferLogin.size()) + ") Transfer Login(s).";
		_DrawScreenHeader(Title, SubTitle);
		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "__________________________________________________________________\n" << endl;
		cout << setw(8) << left << "" << "| " << left << setw(25) << "Date";
		cout << "| " << left << setw(15) << "Acct.Num 1 ";//Transfer From
		cout << "| " << left << setw(15) << "Acc.Num 2";//Transfer To
		cout << "| " << left << setw(15) << "Amount ";
		cout << "| " << left << setw(15) << "Acct.Balance 1";
		cout << "| " << left << setw(15) << "Acct.Balance 2";
		cout << "| " << left << setw(15) << "User";
		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "__________________________________________________________________\n" << endl;

		for (clsTransferLogin& Register : vTransferLogin)
		{
			_PrintTarnsferLoginRecordLine(Register);
			cout << endl;
		}
		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_________________________________________\n" << endl;
	}
};