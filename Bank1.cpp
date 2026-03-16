#include <iostream>
#include<iomanip>
#include <vector>
#include<string>
#include <fstream>
using namespace std;
void ShowMainMenue();
void GoBackTOTrancactionMenue();
void ShowTransactionMenue();
enum enMainMenueOpetions {eShow=1,eAdd=2,eDelete=3,eUpdate=4,eFind=5,eTransaction,eExit=7};
enum enTransactionMenue { eDeposit=1,ewarhdraw=2,eTotalBal=3,eMainMenue=4};
const string ClientsFileName = "Cleints.txt";
struct sClient
{
	string AccountNumber;
	string PinCode;
	string Name;
	string PhoneNumber;
	int AccountBalance;
	bool MarkForDelete = false;


};
vector<string>splitString(string s1, string Delim)
{
	vector<string>vString;
	short pos = 0;
	string sWord;

	while ((pos = s1.find(Delim)) != std::string::npos)
	{
		sWord = s1.substr(0, pos);
		if (sWord != "")
		{
			vString.push_back(sWord);

		}
		s1.erase(0, pos + Delim.length());

	}
	if (s1 != "")
	{
		vString.push_back(s1);

	}


	return vString;




}
sClient convertLineToRecord(string line, string seperator = "#//#")
{

	sClient client;
	vector<string>vClient;

	vClient = splitString(line, seperator);
	client.AccountNumber = vClient[0];
	client.PinCode = vClient[1];
	client.Name = vClient[2];
	client.PhoneNumber = vClient[3];
	client.AccountBalance = stod(vClient[4]);



	return client;


}
bool ClientExistsByAccountNumber(string AccountNumber, string
	FileName)
{
	vector <sClient> vClients;
	fstream MyFile;
	MyFile.open(FileName, ios::in);//read Mode
	if (MyFile.is_open())
	{
		string Line;
		sClient Client;
		while (getline(MyFile, Line))
		{
			Client = convertLineToRecord(Line);
			if (Client.AccountNumber == AccountNumber)
			{
				MyFile.close();
				return true;
			}
			vClients.push_back(Client);
		}
		MyFile.close();
	}
	return false;
}
sClient ReadNewClient()
{
	sClient Client;


	cout << "Enter Account Number?";
    getline(cin >> ws, Client.AccountNumber);

	while (ClientExistsByAccountNumber(Client.AccountNumber,ClientsFileName))
	{
		cout << "\nClient with [" << Client.AccountNumber << "] already exists, Enter another Account Number ? ";
		getline(cin >> ws, Client.AccountNumber);
	}
	cout << "Enter Pine Code?";
	getline(cin, Client.PinCode);

	cout << "Enter your name?";
	getline(cin, Client.Name);

	cout << "Enter Phone Number?";
	getline(cin, Client.PhoneNumber);

	cout << "Enter AccountBalance?";
	cin >> Client.AccountBalance;


	return Client;
	

}
void PrintRecord(sClient client)
{

	cout << "\n\n The following are the Clients  details :\n";
	cout << "----------------------------------------------------\n";
	cout << "\nAccount Number :" << client.AccountNumber;
	cout << "\nPincode        :" << client.PinCode;
	cout << "\nNambe          :" << client.Name;
	cout << "\nphone Number   :" << client.PhoneNumber;
	cout << "\nAccount Balance:" << client.AccountBalance;
	cout << "\n----------------------------------------------------\n";

}
string convertRecordToLine(sClient Client, string seperater = "#//#")
{

	string stClientRecord = "";

	stClientRecord += Client.AccountNumber + seperater;
	stClientRecord += Client.PinCode + seperater;
	stClientRecord += Client.Name + seperater;
	stClientRecord += Client.PhoneNumber + seperater;
	stClientRecord += to_string(Client.AccountBalance);


	return stClientRecord;


}

void AddDataLineToFile(string FileName, string sDataLine)
{
	fstream Myfile;
	Myfile.open(FileName, ios::out | ios::app);

	if (Myfile.is_open())
	{
		Myfile << sDataLine << endl;


		Myfile.close();

	}



}
void AddNewClient()
{
	sClient Client;
	Client = ReadNewClient();
	AddDataLineToFile(ClientsFileName, convertRecordToLine(Client));





}
void AddClients()
{
	char AddMore = 'Y';

	do
	{
		//system("cls");
		cout << "Add New Client :\n\n";

		AddNewClient();
		cout << "\nClient Added successfully ,do you want add more client ?";
		cin >> AddMore;



	} while (toupper(AddMore) == 'Y');




}

