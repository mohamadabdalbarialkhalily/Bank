#pragma once
#include"clsUser.h"
#include"clsDate.h"
#include"clsString.h"
#include"clsBankClient.h"
#include<iomanip>
class clsTransferLogin
{
private:
	string _Date;
	string _AccountNumber1;
	string _AccountNumber2;
	double _Amount;
	double _AccountBalance1;
	double _AccountBalance2;
	string _User;

	

	clsTransferLogin(string Date, string AccountNumber1, string AccountNumber2, double Amount, double AccountBalance1, double AccountBalance2, string User)
	{
		_Date = Date;
		_AccountNumber1 = AccountNumber1;
		_AccountNumber2 = AccountNumber2;
		_Amount = Amount;
		_AccountBalance1 = AccountBalance1;
		_AccountBalance2 = AccountBalance2;
		_User = User;
	}
	clsTransferLogin()
	{
		_Date = "";
		_AccountNumber1 = "";
		_AccountNumber2 = "";
		_Amount = 0;
		_AccountBalance1 = 0;
		_AccountBalance2 = 0;
		_User = "";
	}
	static string _ConvertFromTransferLoginObjectToLine(clsTransferLogin Register, string Separetor = "#//#")
	{
		return Register._Date + Separetor + Register._AccountNumber1 + Separetor + Register._AccountNumber2
			+ Separetor + to_string(Register._Amount) + Separetor + to_string(Register._AccountBalance1)
			+ Separetor + to_string(Register._AccountBalance1) + Separetor + Register._User;
	}

	static void _SaveUserLoginTransferToFile(clsTransferLogin Register)
	{
		fstream MyFile;
		MyFile.open("TransferLog.txt", ios::out | ios::app);
		if (MyFile.is_open()) {

			MyFile << _ConvertFromTransferLoginObjectToLine(Register) << endl;
			MyFile.close();
		}
	}

	static clsTransferLogin _Convert_clsUserTo_clsTransferLogin(clsBankClient Client1, clsBankClient Client2, double Amount, string User)
	{
		return clsTransferLogin(clsDate::GetSystemDateTimeString(), Client1.AccountNumber(), Client2.AccountNumber()
			, Amount, Client1.AccountBalance, Client2.AccountBalance, User);
	}

	static clsTransferLogin _ConvertLineToLoginTransfer(string Line)
	{
		vector <string>vLoginTransfer = clsString::Split(Line, "#//#");
		return clsTransferLogin(vLoginTransfer[0], vLoginTransfer[1], vLoginTransfer[2], stod(vLoginTransfer[3]),
			stod(vLoginTransfer[4]), stod(vLoginTransfer[5]), vLoginTransfer[6]);
	}

	static  vector <clsTransferLogin> _LoadLoginTransferDataFromFile()
	{

		vector <clsTransferLogin> vRegisters;

		fstream MyFile;
		MyFile.open("TransferLog.txt", ios::in);//read Mode

		if (MyFile.is_open())
		{

			string Line;

			clsTransferLogin LoginRegister;
			while (getline(MyFile, Line))
			{

				LoginRegister = _ConvertLineToLoginTransfer(Line);

				vRegisters.push_back(LoginRegister);
			}

			MyFile.close();

		}

		return vRegisters;

	}


public:
	string Date()
	{
		return _Date;
	}
	string AccountNumber1()
	{
		return _AccountNumber1;
	}
	string AccountNumber2()
	{
		return _AccountNumber2;
	}
	double Amount()
	{
		return _Amount;
	}
	double AccountBalance1()
	{
		return _AccountBalance1;
	}
	double AccountBalance2()
	{
		return _AccountBalance2;
	}
	string User()
	{
		return _User;
	}
	static void TransferLogin(clsBankClient Client1, clsBankClient Client2, double Amount, string User)
	{

		_SaveUserLoginTransferToFile(_Convert_clsUserTo_clsTransferLogin(Client1, Client2, Amount, User));
	}
	static vector <clsTransferLogin> GetTransferLog()
	{
		return _LoadLoginTransferDataFromFile();
	}
	
};


