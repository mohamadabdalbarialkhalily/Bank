#pragma once
#include"clsScreen.h"
#include"clsInputValidate.h"
#include"clsCurrency.h"
class clsUpdateRateScreen:protected clsScreen
{
private:
	static void _PrintCurrencyCard(clsCurrency Currency)
	{
		cout << "\nCurrency Card";
		cout << endl;
		clsUtil::PrintCharManyTimes('-', 30);
		cout << "\n\n";
		cout << setw(10) << left << "Country: " << Currency.Country() << endl;
		cout << setw(10) << left << "Code: " << Currency.CurrencyCode() << endl;
		cout << setw(10) << left << "Name: " << Currency.CurrencyName() << endl;
		cout << setw(10) << left << "Rate(1$): " << Currency.Rate() << endl;
		clsUtil::PrintCharManyTimes('-', 30);
		clsUtil::PrintCharManyTimes('-', 30);
		cout << "\n\n";

	}
public:
	static void ShowUpdateRate()
	{

		clsScreen::_DrawScreenHeader("Update Currency Screen");

		cout << "\nEnter Currency Code: ";
		string Code =clsInputValidate<string>::ReadString();
		
		clsCurrency Currency;
		if (!(Currency = clsCurrency::FindByCode(Code)).IsEmpty())
		{
			cout << "\nCurrency Found\n";
			_PrintCurrencyCard(Currency);

			char flag = 'y';
			cout << "\nAre you sure you want to update the rate of this Currency y/n?";
			cin >> flag;

			if (flag == 'y' || flag == 'Y')
			{
				cout << "\nUpdate Currency Rate:\n";
				cout << "\nEnter New Rate: ";
				double NewRate = clsInputValidate<double>::ReadNumber();
				Currency.UpdateRate(NewRate);
				_PrintCurrencyCard(Currency);
			}
		}
		else
			cout << "\nNot Found\n";

	}
};