vector<sClient>LoadClientsDataFromFile(string FileName)
{

	vector<sClient>vClients;

	fstream MyFile;

	MyFile.open(FileName, ios::in);

	if (MyFile.is_open())
	{
		string line;
		sClient Client;


		while (getline(MyFile, line))
		{

			Client = convertLineToRecord(line);
			vClients.push_back(Client);


		}
		MyFile.close();



	}
	return vClients;


}
void PrintClientRecord(sClient Client)
{
	cout << "| " << setw(15) << left << Client.AccountNumber;
	cout << "| " << setw(10) << left << Client.PinCode;
	cout << "| " << setw(40) << left << Client.Name;
	cout << "| " << setw(12) << left << Client.PhoneNumber;
	cout << "| " << setw(12) << left << Client.AccountBalance;
}
void PrintAllClientsData(vector<sClient>vClients)
{
	cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ")<<Client(s).";
	cout <<
		"\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	cout << "| " << left << setw(15) << "Accout Number";
	cout << "| " << left << setw(10) << "Pin Code";
	cout << "| " << left << setw(40) << "Client Name";
	cout << "| " << left << setw(12) << "Phone";
	cout << "| " << left << setw(12) << "Balance";
	cout <<
		"\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	for (sClient Client : vClients)
	{
		PrintClientRecord(Client);
		cout << endl;
	}
	cout <<
		"\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;



}
string ReadAccountNumber()
{
	string AccountNumber;
	cout << "Please enter AccountNumber ?";
	cin >> AccountNumber;
	return AccountNumber;

}
bool FindClientByAccountNumber2(string AccountNumber, vector<sClient> vClients, sClient& Client)
{
	for (sClient C : vClients)
	{
		if (C.AccountNumber == AccountNumber)
		{
			Client = C;
			return true;
		}
	}
	return false;
}
bool FindClientByAccountNumber(sClient& Client, string AccountNumber)
{
	vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);

	for (sClient C : vClients)
	{
		if (C.AccountNumber == AccountNumber)
		{
			Client = C;
			return true;


		}


	}

	return false;
}
bool MarkClientForDelelteByAccountNumber(string AccountNumber, vector<sClient>& vClient)
{
	for (sClient& C : vClient)
	{

		if (C.AccountNumber == AccountNumber)
		{
			C.MarkForDelete = true;
			return true;

		}


	}
	return false;


}
vector<sClient>SaveClientsForFile(string FileName, vector<sClient> vClient)
{
	fstream Myfile;
	Myfile.open(FileName, ios::out);

	string DataLine;
	if (Myfile.is_open())
	{

		for (sClient C : vClient)
		{

			if (C.MarkForDelete == false)
			{
				DataLine = convertRecordToLine(C);
				Myfile << DataLine << endl;


			}



		}
		Myfile.close();

	}
	return vClient;

}

bool DeleteClientInFile(string AccountNumber, vector<sClient>& vClient)
{
	sClient Client;
	char Answer = 'n';

	if (FindClientByAccountNumber2(AccountNumber, vClient, Client))
	{
		PrintRecord(Client);



		cout << "\n\n Are You Sure you want to Delete this client Y/N ?";
		cin >> Answer;
		if (Answer == 'Y' || Answer == 'y')
		{

			MarkClientForDelelteByAccountNumber(AccountNumber, vClient);
			SaveClientsForFile(ClientsFileName, vClient);

			vClient = LoadClientsDataFromFile(ClientsFileName);

			cout << "\n Client Deleted  Succesfully.";
			return true;


		}

	}
	else
	{
		cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
		return false;
	}



}
sClient EditClientInfo(string AccpuntNumber)
{

	sClient Client;

	Client.AccountNumber = AccpuntNumber;
	cout << "Enter Pine Code?";
	getline(cin >> ws, Client.PinCode);

	cout << "Enter your name?";
	getline(cin, Client.Name);

	cout << "Enter Phone Number?";
	getline(cin, Client.PhoneNumber);

	cout << "Enter AccountBalance?";
	cin >> Client.AccountBalance;



	return Client;






}

