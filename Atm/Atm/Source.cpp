#include<iostream>
#include<string>
#include<iomanip>
#include<vector>
#include<fstream>
using namespace std;
string FileClients = "Clients.txt";
struct stInfoClient
{
	string AccountNumber;
	string PinCode;
	string Name;
	string Phone;
	double AccountBalance;
};
stInfoClient ActiveClient;

enum enAtmMenue { Quick_Withdraw_ = 1,Normal_Withdraw_ = 2,Deposit_ = 3, Check_Balance = 4, Logout_ = 5 };

void LoginSystem();
void ReadChoiceUserFromMainMenue();

short ReadRangedNumber(string Message, int From, int To, string MessageError = "Enter Number between ")
{
	int Number = 0;
	cout << Message << "[ " << From << "-> " << To << "]";
	cin >> Number;
	while ((Number > To) || (Number < From))
	{
		cout << MessageError << From << " -> " << To << " ,please! ";
		cin >> Number;
	}
	return Number;
}
void ReturnToMainMenue()
{
	cout << "\nPress any key to go to Main Menue ...";
	system("pause>0");
	system("cls");
}


stInfoClient SplitClient(string Text, string Delim)
{
	int pos = 0;
	stInfoClient obClient;
	int Count = 0;
	while ((pos = Text.find(Delim)) != std::string::npos)
	{

		if (Count == 0)
		{
			obClient.AccountNumber = Text.substr(0, pos);
			Text.erase(0, pos + Delim.length());
			Count++;
		}
		else if (Count == 1)
		{
			obClient.PinCode = Text.substr(0, pos);
			Text.erase(0, pos + Delim.length());
			Count++;
		}
		else if (Count == 2)
		{
			obClient.Name = Text.substr(0, pos);
			Text.erase(0, pos + Delim.length());
			Count++;
		}
		else if (Count == 3)
		{
			obClient.Phone = Text.substr(0, pos);
			Text.erase(0, pos + Delim.length());
			Count++;
		}
	}
	obClient.AccountBalance = stod(Text);
	return obClient;
}

vector<string> LoadDataFromFile(string FileName)
{
	fstream MyFile;
	vector<string> vLines;
	MyFile.open(FileName, ios::in);
	string Line = "";
	if (MyFile.is_open())
	{
		while (getline(MyFile, Line))
		{
			vLines.push_back(Line);
		}
		MyFile.close();
	}
	return vLines;
}
void LoadDataToFile(vector<string>vString, string FileName)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out);
	if (MyFile.is_open())
	{

		for (string& S : vString)
		{
			if (S != "")
				MyFile << S << endl;
		}
		MyFile.close();
	}
}
string ConvertRecordToLineClient(stInfoClient obClient, string Delim)
{
	string stClientRecord;
	stClientRecord += obClient.AccountNumber + Delim;
	stClientRecord += obClient.PinCode + Delim;
	stClientRecord += obClient.Name + Delim;
	stClientRecord += obClient.Phone + Delim;
	stClientRecord += to_string(obClient.AccountBalance) + Delim;
	return stClientRecord.substr(0, stClientRecord.length() - Delim.length());
}
bool SearchAccountNumber(string AccountNumber, stInfoClient& Client)
{
	vector<string> vLines = LoadDataFromFile(FileClients);
	for (string& S : vLines)
	{
		if (AccountNumber == SplitClient(S, "//##//").AccountNumber)
		{
			Client = SplitClient(S, "//##//");
			return true;
		}

	}
	return false;
}
bool SearchAccountNumber(string AccountNumber)
{
	vector<string> vLines = LoadDataFromFile(FileClients);
	for (string& S : vLines)
	{
		if (AccountNumber == SplitClient(S, "//##//").AccountNumber)
		{
			return true;
		}

	}
	return false;
}
bool IsPinCodeAndAccountNumberCorrect(stInfoClient& IsCorrectClient)
{
	stInfoClient Client;
	if (SearchAccountNumber(IsCorrectClient.AccountNumber, Client) && (Client.PinCode == IsCorrectClient.PinCode))
	{
		IsCorrectClient = Client;
		return true;
	}
	else
		return false;
}


