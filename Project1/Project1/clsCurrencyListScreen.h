#pragma once
#include"clsScreen.h"
#include"clsCurrency.h"
#include<iomanip>
#include"clsUtil.h"
class clsCurrencyListScreen:protected clsScreen
{
private:
	static void _PrintListCurrencyHead()
	{
		clsUtil::PrintCharManyTimes('-', 105);

		cout << endl;
		cout << "| " << setw(30) << left << "Country"
			<< "| " << setw(10) << left << "Code"
			<< "| " << setw(50) << left << "Name"
			<< "| " << setw(10) << left << "RAte(1$)";
		cout << endl;

		clsUtil::PrintCharManyTimes('-', 105);
		cout << endl;
	}
	static void _PrintCurrencyFormmting(clsCurrency Currency)
	{
		cout << "| " << setw(30) << left << Currency.Country()
			 << "| " << setw(10) << left << Currency.CurrencyCode()
			 << "| " << setw(50) << left << Currency.CurrencyName()
			 << "| " << setw(10) << left << Currency.Rate()<<endl;
	}

public:
	static void ShowCurrencyList()
	{
		vector<clsCurrency>vCurrency = clsCurrency::GetCurrenciesList();

		clsScreen::_DrawScreenHeader("\t Currenncies List","\t     ("+to_string(vCurrency.size())+") Currency");
		_PrintListCurrencyHead();

		for (clsCurrency &Temp:vCurrency)
		{
			_PrintCurrencyFormmting(Temp);
		}
		clsUtil::PrintCharManyTimes('-', 105);

	}
};