bool UpdateClientInFile(string AccountNumber, vector<sClient>& vClient)
{
	sClient Client;
	char Answer = 'n';

	if (FindClientByAccountNumber2(AccountNumber, vClient, Client))
	{
		PrintRecord(Client);



		cout << "\n\n Are You Sure you want to Update this client Y/N ?";
		cin >> Answer;
		if (Answer == 'Y' || Answer == 'y')
		{

			for (sClient& C : vClient)
			{
				if (C.AccountNumber == AccountNumber)
				{
					C = EditClientInfo(AccountNumber);
					break;

				}



			}
			SaveClientsForFile(ClientsFileName, vClient);

			//Refresh
			vClient = LoadClientsDataFromFile(ClientsFileName);

			cout << "\n Client Deleted  Succesfully.";
			return true;


		}

	}
	else
	{
		cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
		return false;
	}



}
void ShowFindScreen()
{
	cout << "\n---------------------------------------------\n";
	cout << "\t\tFind Client Screen\n";
	cout << "---------------------------------------------\n";
	sClient client;
	string AccountNumber = ReadAccountNumber();
	if (FindClientByAccountNumber(client, AccountNumber))
	{

		PrintRecord(client);

	}
	else
	{
		cout << "The client (" << AccountNumber << ") Not Found!" << endl;
	}


}
void ShowAddClientScreen()
{
	cout << "\n---------------------------------------------\n";
	cout << "\t\tAdd Clients Screen\n";
	cout << "---------------------------------------------\n";


		AddClients();

	

}
void ShowDeleteScreen()
{
	cout << "\n---------------------------------------------\n";
	cout << "\t\tShow Delete Screen\n";
	cout << "---------------------------------------------\n";
	string AccountNumber = ReadAccountNumber();
	vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
	DeleteClientInFile(AccountNumber, vClients);


}
void ShowExitScreen()
{
	cout << "\n---------------------------------------------\n";
	cout << "\t\tThe Program Ends :-)\n";
	cout << "---------------------------------------------\n";


}
void ShowUpdateScreen()
{

	cout << "\n---------------------------------------------\n";
	cout << "\t\tShow Update Screen\n";
	cout << "\n---------------------------------------------\n";
	string AccountNumber = ReadAccountNumber();
	vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
	UpdateClientInFile(AccountNumber, vClients);

}
void ShowClientsScreen()
{   

	

	vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
	PrintAllClientsData(vClients);


}
bool DepositBalanceToClientByAccountNumber(string AccountNumber, vector<sClient>& vClient,double Amount)
{
	char Answer = 'n';
	
	cout << "\n\nAre You Sure you want Perform  this transaction Y/N ?";
	cin >> Answer;
	if (Answer == 'Y' || Answer == 'y')
	{

		for (sClient& C : vClient)
		{
			if (C.AccountNumber == AccountNumber)
			{
				C.AccountBalance +=  Amount;
				SaveClientsForFile(ClientsFileName, vClient);
				cout << "Done Successfully .New Balance is " << C.AccountBalance;
				return true;

			}



		}
		
		return false;


	}






}
void PrintClientRecordBalanceLine(sClient Client)
{
	cout << "| " << setw(15) << left << Client.AccountNumber;
	cout << "| " << setw(40) << left << Client.Name;
	cout << "| " << setw(12) << left << Client.AccountBalance;
}
void ShowTotalBalances()
{
	vector <sClient> vClients =LoadClientsDataFromFile(ClientsFileName);
	cout << "\n\t\t\t\t\tBalances List (" << vClients.size() << ")Client(s).";
		cout <<
		"\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	cout << "| " << left << setw(15) << "Accout Number";
	cout << "| " << left << setw(40) << "Client Name";
	cout << "| " << left << setw(12) << "Balance";
	cout <<
		"\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	double TotalBalances = 0;
	if (vClients.size() == 0)
		cout << "\t\t\t\tNo Clients Available In the System!";
	else
		for (sClient Client : vClients)
		{
			
			PrintClientRecordBalanceLine(Client);
			TotalBalances += Client.AccountBalance;
			cout << endl;
		}
	cout <<
		"\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	cout << "\t\t\t\t\t Total Balances = " << TotalBalances;
}
void ShowTotalBalancesScreen()
{
	ShowTotalBalances();
}
void ShowWarhdrawScreen()
{
	cout << "---------------------------------------------\n";
	cout << "\t\tWarhdrawScreen\n";
	cout << "\n---------------------------------------------\n";


	sClient Client;
	vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
	string AccountNumber = ReadAccountNumber();




	while (!FindClientByAccountNumber2(AccountNumber, vClients, Client))
	{

		cout << "\nClient with [" << Client.AccountNumber << "]does not exists.\n";
		AccountNumber = ReadAccountNumber();


	}
	PrintRecord(Client);

	double Amount = 0;
	cout << "Please enter warthdraw Amount";
	cin >> Amount;



	while (Amount > Client.AccountBalance)
	{
		cout << "\nAmount Exceeds the balance, you can withdraw upto : " << Client.AccountBalance << endl;
		cout << "Please enter another amount? ";
		cin >> Amount;



	}



	DepositBalanceToClientByAccountNumber(AccountNumber, vClients, Amount*-1);
















}
void ShowDepositScreen()
{
	cout << "---------------------------------------------\n";
	cout << "\t\tDeposit Screen\n";
	cout << "\n---------------------------------------------\n";

	sClient Client;
	vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
	string AccountNumber = ReadAccountNumber();




	while (!FindClientByAccountNumber2(AccountNumber, vClients, Client))
	{

		cout << "\nClient with [" << Client.AccountNumber << "]does not exists.\n";
		AccountNumber = ReadAccountNumber();


	}
	PrintRecord(Client);

	double Amount = 0;
	cout << "\nPlease enter deposit Amount";
	cin >> Amount;

	DepositBalanceToClientByAccountNumber(AccountNumber, vClients, Amount);





}
short ReadMainMenueOption()
{
	short chose;
	cout << "Chose what do you want to do ? [1 to 7]? ";
	cin >> chose;
	return chose;

}
short ReadTransactionMenueOption()
{
	short chose;
	cout << "Chose what do you want to do ? [1 to 4]? ";
	cin >> chose;
	return chose;

}
void GoBackTOTrancactionMenue()
{

	cout << "\n\nPress any Key to go back to Transaction Menue... ";
	system("pause");
	ShowTransactionMenue();






}
void PerfromTranactionsMenueOption(enTransactionMenue TransactionMenueOption)
{
	switch (TransactionMenueOption)
	{
	case enTransactionMenue::eDeposit:
	{
		system("cls");
		ShowDepositScreen();
		GoBackTOTrancactionMenue();
		break;
	}
	case enTransactionMenue::ewarhdraw:
	{
		system("cls");
		ShowWarhdrawScreen();
		GoBackTOTrancactionMenue();
		break;
	}
	case enTransactionMenue::eTotalBal:
	{
		system("cls");
		ShowTotalBalancesScreen();
		GoBackTOTrancactionMenue();
		break;
	}
	case enTransactionMenue::eMainMenue:
	{
		ShowMainMenue();
	}
	}
}
void ShowTransactionMenue()
{
	system("cls");
	cout << "=======================================\n";
	cout << "\t\t Transaction Menue Screen\n";
	cout << "=======================================\n";
	cout << "\t[1]Deposit.\n";
	cout << "\t[2]Whithdraw.\n";
	cout << "\t[3]Total Balance. \n";
	cout << "\t[4]Main Menue.\n";
	cout << "=======================================\n";
	PerfromTranactionsMenueOption((enTransactionMenue)ReadTransactionMenueOption());



}
void GoBackToMainMenue();

