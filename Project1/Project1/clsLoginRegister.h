#pragma once
#include"clsUser.h"
#include"clsDate.h"
#include"clsString.h"
class clsLoginRegister
{
private:
	string _Date;
	string _UserName;
	string _Password;
	int _Permissions=0;
	static const int _Key = 1;
	
	clsLoginRegister(string Date,string UserName,string Password,int Permissions)
	{
		_Date = Date;
		_UserName = UserName;
		_Password = Password;
		_Permissions = Permissions;
	}
	clsLoginRegister()
	{
		_Date = "";
		_UserName = "";
		_Password = "";
		_Permissions = 0;
	}
	static string _ConvertFromRegisterLoginObjectToLine(clsLoginRegister Register,string Sparetor = "#//#")
	{
		return Register._Date + Sparetor + Register._UserName + Sparetor + clsUtil::Encrypet( Register._Password ,_Key) + Sparetor + to_string(Register._Permissions);
	}

	static void _SaveUserLoginTransferToFile(clsLoginRegister Register)
	{
		fstream MyFile;
		MyFile.open("LoginRegisters.txt", ios::out | ios::app);
		if (MyFile.is_open()) {

			MyFile << _ConvertFromRegisterLoginObjectToLine(Register) << endl;
			MyFile.close();
		}
	}

	static clsLoginRegister _Convert_clsUserTo_clsRegiterLogin(clsUser User)
	{
		return clsLoginRegister(clsDate::GetSystemDateTimeString(), User.get_UserName(), User.get_PassWord(), User.get_Permissions());
	}

	static clsLoginRegister _ConvertLineToLoginRegister(string Line)
	{
		vector <string>vLoginRegisters = clsString::Split(Line, "#//#");
		return clsLoginRegister(vLoginRegisters[0],vLoginRegisters[1],clsUtil::Decrypet( vLoginRegisters[2],_Key),stoi(vLoginRegisters[3]));
	}

	static  vector <clsLoginRegister> _LoadLoginRegistersDataFromFile()
	{

		vector <clsLoginRegister> vRegisters;

		fstream MyFile;
		MyFile.open("LoginRegisters.txt", ios::in);//read Mode

		if (MyFile.is_open())
		{

			string Line;

			clsLoginRegister LoginRegister;
			while (getline(MyFile, Line))
			{

				LoginRegister =_ConvertLineToLoginRegister(Line);

				vRegisters.push_back(LoginRegister);
			}

			MyFile.close();

		}

		return vRegisters;

	}


public:
	string UserName()
	{
		return _UserName;
	}
	string Date()
	{
		return _Date;
	}
	string Password()
	{
		return _Password;
	}
	int Permissions()
	{
		return _Permissions;
	}

	static void TransferLogin(clsUser User)
	{
		
		_SaveUserLoginTransferToFile(_Convert_clsUserTo_clsRegiterLogin(User));
	}
	static vector <clsLoginRegister> GetTransferRegisters()
	{
		return _LoadLoginRegistersDataFromFile();
	}
	
};