void UpdateClientData(stInfoClient NewInfoClient)
{
	stInfoClient Client;
	vector<string> vString;
	vector<stInfoClient> vClient;
	if (SearchAccountNumber(NewInfoClient.AccountNumber, Client))
	{
		vString = LoadDataFromFile(FileClients);
	}
	for (string& S : vString)
	{
		(NewInfoClient.AccountNumber != SplitClient(S, "//##//").AccountNumber) ? vClient.push_back(SplitClient(S, "//##//")) : vClient.push_back(NewInfoClient);

	}
	vString.clear();
	for (stInfoClient& S : vClient)
	{
		vString.push_back(ConvertRecordToLineClient(S, "//##//"));
	}
	LoadDataToFile(vString, FileClients);
}

void PrintLoginHead()
{
	system("cls");
	cout << "------------------------------\n";
	cout << "           Login System       \n";
	cout << "------------------------------\n";
}
void PrintMainMenueScreen()
{
	system("cls");
	cout << "***********************************************************\n";
	cout << "                Main Menue Screen                          \n";
	cout << "***********************************************************\n";
	cout << setw(10) << "[1] Quick Withdraw.\n";
	cout << setw(10) << "[2] Normal Withdraw.\n";
	cout << setw(10) << "[3] Deposit.\n";
	cout << setw(10) << "[4] Check Balance.\n";
	cout << setw(10) << "[5] Logout.\n";
	cout << "***********************************************************\n";
}
void PrintMenueQuickWithdraw()
{
	system("cls");
	cout << "***********************************************************\n";
	cout << "                 Quick Withdraw                            \n";
	cout << "***********************************************************\n";
	cout << setw(30) << left << "[1] 20" << setw(30) << left << "[2] 50 "<<endl;
	cout << setw(30) << left << "[3] 100" << setw(30) << left << "[4] 200"<<endl;
	cout << setw(30) << left << "[5] 400" << setw(30) << left << "[6] 600"<<endl;
	cout << setw(30) << left << "[7] 800" << setw(30) << left << "[8] 1000"<<endl;
	cout << setw(30) << left << "[9] Exit"<<endl;
	cout << "***********************************************************\n";
}
void PrintNormalWithdraweHead()
{
	system("cls");
	cout << "---------------------------------------------------------------------\n";
	cout << "                         Normal Withdraw Screen                       \n";
	cout << "---------------------------------------------------------------------\n";
}
void PrintDepositHead()
{
	system("cls");
	cout << "---------------------------------------------------------------------\n";
	cout << "                         Deposit Screen                       \n";
	cout << "---------------------------------------------------------------------\n";
}
void PrintChckBalanceHead()
{
	system("cls");
	cout << "---------------------------------------------------------------------\n";
	cout << "                         Check Balance Screen                       \n";
	cout << "---------------------------------------------------------------------\n";
}