void  PerformMainMenueOption (enMainMenueOpetions option)
{
	

	switch (option)
	{
	case enMainMenueOpetions::eShow:
		system("cls");
		ShowClientsScreen();
		GoBackToMainMenue();
		break;

	case enMainMenueOpetions::eAdd:
		system("cls");
		ShowAddClientScreen();
		GoBackToMainMenue();
		break;


	case enMainMenueOpetions::eDelete:
		system("cls");
		ShowDeleteScreen();
		GoBackToMainMenue();
		break;

	case enMainMenueOpetions::eUpdate:
		system("cls");
		ShowUpdateScreen();
		GoBackToMainMenue();
		break;
		 
	case enMainMenueOpetions::eFind:
		system("cls");
		ShowFindScreen();
		GoBackToMainMenue();
		break;

	case enMainMenueOpetions::eTransaction:
		system("cls");
		ShowTransactionMenue();
		GoBackToMainMenue();
		break;

	case enMainMenueOpetions::eExit:
		system("cls");
		ShowExitScreen();
		break;


	}



}
void ShowMainMenue()
{
	system("cls");
	cout << "=======================================\n";
	cout << "\t\t Main Menue Screen\n";
	cout << "=======================================\n";
	cout << "\t[1]Show Client List .\n";
	cout << "\t[2]Add New Client.\n";
	cout << "\t[3]Delete Client. \n";
	cout << "\t[4]Update Client Info.\n";
	cout << "\t[5]Find Client .\n";
	cout << "\t[6]Transactions .\n";
	cout << "\t[7]Exit.\n";
	cout << "=======================================\n";
	PerformMainMenueOption((enMainMenueOpetions)ReadMainMenueOption());



}



int main()
{ 
	
	ShowMainMenue();
	return 0;
}
void GoBackToMainMenue()
{

	cout << "\n\nPress any Key to go back to Main Menue... ";
	system("pause");
	ShowMainMenue();






}