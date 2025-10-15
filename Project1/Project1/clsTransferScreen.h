#pragma once
#include"clsScreen.h"
#include"clsBankClient.h"
#include"clsInputValidate.h"
#include"clsTransferLogin.h"

class clsTransferScreen:protected clsScreen
{
private:
	static void _PrintClient(clsBankClient Client)
	{
		cout << "\nClient Card:";
		cout << "\n___________________";
		cout << "\nFull Name : " << Client.FullName();
		cout << "\nAcc. Number : " << Client.AccountNumber();
		cout << "\nBalance : " << Client.AccountBalance;
		cout << "\n___________________\n";
	}
	static string _ReadAccountNumber(string message )
	{
		string AccountNumber = "";
		cout << message;
		cin >> AccountNumber;
		return AccountNumber;
	}
	static clsBankClient _ValidateAccountNumberAndFindClient(string message)
	{
		string AccountNumber = _ReadAccountNumber("\nPlease enter AccountNumber to Transfer " +message);
		while (!clsBankClient::IsClientExist(AccountNumber))
		{
			cout << "\nClient with [" << AccountNumber << "] does not exist.\n";
			AccountNumber = _ReadAccountNumber("\nPlease enter AccountNumber to Transfer " +message);
		}
		return clsBankClient::Find(AccountNumber);
	}
	
public:
	static void ShowTransferScreen()
	{

		clsScreen::_DrawScreenHeader("Transfer Screen");

		clsBankClient Client1 = _ValidateAccountNumberAndFindClient("From");
		_PrintClient(Client1);

		clsBankClient Client2 = _ValidateAccountNumberAndFindClient("To");
		_PrintClient(Client2);

		double Amount = 0;

		cout << "\nPlease Enter Transfer Amount? ";
		Amount = clsInputValidate<double>::ReadNumber();

		while (Client1.AccountBalance < Amount)
		{
				cout << "\nCannot Transfer, Insuffecient Balance!\n";
				cout << "\nAmount to withdraw is: " << Amount;
				cout << "\nYour Balance is: " << Client1.AccountBalance;
				cout << "\nPlease Enter Another Transfer Amount? ";
				Amount = clsInputValidate<double>::ReadNumber();
		} 
		
		cout << "\nAre you sure you want to perform this transaction? ";
		char Answer = 'n';
		cin >> Answer;
		if (Answer == 'Y' || Answer == 'y')
		{
			Client1.Withdraw(Amount);
			Client2.Deposit(Amount);

			cout << "\nAmount Transfer Successfully.\n";

			_PrintClient(Client1);
			_PrintClient(Client2);
		}
		else
		{
			cout << "\nOperation was cancelled.\n";
		}
		clsTransferLogin::TransferLogin(Client1, Client2, Amount, CurrentUser.UserName);
	}
	
};

