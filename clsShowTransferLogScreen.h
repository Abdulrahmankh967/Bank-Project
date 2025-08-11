#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include <iomanip>
using namespace std;
class clsShowTransferLogScreen:protected clsScreen
{
    static void PrintTransferLogRecordLine(clsBankClient::stTrnsferLogRecord TransferLogRecord)
    {

        cout << setw(8) << left << "" << "| " << setw(23) << left << TransferLogRecord.DateTime;
        cout << "| " << setw(8) << left << TransferLogRecord.SourceAccountNumber;
        cout << "| " << setw(8) << left << TransferLogRecord.DesAccountNumber;
        cout << "| " << setw(8) << left << TransferLogRecord.Amount;
        cout << "| " << setw(10) << left << TransferLogRecord.sAmount;
        cout << "| " << setw(10) << left << TransferLogRecord.desAmount;
        cout << "| " << setw(8) << left << TransferLogRecord.UserName;
    }


public:
	static void ShowTransferLogScreen()
	{
        vector < clsBankClient::stTrnsferLogRecord> vTransferLog=clsBankClient::GetTransferLogList() ;
		string Title = "\t  Transfer Log List Screen";
		string SubTitle = "\t    (" + to_string(vTransferLog.size()) + ") Record(s).";
		system("cls");
		_DrawScreenHeader(Title, SubTitle);

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;

        cout << setw(8) << left << "" << "| " << left << setw(23) << "Date/Time";
        cout << "| " << left << setw(8) << "s.Acct";
        cout << "| " << left << setw(8) << "d.Acct";
        cout << "| " << left << setw(8) << "Amount";
        cout << "| " << left << setw(10) << "s.Balance";
        cout << "| " << left << setw(10) << "d.Balance";
        cout << "| " << left << setw(8) << "User";

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;

        if (vTransferLog.size() == 0)
            cout << "\t\t\t\tNo Transfers Available In the System!";
        else
        {
            for (clsBankClient::stTrnsferLogRecord S : vTransferLog)
            {
                PrintTransferLogRecordLine(S);
                cout << endl;
            }   
        }
        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;

	}
};

