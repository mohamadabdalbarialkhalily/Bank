#pragma once
#include"clsCurrency.h"
#include"clsInputValidate.h"
#include"clsUtil.h"
#include"clsScreen.h"
class clsFindCurrencyScreen:clsScreen
{
	private:
	enum enChoiceCountryOrCode{Code=1,Country=2};
		static bool _IsExist(enChoiceCountryOrCode Choice,string CountryOrCode,clsCurrency &Currency)
		{
			switch (Choice)
			{
			case enChoiceCountryOrCode::Code:
				return !(Currency= clsCurrency:: FindByCode(CountryOrCode)).IsEmpty();
			case enChoiceCountryOrCode::Country:
				return !(Currency =clsCurrency::FindByCountry(CountryOrCode)).IsEmpty();
			}
		}
		static void _PrintCurrencyCard(clsCurrency Currency)
		{
			cout << "\nCurrency Card";
			cout << endl;
			clsUtil::PrintCharManyTimes('-', 30);
			cout << "\n\n";
			cout << setw(10) << left << "Country: " << Currency.Country()<<endl;
			cout << setw(10) << left << "Code: " << Currency.CurrencyCode()<<endl;
			cout << setw(10) << left << "Name: " << Currency.CurrencyName()<<endl;
			cout << setw(10) << left << "Rate(1$): " << Currency.Rate()<<endl;
			clsUtil::PrintCharManyTimes('-', 30);
			clsUtil::PrintCharManyTimes('-', 30);
			cout << "\n\n";

		}
public:
	static void ShowFindCurrency()
	{
		clsScreen::_DrawScreenHeader("Find Currency");

		clsCurrency Currency;
		cout << "Find By: [1] Code or [2] Country ? " ;
		short Choice = clsInputValidate<int>::ReadNumberBetween(1, 2);
		cout << "Please Enter CurrencyCode: ";
		string CountryOrCode = clsInputValidate<string>::ReadString();
		if (_IsExist((enChoiceCountryOrCode)Choice, CountryOrCode, Currency))
		{
			cout << "\nCurrency Found\n";
			_PrintCurrencyCard(Currency);
		}
		else
			cout << "\nNot Found\n";

	}
};

