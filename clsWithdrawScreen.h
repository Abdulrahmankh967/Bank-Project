#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "ClsInputValidate.h"
using namespace std;

class clsWithdrawScreen:protected clsScreen
{
	static void _PrintClient(clsBankClient Client)
	{
		cout << "\nCLient Card";
		cout << "\n______________";
		cout << "\nFirstName :" << Client.FirstName;
		cout << "\nLastName  :" << Client.LastName;
		cout << "\nFullName  :" << Client.FullName();
		cout << "\nEmail     :" << Client.Email;
		cout << "\nPhone     :" << Client.Phone;
		cout << "\nAcc.Number:" << Client.AccountNumber();
		cout << "\nPassword  :" << Client.PinCode;
		cout << "\nBalance   :" << Client.AccountBalance;
		cout << "\n______________";
	}
public:
	static void ShowWithdrawScreen()
	{
		_DrawScreenHeader("\t Withdraw Screen");

		string AccountNumber = "";
		cout << "\nPlease Enter Account Number:";
		AccountNumber = clsInputValidate::ReadString();
		while (!clsBankClient::IsCLientExist(AccountNumber))
		{
			cout << "\nAccount Number is not found, choose another one:";
			AccountNumber = clsInputValidate::ReadString();
		}
		clsBankClient Client1 = clsBankClient::Find(AccountNumber);
		_PrintClient(Client1);

		double amount = 0;
		cout << "\nPlease Enter withdraw amount? ";
		amount = clsInputValidate::ReadDblNumber();
		cout << "Are you sure you want to perform this transaction?y/n? ";
		char ans = 'n';
		cin >> ans;
		if (tolower(ans) == 'y')
		{
			if (Client1.Withdraw(amount))
			{
				cout << "\nAmount Withdraw Succssesfully\n";
				cout << "\n New Balance is:" << Client1.AccountBalance;
			}
			else
			{
				cout << "\nCannot Withdraw, Insufficient Balance!\n";
				cout << "\nAmount to withdraw=" << amount;
				cout << "\nAccount Balance=" << Client1.AccountBalance;
			}
		}
		else
		{
			cout << "\nOperation was cancelled.\n";
		}
	}

};

