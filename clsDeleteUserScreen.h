#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsPerson.h"
#include "ClsInputValidate.h"
#include "clsUser.h"
using namespace std;

class clsDeleteUserScreen:protected clsScreen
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
	static void ShowDeleteUserScreen()
	{
		_DrawScreenHeader("\t Delete User Screen");

		string UserName = "";
		cout << "\nPlease Enter UserName:";
		UserName = clsInputValidate::ReadString();
		while (!clsUser::IsUserExist(UserName))
		{
			cout << "\nUserName is Already used, choose another one:";
			UserName = clsInputValidate::ReadString();
		}
		clsUser User = clsUser::Find(UserName);
		_PrintUser(User);
		cout << "\nAre you sure you want to delete this user y/n? ";
		char Ans = 'n';
		cin >> Ans;
		if (toupper(Ans) == 'Y')
		{
			if (User.Delete())
			{
				cout << "\nUser Deleted Successfully\n";
				_PrintUser(User);
			}
			else
			{
				cout << "Error,User was not deleted\n";
			}
		}
	}


};

