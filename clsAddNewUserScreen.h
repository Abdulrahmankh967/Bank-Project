#pragma once
#include <iostream>
#include "clsScreen.h"
#include "ClsInputValidate.h"
#include "clsUser.h"
using namespace std;
class clsAddNewUserScreen:protected clsScreen
{
	static int _ReadPermissionsToSet()
	{
		int Permissions = 0;
		char Answer = 'n';


		cout << "\nDo you want to give full access? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			return -1;
		}

		cout << "\nDo you want to give access to : \n ";

		cout << "\nShow Client List? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			Permissions += clsUser::enPermissions::pListClients;
		}

		cout << "\nAdd New Client? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			Permissions += clsUser::enPermissions::pAddNewClient;
		}

		cout << "\nDelete Client? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			Permissions += clsUser::enPermissions::pDeleteClient;
		}

		cout << "\nUpdate Client? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			Permissions += clsUser::enPermissions::pUpdateClients;
		}

		cout << "\nFind Client? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			Permissions += clsUser::enPermissions::pFindClient;
		}

		cout << "\nTransactions? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			Permissions += clsUser::enPermissions::pTranactions;
		}

		cout << "\nManage Users? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			Permissions += clsUser::enPermissions::pManageUsers;
		}
		cout << "\nLogin Register? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			Permissions += clsUser::enPermissions::pLoginRegister;
		}
		return Permissions;

	}
	static void _ReadUserInfo(clsUser &User)
	{
		cout << "\nEnter First Name:";
		User.FirstName = clsInputValidate::ReadString();
		cout << "\nEnter Last Name:";
		User.LastName = clsInputValidate::ReadString();
		cout << "\nEnter Email:";
		User.Email = clsInputValidate::ReadString();
		cout << "\nEnter Phone:";
		User.Phone = clsInputValidate::ReadString();
		cout << "\nEnter Password:";
		User.Password = clsInputValidate::ReadString();
		cout << "\nEnter Permissions";
		User.Permissions = _ReadPermissionsToSet();
	}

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
	static void ShowAddNewUserScreen()
	{
		_DrawScreenHeader("\t Add New User Screen");
		string UserName = "";
		cout << "\nPlease Enter UserName:";
		UserName = clsInputValidate::ReadString();
		while (clsUser::IsUserExist(UserName))
		{
			cout << "\nUserName is Already used, choose another one:";
			UserName = clsInputValidate::ReadString();
		}

		clsUser NewUser = clsUser::GetAddNewUserObject(UserName);

		_ReadUserInfo(NewUser);

		clsUser::enSaveResults SaveResult = NewUser.Save();


		switch (SaveResult)
		{
		case  clsUser::enSaveResults::svSucceeded:
		{
			cout << "\nUser Added Successfully :-)\n";
			_PrintUser(NewUser);
			break;
		}
		case clsUser::enSaveResults::svFaildEmptyObject:
		{
			cout << "\nError User was not saved because it's Empty";
			break;
		}
		{
		case clsUser::enSaveResults::svFaildUserExists:
		{
			cout << "\nError User was not saved because UserName is used!\n";
			break;
		}

		}
		}
	}
};

