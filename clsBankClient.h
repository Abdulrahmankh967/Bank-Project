#pragma once
#include<iostream>
#include<vector>
#include<string>
#include<fstream>
#include "ClsInputValidate.h"
#include "clsUtil.h"
#include "clsPerson.h"
#include "clsString.h"
class clsBankClient :public clsPerson
{
private:
	enum enMode { EmptyMode = 0, UpdateMode = 1, AddNewMode = 2 };
	enMode _Mode;
	string _AccountNumber;
	string _PinCode;
	float  _AccountBalance;
	bool _MarkForDelete=false;

	static clsBankClient _ConvertLineToClientObject(string S, string delim = "#//#")
	{
		vector<string>vClientData;
		vClientData = clsString::Split(S, delim);

		return clsBankClient(enMode::UpdateMode, vClientData[0], vClientData[1], vClientData[2],
			vClientData[3], vClientData[4],vClientData[5], stod(vClientData[6]));
	}
	static string _ConvertRecordtoLine(clsBankClient Info, string delim = "#//#")
	{
		string S = "";
		S += Info.FirstName + delim;
		S += Info.LastName + delim;
		S += Info.Email + delim;
		S += Info.Phone + delim;
		S += Info.AccountNumber() + delim;
		S += Info.PinCode + delim;
		S += to_string(Info.AccountBalance);

		return S;
	}
	struct stTrnsferLogRecord;
	static stTrnsferLogRecord _ConvertTransferLogLineToRecord(string S,string delim="#//#")
	{
		vector<string>vData;
		vData = clsString::Split(S, delim);
		stTrnsferLogRecord Record;

		Record.DateTime = vData[0];
		Record.SourceAccountNumber = vData[1];
		Record.DesAccountNumber = vData[2];
		Record.Amount =stoi( vData[3]);
		Record.sAmount = stoi(vData[4]);
		Record.desAmount = stoi(vData[5]);
		Record.UserName = vData[6];

		return Record;
	}
	static clsBankClient _GetEmptyClientObject()
	{
		return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}
	static vector<clsBankClient> _LoadDataFromFile()
	{
		vector<clsBankClient>vCLient;
		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);
		if (MyFile.is_open())
		{
			string Line;

			while (getline(MyFile, Line))
			{
				clsBankClient CLient = _ConvertLineToClientObject(Line, "#//#");
				vCLient.push_back(CLient);
			}
			MyFile.close();
		}
		return vCLient;
	}
	vector<clsBankClient> _SaveDataToFile(vector<clsBankClient>& VS)
	{
		fstream MyFile;
		string Line;
		MyFile.open("Clients.txt", ios::out);
		if (MyFile.is_open())
		{

			for (clsBankClient& c : VS)
			{
				if (c._MarkForDelete == false)
				{
					Line = _ConvertRecordtoLine(c);
					MyFile << Line << endl;
				}
			}
			MyFile.close();
		}
		return VS;
	}
	void _Update()
	{
		vector<clsBankClient> _vClient;
		_vClient = _LoadDataFromFile();
		for (clsBankClient& c : _vClient)
		{
			if (c.AccountNumber() == AccountNumber())
			{
				c = *this;
				break;
			}
		}
		_SaveDataToFile(_vClient);
	}
	string _PrepareTransferLogRecord(float Amount, clsBankClient DestinationClient,
		string UserName, string Seperator = "#//#")
	{
		string TransferLogRecord = "";
		TransferLogRecord += clsDate::GetSysteTimeString() + Seperator;
		TransferLogRecord += AccountNumber() + Seperator;
		TransferLogRecord += DestinationClient.AccountNumber() + Seperator;
		TransferLogRecord += to_string(Amount) + Seperator;
		TransferLogRecord += to_string(AccountBalance) + Seperator;
		TransferLogRecord += to_string(DestinationClient.AccountBalance) + Seperator;
		TransferLogRecord += UserName;
		return TransferLogRecord;
	}
	void _AddDataLineToFile(string  stDataLine)
	{
		fstream MyFile;
		MyFile.open("Clients.txt", ios::out | ios::app);

		if (MyFile.is_open())
		{
			MyFile << stDataLine << endl;

			MyFile.close();
		}
	}
	void _AddNew()
	{
		_AddDataLineToFile(_ConvertRecordtoLine(*this));
	}
    void _RegisterTransferLog(float Amount,clsBankClient DestinationCLient,string UserName)
	{
		string DataLine = _PrepareTransferLogRecord(Amount,DestinationCLient,UserName);
		fstream MyFile;
		MyFile.open("TransferLog.txt", ios::out | ios::app);
		if (MyFile.is_open())
		{
			MyFile << DataLine << endl;

			MyFile.close();
		}
	}
