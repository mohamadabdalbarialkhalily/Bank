#pragma once
#include"clsScreen.h"
#include"clsLoginRegister.h"
class clsLoginRegisterScreen:protected clsScreen
{
private:
	static void _PrintTarnsferRegistersRecordLine(clsLoginRegister Register)
	{
		cout << setw(8) << left << "" << "| " << setw(25) << left << Register.Date();
		cout << "| " << left << setw(20) << Register.UserName();
		cout << "| " << left << setw(12) << Register.Password();
		cout << "| " << left << setw(20) << Register.Permissions();
	}
public:
	static void ShowLoginRegisterScreen()
	{
		if (!CheckAccessRights(clsUser::enPermissions::pLoginRegisters))
		{
			return;// this will exit the function and it will not continue
		}
		vector <clsLoginRegister> vRegisters = clsLoginRegister::GetTransferRegisters();
		string Title = "\t Login Registers Screen";
		string SubTitle = "\t (" + to_string(vRegisters.size()) + ") LoginRegisters(s).";
		_DrawScreenHeader(Title, SubTitle);
		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_________________________________________\n" << endl;
		cout << setw(8) << left << "" << "| " << left << setw(25) << "Date";
		cout << "| " << left << setw(20) << "UserName";
		cout << "| " << left << setw(12) << "PassWord";
		cout << "| " << left << setw(20) << "Permissions";
		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_________________________________________\n" << endl;
		
			for (clsLoginRegister &Register : vRegisters)
			{
				_PrintTarnsferRegistersRecordLine(Register);
				cout << endl;
			}
			cout << setw(8) << left << "" << "\n\t_______________________________________________________";
			cout << "_________________________________________\n" << endl;
	}
};

