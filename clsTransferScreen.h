#pragma once
#include <iostream>
#include "clsScreen.h"
#include "ClsInputValidate.h"
#include "clsBankClient.h"
using namespace std;
class clsTransferScreen :protected clsScreen
{
    static void _PrintClient(clsBankClient Client)
    {
        cout << "\nClient Card:";
        cout << "\n___________________";
        cout << "\nFull Name   : " << Client.FullName();
        cout << "\nAcc. Number : " << Client.AccountNumber();
        cout << "\nBalance     : " << Client.AccountBalance;
        cout << "\n___________________\n";

    }

    static string _ReadAccountNumber()
    {
        cout << "\nPlease Enter Account Number to transfer from/to: ";
        string AccountNumber = clsInputValidate::ReadString();
        while (!clsBankClient::IsCLientExist(AccountNumber))
        {
            cout << "\nAccount number is not found, choose another one: ";
            AccountNumber = clsInputValidate::ReadString();
        }
        return AccountNumber;
    }

    static float ReadAmount(clsBankClient SourceClient)
    {
        float Amount;
        cout << "\nEnter Transfer Amount? ";
        Amount = clsInputValidate::ReadDblNumber();
        while (Amount>SourceClient.AccountBalance)
        {
            cout << "Amount Exceeds the avilable Balance, Enter another? ";
            Amount = clsInputValidate::ReadDblNumber();
        }
        return Amount;
    }


    string _PrepareTransferRecord(string Seperator = "#//#")
    {

        string TransferRecord = "";
        TransferRecord += clsDate::GetSysteTimeString() + Seperator;



        TransferRecord += CurrentUser.UserName;

        return TransferRecord;
    }
public:
	static void ShowTransferScreen()
	{
        _DrawScreenHeader("\t Transfer Screen");

        clsBankClient Client1 = clsBankClient::Find(_ReadAccountNumber());
        _PrintClient(Client1);

        clsBankClient Client2 = clsBankClient::Find(_ReadAccountNumber());
        _PrintClient(Client2);

        float Amount = ReadAmount(Client1);
        char ans = 'n';
        cout << "Are you sure you want to perform this transaction?y/n? ";
        cin >> ans;
        if (toupper(ans) == 'Y')
        {
            if (Client1.Transfer(Amount, Client2,CurrentUser.UserName))
            {
                cout << "\nTransfer Done Successfully\n";
            }
            else
            {
                cout << "\nTransfer Faild \n";
            }
        }
        _PrintClient(Client1);
        _PrintClient(Client2);
	}
};

