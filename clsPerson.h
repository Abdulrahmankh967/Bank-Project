#pragma once
#include<iostream>
#include<string>
#include "InterfaceCommunication.h"
using namespace std;
class clsPerson:public InterfaceCommunication
{
private:
	string _FirstName;
	string _Lastname;
	string _Email;
	string _Phone;
public:
	clsPerson(string FirstName, string Lastname, string Email, string Phone)
	{
		_FirstName = FirstName;
		_Lastname = Lastname;
		_Email = Email;
		_Phone = Phone;
	}
	//Property set
	void setFirstName(string FirstName)
	{
		_FirstName = FirstName;
	}
	string GetFirstName()
	{
		return _FirstName;
	}
	_declspec(property(get = GetFirstName, put = setFirstName))string FirstName;
	void setLastName(string LastName)
	{
		_Lastname = LastName;
	}
	string GetLastName()
	{
		return _Lastname;
	}
	_declspec(property(get = GetLastName, put = setLastName))string LastName;
	void setEmail(string Email)
	{
		_Email = Email;
	}
	string GetEmail()
	{
		return _Email;
	}
	_declspec(property(get = GetEmail, put = setEmail))string Email;
	void setPhone(string Phone)
	{
		_Phone = Phone;
	}
	string GetPhone()
	{
		return _Phone;
	}
	_declspec(property(get = GetPhone, put = setPhone))string Phone;
	string FullName()
	{
		return _FirstName + _Lastname;
	}
	void SendEmail(string Title,string Body)
	{

	}
	void SendFax(string Title, string Body)
	{

	}
	void SendSMS(string Title, string Body)
	{

	}
};