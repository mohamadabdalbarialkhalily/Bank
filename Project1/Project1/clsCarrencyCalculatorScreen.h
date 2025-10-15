#pragma once
#include"clsScreen.h"
#include"clsCurrency.h"
#include"clsInputValidate.h"

class clsCarrencyCalculatorScreen:protected clsScreen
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

	static clsCurrency _VailidateExistCode(string &Code)
	{
		clsCurrency Currency;
		while ((Currency = clsCurrency::FindByCode(Code)).IsEmpty())
		{
			cout << "\nPlease Enter Another Currency Code:";
			Code = clsInputValidate<string>::ReadString();
		}
		return Currency;
	}
public:
	static void ShowCarrencyCalculaterScreen()
	{
		char flag = 'y';
		do{
			system("cls");
			clsScreen::_DrawScreenHeader("Carrency Cslculator");

			string Code1, Code2;
			cout << "\nPlease Enter Currency1 Code:";
			Code1 = clsInputValidate<string>::ReadString();
			clsCurrency Currency1= _VailidateExistCode(Code1);
			
			cout << "\nPlease Enter Currency2 Code:";
			Code2 = clsInputValidate<string>::ReadString();
			clsCurrency Currency2 = _VailidateExistCode(Code2);
			
			cout << "\nEnter The Amount To Exchange: ";
			double Amount = clsInputValidate<double>::ReadNumber();

			if (Currency1.CurrencyCode() != "USD")
			{
				_PrintCurrencyCard(Currency1);
				cout << "\n" << Amount << " " << Currency1.CurrencyCode() << " = "
					<< Amount / Currency1.Rate()<< "" << "USD" << endl;
			}
			if (Currency2.CurrencyCode() != "USD")
			{
				_PrintCurrencyCard(Currency2);
				cout << "\n" << Amount << " " << Currency1.CurrencyCode() << " = "
					<< Amount / Currency1.Rate() *Currency2.Rate() << "" << Currency2.CurrencyCode() << endl;
			}
			flag='y';
			cout << "\nDo you want to perform another calculator y/n? ";
			cin >> flag;
		} while (flag == 'y' || flag == 'Y');
	}
};