public:


	clsBankClient(enMode Mode, string Firstname, string Lastname, string Email, string Phone, string AccountNamber, string PinCode, float AccountBalance) :
		clsPerson(Firstname, Lastname, Email, Phone)
	{
		_Mode = Mode;
		_AccountNumber = AccountNamber;
		_PinCode = PinCode;
		_AccountBalance = AccountBalance;
	}
	struct stTrnsferLogRecord
	{
		string SourceAccountNumber, DesAccountNumber,UserName,DateTime;
		float Amount=0, sAmount=0, desAmount=0;
	};
	bool IsEmpty()
	{
		return (_Mode == enMode::EmptyMode);
	}
	string AccountNumber()
	{
		return _AccountNumber;
	}
	void setPinCode(string PinCode)
	{
		_PinCode = PinCode;
	}
	string GetPinCode()
	{
		return _PinCode;
	}
	_declspec(property(get = GetPinCode, put = setPinCode))string PinCode;
	void setAccountBalance(float AccountBalance)
	{
		_AccountBalance = AccountBalance;
	}
	float GetAccountBalance()
	{
		return _AccountBalance;
	}
	_declspec(property(get = GetAccountBalance, put = setAccountBalance))float AccountBalance;

	
	static clsBankClient Find(string AccountNumber)
	{
		vector<clsBankClient>vClients;
		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);//read mode
		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsBankClient Client = _ConvertLineToClientObject(Line);
				if (Client.AccountNumber() == AccountNumber)
				{
					MyFile.close();
					return Client;
				}
				vClients.push_back(Client);
			}
			MyFile.close();
		}
		return _GetEmptyClientObject();
	}
	bool Delete()
	{
		vector<clsBankClient>_vClients=_LoadDataFromFile();

		for (clsBankClient& C : _vClients)
		{
			if (C.AccountNumber() == _AccountNumber)
			{
				C._MarkForDelete = true;
				break;
			}
		}
		_SaveDataToFile(_vClients);
		*this = _GetEmptyClientObject();
		return true;
	}
	static clsBankClient Find(string AccountNumber, string PinCode)
	{
		vector<clsBankClient>vClients;
		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);//read mode
		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsBankClient Client = _ConvertLineToClientObject(Line);
				if (Client.AccountNumber() == AccountNumber && Client.PinCode == PinCode)
				{
					MyFile.close();
					return Client;
				}
				vClients.push_back(Client);
			}
			MyFile.close();
		}
		return _GetEmptyClientObject();
	}
	static bool IsCLientExist(string AccountNumber)
	{
		clsBankClient Client = clsBankClient::Find(AccountNumber);
		return (!Client.IsEmpty());
	}
	enum enSaveResults { svFaildEmptyObject = 0, svSucceeded = 1 ,svFaildAccountNumberExists=2};

	enSaveResults save()
	{
		switch (_Mode)
		{
		case enMode::EmptyMode:
		{

			return enSaveResults::svFaildEmptyObject;

		}
		case enMode::UpdateMode:
		{
			_Update();
			return enSaveResults::svSucceeded;
		}
		case enMode::AddNewMode:
		{
			if (clsBankClient::IsCLientExist(_AccountNumber))
				return enSaveResults::svFaildEmptyObject;
			else
			{
				_AddNew();
				_Mode = enMode::AddNewMode;
				return enSaveResults::svSucceeded;
			}
		}
		}
		return enSaveResults::svSucceeded;
	}
	void Deposite(double amount)
	{
		_AccountBalance += amount;
		save();
	}
	bool Withdraw(double amount)
	{
		if (amount > _AccountBalance)
		{
			return false;
		}
		else
		{
			_AccountBalance -= amount;
			save();
		}
		return true;
	}
	static clsBankClient GetAddNewClientObject(string AccountNumber)
	{
		return clsBankClient(enMode::AddNewMode, "", "", "", "", AccountNumber, "", 0);
	}
	static vector<clsBankClient> GetClientsList()
	{
		return _LoadDataFromFile();
	}
	static double GetTotalBalances()
	{
		vector<clsBankClient> vCleint = GetClientsList();
		double TotalBalances=0;
		for (clsBankClient& C : vCleint)
		{
			TotalBalances += C.AccountBalance;
		}
		return TotalBalances;
	}
   //My Solution
	static void Transfer(clsBankClient &clientfrom, clsBankClient &clientto)
	{
		int amount=0;
		char ans = 'n';
		do
		{
			cout << "\nEnter Transfer Amount? ";
			amount = clsInputValidate::ReadDblNumber();
			if (amount > clientfrom.AccountBalance)
			{
				cout<<"\nCannot Withdraw, Insufficient Balance!\n";
				cout << "\nEnter Transfer Amount? ";
				amount = clsInputValidate::ReadDblNumber();
			}
			cout << "Are you sure you want to perform this transaction?y/n? ";
			cin >> ans;

		} while (toupper(ans)=='n');
		clientfrom.Withdraw(amount);
		clientto.Deposite(amount);
	} 
	//Abu Hadhoud Solution
	bool Transfer(float amount, clsBankClient& DestinationClient,string UserName)
	{
		if (amount > AccountBalance)
		{
			return false;
		}
		Withdraw(amount);
		DestinationClient.Deposite(amount);
		_RegisterTransferLog(amount, DestinationClient, UserName);
		return true;
	}
	static vector<stTrnsferLogRecord> GetTransferLogList()
	{
		vector<stTrnsferLogRecord>vLoginRegister;
		fstream MyFile;
		MyFile.open("TransferLog.txt", ios::in);
		if (MyFile.is_open())
		{
			string Line;
			stTrnsferLogRecord LG;
			while (getline(MyFile, Line))
			{
				LG = _ConvertTransferLogLineToRecord(Line);
				vLoginRegister.push_back(LG);

			}
			MyFile.close();
		}
		return vLoginRegister;
	}
};
