#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
using namespace std;
class clsFindUserScreen:protected clsScreen
{
	static void _PrintUser(clsUser User)
	{
		cout << "\nUser Card";
		cout << "\n______________";
		cout << "\nFirstName :" << User.FirstName;
		cout << "\nLastName  :" << User.LastName;
		cout << "\nFullName  :" << User.FullName();
		cout << "\nEmail     :" << User.Email;
		cout << "\nPhone     :" << User.Phone;
		cout << "\nUserName:" << User.UserName;
		cout << "\nPassword  :" << User.Password;
		cout << "\nPermissions   :" << User.Permissions;
		cout << "\n______________";
	}


public:
	static void ShowFindUserScreen()
	{
		_DrawScreenHeader("\t Find Client Screen");

		string UserName = "";
		cout << "\nPlease Enter UserName:";
		UserName = clsInputValidate::ReadString();
		while (!clsUser::IsUserExist(UserName))
		{
			cout << "\nUserName is not found, choose another one:";
			UserName = clsInputValidate::ReadString();
		}
		clsUser User = clsUser::Find(UserName);
		if (!User.IsEmpty())
		{
			cout << "\nUser Found\n";
		}
		else
		{
			cout << "\nUser not Found\n";
		}
		_PrintUser(User);
	}
};

