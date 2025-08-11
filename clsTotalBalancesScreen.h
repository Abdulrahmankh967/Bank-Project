#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include <iomanip>
#include "clsUtil.h"
class clsTotalBalancesScreen:protected clsScreen
{
	static void PrintClientRecordLine(clsBankClient CLient)
	{
		cout << setw(25) << left << "" << setw(15) << left << CLient.AccountNumber();
		cout << "| " << left << setw(40) << CLient.FullName();
		cout << "| " << left << setw(12) << CLient.AccountBalance;
	}
public:
	static void ShowTotalBalancesScreen()
	{
		vector <clsBankClient> vClients = clsBankClient::GetClientsList();
		string Title = "\t  Total Balances Screen";
		string SubTitle = "\t    (" + to_string(vClients.size()) + ") Client(s).";

		_DrawScreenHeader(Title, SubTitle);
		cout << "\n________________________________________________________________________________________________________________________\n\n";
		cout << "|" << setw(16) << left << "AccountNumber";
		cout << "|" << setw(32) << left << "Client Name";
		cout << "|" << setw(12) << left << "Balance";
		cout << "\n________________________________________________________________________________________________________________________\n";
		double TotalBalances = clsBankClient::GetTotalBalances();
		if (vClients.size() == 0)
			cout << "\t\t\t\tNo Clients Available In the System!";
		else

			for (clsBankClient Client : vClients)
			{
				PrintClientRecordLine(Client);
				cout << endl;
			}
		cout << "\n________________________________________________________________________________________________________________________\n";
		cout << "\t\t\t\t\tTotal Balances=" << TotalBalances << endl;
		cout << "\t\t\t\t\tTotal Balances=" << clsUtil::NumberToText(TotalBalances) << endl;

		system("pause");


	}
};

