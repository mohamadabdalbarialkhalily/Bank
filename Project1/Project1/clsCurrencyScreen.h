#pragma once
#include"clsScreen.h"
#include<iomanip>
#include"clsMainScreen.h"
#include"clsCurrencyListScreen.h"
#include"clsFindCurrencyScreen.h"
#include"clsUpdateRateScreen.h"
#include"clsCarrencyCalculatorScreen.h"
class clsCurrencyScreen:protected clsScreen
{
private:
	enum enCurrencyMenueOptions 
	{
		eCurrencyList=1, eFindCurrency=2, eUpdateRate=3,eCurrencyCalculater=4,eMainMenue=5
	};
	static short _ReadCurencyMenueOption()
	{
		cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 5]? ";
		short Choice = clsInputValidate<int>::ReadNumberBetween(1, 5, "Enter Number between 1 to 10? ");
		return Choice;
	}

	static void _GoBackToCurrencyMenue()
	{
		cout << setw(37) << left << "" << "\n\tPress any key to go back to Main Menue...\n";
		system("pause>0");
		ShowCurrencyMenue();
	}
	
	static void _ShowCurrencyList()
	{
		clsCurrencyListScreen::ShowCurrencyList(); 
	}
	static void _ShowFindCurrency()
	{
		clsFindCurrencyScreen::ShowFindCurrency();
	}
	static void _ShowUpdateRate()
	{
		clsUpdateRateScreen::ShowUpdateRate();
	}
	static void _ShowCurrencyCalculater()
	{
		clsCarrencyCalculatorScreen::ShowCarrencyCalculaterScreen();
	}
	static void _ShowMainMenueMenue()
	{

	}
	static void _PerfromCurrencyMenueOption(enCurrencyMenueOptions MainMenueOption)
	{
		switch (MainMenueOption)
		{
		case clsCurrencyScreen::eCurrencyList:
			system("cls");
			_ShowCurrencyList();
			_GoBackToCurrencyMenue();
			break;
		case clsCurrencyScreen::eFindCurrency:
			system("cls");
			_ShowFindCurrency();
			_GoBackToCurrencyMenue();
			break;
		case clsCurrencyScreen::eUpdateRate:
			system("cls");
			_ShowUpdateRate();
			_GoBackToCurrencyMenue();
			break;
		case clsCurrencyScreen::eCurrencyCalculater:
			system("cls");
			_ShowCurrencyCalculater();
			_GoBackToCurrencyMenue();
			break;
		case clsCurrencyScreen::eMainMenue:
			system("cls");
			_ShowMainMenueMenue();
			break;
		default:
			break;
		}
		
	}


public:
	static void ShowCurrencyMenue()
	{
		system("cls");
		_DrawScreenHeader("\t\tCurrency Screen", "");
		cout << setw(37) << left << "" << "===========================================\n";
		cout << setw(37) << left << "" << "\t\t\tMain Menue\n";
		cout << setw(37) << left << "" << "===========================================\n";
		cout << setw(37) << left << "" << "\t[1] Currency List.\n";
		cout << setw(37) << left << "" << "\t[2] Find Currency.\n";
		cout << setw(37) << left << "" << "\t[3] Update Rate.\n";
		cout << setw(37) << left << "" << "\t[4] Currency Calculater.\n";
		cout << setw(37) << left << "" << "\t[5]Main Menue.\n";
		cout << setw(37) << left << "" << "===========================================\n";
		_PerfromCurrencyMenueOption((enCurrencyMenueOptions)_ReadCurencyMenueOption());
	}
};

