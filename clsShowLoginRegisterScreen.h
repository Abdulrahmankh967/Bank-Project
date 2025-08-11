#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
using namespace std;
class clsShowLoginRegisterScreen:protected clsScreen
{

    static void PrintLoginRegisterRecordLine(clsUser::stLoginRegisterRecord LoginRegisterRecord)
    {

        cout << setw(8) << left << "" << "| " << setw(35) << left << LoginRegisterRecord.DateTime;
        cout << "| " << setw(20) << left << LoginRegisterRecord.UserName;
        cout << "| " << setw(20) << left << LoginRegisterRecord.Password;
        cout << "| " << setw(10) << left << LoginRegisterRecord.Permission;
    }

public:
	static void ShowLoginRegisterScreen()
	{
        if (!CheckAccessRights(clsUser::enPermissions::pLoginRegister))
        {
            return;// this will exit the function and it will not continue
        }
        vector < clsUser::stLoginRegisterRecord > vLoginRegister = clsUser::GetLoginRegisterList();
        string Title = "\t  Login Register Screen";
        string SubTitle = "\t    (" + to_string(vLoginRegister.size()) + ") Record(s).";
        system("cls");
        _DrawScreenHeader(Title,SubTitle);

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;

        cout << setw(8) << left << "" << "| " << left << setw(35) << "Date/Time";
        cout << "| " << left << setw(20) << "UserName";
        cout << "| " << left << setw(20) << "Password";
        cout << "| " << left << setw(10) << "Permissions";
        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;

        for (clsUser::stLoginRegisterRecord& S : vLoginRegister)
        {
            PrintLoginRegisterRecordLine(S);
            cout << endl;
        }
        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;

	}
};