void QuickWithdraw()
{
	char Flag='y';
	int AmountOfWithdraw = 0;
	PrintMenueQuickWithdraw();
	cout << "Your Balance is" << ActiveClient.AccountBalance << endl;
	short Choice= ReadRangedNumber("Choose what to withdraw from ", 1, 8);
	switch (Choice)
	{
	case 1:
		AmountOfWithdraw = 20;
		break;
	case 2:
		AmountOfWithdraw = 50;
		break;
	case 3:
		AmountOfWithdraw = 100;
		break;
	case 4:
		AmountOfWithdraw = 200;
		break;
	case 5:
		AmountOfWithdraw = 400;
		break;
	case 6:
		AmountOfWithdraw = 600;
		break;
	case 7:
		AmountOfWithdraw = 800;
		break;
	case 8:
		AmountOfWithdraw = 1000;
		break;
	case 9:
		ReturnToMainMenue();
		ReadChoiceUserFromMainMenue();
		break;
	}
	if (ActiveClient.AccountBalance < AmountOfWithdraw)
	{
		cout << "\nAmount Exceeds the Balance,you can withdraw up to: " << ActiveClient.AccountBalance << endl;
		ReturnToMainMenue();
		ReadChoiceUserFromMainMenue();
	}
	cout << "Are you want performs this Transaction? y/n ?";
	cin >> Flag;
	if (toupper(Flag) == 'Y')
	{
		ActiveClient.AccountBalance -=AmountOfWithdraw;
		cout << "\nDone,Your New Balance is" << ActiveClient.AccountBalance << endl;
		ReturnToMainMenue();
	}
	ReadChoiceUserFromMainMenue();

}
void NormalWithdraw()
{
	PrintNormalWithdraweHead();
	char Flag = 'y';
	int AmountOfWithdraw = 0;
	do
	{
		cout << "Enter an amount muliple of 5`s ? ";
		cin >> AmountOfWithdraw;
	} while (AmountOfWithdraw % 5 != 0);
	if (ActiveClient.AccountBalance<AmountOfWithdraw)
	{
		cout << "Amount Exceeds the Balance,you can withdraw up to: " << ActiveClient.AccountBalance << endl;
		ReturnToMainMenue();
		ReadChoiceUserFromMainMenue();
	}

	cout << "Are you want performs this Transaction? y/n ?";
	cin >> Flag;
	if (toupper(Flag) == 'Y')
	{
		ActiveClient.AccountBalance -= AmountOfWithdraw;
		cout << "\nDone,Your New Balance is" << ActiveClient.AccountBalance << endl;
	}
		ReturnToMainMenue();
		ReadChoiceUserFromMainMenue();
}
void Deposit()
{
	int AddToBalance = 0;
	char Flag = 'y';
	PrintDepositHead();
	do 
	{
		cout << "Please enter deposit amount ?";
		cin >> AddToBalance;
	} while (AddToBalance <= 0);
	cout << "Are you want performs this Transaction? y/n ?";
	cin >> Flag;
	if (toupper(Flag) == 'Y')
	{
		ActiveClient.AccountBalance += AddToBalance;
		cout << "\nDone,Your New Balance is" << ActiveClient.AccountBalance << endl;
	}
	ReturnToMainMenue();
	ReadChoiceUserFromMainMenue();
}
void CheckBalance()
{
	PrintChckBalanceHead();
	cout << "Your Balance is" << ActiveClient.AccountBalance<<endl;
	ReturnToMainMenue();
	ReadChoiceUserFromMainMenue();
}
void ReadChoiceUserFromMainMenue()
{
	PrintMainMenueScreen();
	enAtmMenue Choice = (enAtmMenue)ReadRangedNumber("Choose what do you want to do? ", 1, 5);
	switch (Choice)
	{
	case Quick_Withdraw_:
		QuickWithdraw();
		break;
	case Normal_Withdraw_:
		NormalWithdraw();
		break;
	case Deposit_:
		Deposit();
		break;
	case Check_Balance:
		CheckBalance();
		return;
	case Logout_:
		UpdateClientData(ActiveClient);
		LoginSystem();
		return;
	}
}

void LoginSystem()
{
	PrintLoginHead();
	stInfoClient Client;
	cout << "Eneter AccountNumber? ";
	getline(cin >> ws, Client.AccountNumber);
	cout << "Enter PinCode";
	getline(cin, Client.PinCode);
	while (!IsPinCodeAndAccountNumberCorrect(Client))
	{
		PrintLoginHead();
		cout << "Invalid AccountNumber/PinCode!Eneter UserName?\n";
		cin >> Client.AccountNumber;
		cout << "Eneter PinCode? ";
		cin >> Client.PinCode;
	}
	ActiveClient = Client;
	ReadChoiceUserFromMainMenue();
}
int main()
{
	LoginSystem();
}