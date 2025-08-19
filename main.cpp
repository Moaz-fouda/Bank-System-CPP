#include <string>
#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
using namespace std;
const string FileName = "ClientData.txt";
struct Client {
	string AccountNumber;
	string pincode;
	string Name;
	string phoneNumber;
	double Balance;
};
vector<string> splitstring(string s1, string delim) {
	vector<string> result;
	size_t pos = 0;
	string word;
	while ((pos = s1.find(delim)) != string::npos) {
		word = s1.substr(0, pos);
		result.push_back(word);
		s1.erase(0, pos + delim.length());
	}
	if (!s1.empty()) {
		result.push_back(s1); // Add the last part after the last delimiter
	}
	return result;

}
Client ConvertoRecord(string s1, string delim) {
	Client c;
	vector<string> v = splitstring(s1, delim);

	if (v.size() < 5) {

		c.AccountNumber = "";
		c.pincode = "";
		c.Name = "";
		c.phoneNumber = "";
		c.Balance = 0.0;
		return c;
	}

	c.AccountNumber = v[0];
	c.pincode = v[1];
	c.Name = v[2];
	c.phoneNumber = v[3];
	c.Balance = stof(v[4]);
	return c;
}
string ConvertToString(Client c, string delim) {
	return c.AccountNumber + delim + c.pincode + delim + c.Name + delim + c.phoneNumber + delim + to_string(c.Balance);
}
vector<Client> LoadDataFromFileToVector(string FileName, string delim) {
	fstream file;
	file.open(FileName, ios::in);
	vector<Client> vFileContent;
	if (file.is_open()) {
		string line;
		Client c;
		while (getline(file, line)) {
			c = ConvertoRecord(line, delim);
			vFileContent.push_back(c);
		}
		file.close();


	}
	return vFileContent;

}
void SaveDataToFileFromVector(string FileName, vector<Client>& vFileContent, string delim) {
	fstream file;
	file.open(FileName, ios::out);
	if (file.is_open()) {
		for (Client& c : vFileContent) {
			string record = ConvertToString(c, delim);
			file << record << endl;
		}
		file.close();
	}
	else {
		cout << "Error opening file for writing." << endl;
	}
}
void PrintClientrecords(Client c) {
	cout << "Account Number: " << c.AccountNumber << endl;
	cout << "Pincode: " << c.pincode << endl;
	cout << "Name: " << c.Name << endl;
	cout << "Phone Number: " << c.phoneNumber << endl;
	cout << "Balance: " << c.Balance << endl;
	cout << "------------------------" << endl;
}
void Update(vector<Client>& clients) {
	string acc;
	cout << "Enter Account Number to update: ";
	cin >> acc;
	for (auto& client : clients) {
		if (client.AccountNumber == acc) {
			cout << "Enter new pincode: ";
			cin >> client.pincode;

			cout << "Enter new Name: ";
			getline(cin >> ws, client.Name);

			cout << "Enter new Phone Number: ";
			getline(cin, client.phoneNumber);

			cout << "Enter new Balance: ";
			cin >> client.Balance;

			cout << "Record updated successfully.\n";
			// Save the updated records to the file
			SaveDataToFileFromVector(FileName, clients, ",");
			return;
		}
	}
	cout << "Account number not found.\n";
}
void DeleteRecord(vector<Client>& clients) {
	string acc;
	cout << "Enter Account Number to delete: ";
	cin >> acc;
	for (auto it = clients.begin(); it != clients.end(); ++it) {
		if (it->AccountNumber == acc) {
			clients.erase(it);
			cout << "Record deleted successfully.\n";
			// Save the updated records to the file
			SaveDataToFileFromVector(FileName, clients, ",");
			return;
		}
	}
	cout << "Account number not found.\n";
}
void AddNewRecord(vector<Client>& clients) {
	Client newClient;
	cout << "Enter Account Number: ";
	cin >> newClient.AccountNumber;
	cout << "Enter Pincode: ";
	cin >> newClient.pincode;
	cout << "Enter Name: ";
	getline(cin >> ws, newClient.Name);
	cout << "Enter Phone Number: ";
	getline(cin, newClient.phoneNumber);
	cout << "Enter Balance: ";
	cin >> newClient.Balance;
	clients.push_back(newClient);
	// Save the new record to the file	
	SaveDataToFileFromVector(FileName, clients, ",");
	cout << "New record added successfully.\n";
}
void PrintAllRecords(vector<Client>& clients) {
	clients = LoadDataFromFileToVector(FileName, ",");

	cout << "__________________________________________________________________\n\n";
	cout << "\t\t\tClient List (" << clients.size() << ")\n";
	cout << "__________________________________________________________________\n\n";


	cout << left
		<< "|" << setw(20) << "Account Number"
		<< "|" << setw(15) << "Pincode"
		<< "|" << setw(20) << "Name"
		<< "|" << setw(15) << "Phone Number"
		<< "|" << setw(10) << "Balance"
		<< "|\n";

	cout << string(85, '-') << "\n";

	// Check if empty
	if (clients.empty()) {
		cout << "No records found.\n";
		return;
	}

	// Print Clients
	for (const auto& client : clients) {
		cout << left
			<< "|" << setw(20) << client.AccountNumber
			<< "|" << setw(15) << client.pincode
			<< "|" << setw(20) << client.Name
			<< "|" << setw(15) << client.phoneNumber
			<< "|" << setw(10) << fixed << setprecision(2) << client.Balance
			<< "|\n";
	}
	cout << string(85, '-') << "\n"; // closing line
}

void Menu() {
	cout << "__________________________________________________________________\n\n";

	cout << "\t\t\tMain Menue Screen \n";
	cout << "__________________________________________________________________\n";
	cout << "\t1. Add New Record\n";
	cout << "\t2. Update Record\n";
	cout << "\t3. Delete Record\n";
	cout << "\t4. Print All Records\n";
	cout << "\t5. Find Client\n";
	cout << "\t6. Transaction Menu\n";
	cout << "__________________________________________________________________\n";
	cout << "Enter Your Choice: ";
}
void TransactionMenu() {
	cout << "__________________________________________________________________\n\n";
	cout << "\t\t\tTransaction Menu\n";
	cout << "__________________________________________________________________\n";
	cout << "\t1. Deposit Money\n";
	cout << "\t2. Withdraw Money\n";
	cout << "\t3. Total Money\n";
	cout << "\t4. Main Menue\n";
	cout << "__________________________________________________________________\n";
	cout << "Enter Your Choice: ";
}
void DepositMoney(vector<Client>& clients) {
	string acc;
	double amount;
	cout << "Enter Account Number to deposit: ";
	cin >> acc;
	for (auto& client : clients) {
		if (client.AccountNumber == acc) {
			cout << "Enter amount to deposit: ";
			cin >> amount;
			client.Balance += amount;
			cout << "Deposit successful. New Balance: " << client.Balance << endl;
			// Save the updated records to the file
			SaveDataToFileFromVector(FileName, clients, ",");
			return;
		}
	}
	cout << "Account number not found.\n";
}
void WithdrawMoney(vector<Client>& clients) {
	string acc;
	double amount;
	cout << "Enter Account Number to withdraw: ";
	cin >> acc;
	for (auto& client : clients) {
		if (client.AccountNumber == acc) {
			cout << "Enter amount to withdraw: ";
			cin >> amount;
			if (amount > client.Balance) {
				cout << "Insufficient balance.\n";
				return;
			}
			client.Balance -= amount;
			cout << "Withdrawal successful. New Balance: " << client.Balance << endl;
			// Save the updated records to the file
			SaveDataToFileFromVector(FileName, clients, ",");
			return;
		}
	}
	cout << "Account number not found.\n";
}
void TotalMoney(vector<Client>& clients) {
	double total = 0.0;
	for (const auto& client : clients) {
		total += client.Balance;
	}
	cout << "Total Money in all accounts: " << total << endl;
}


void FindClient(vector<Client>& clients) {
	string acc;
	cout << "Enter Account Number to find: ";
	cin >> acc;
	for (const auto& client : clients) {
		if (client.AccountNumber == acc) {
			PrintClientrecords(client);
			return;
		}
	}
	cout << "Account number not found.\n";
}
void Userchoice(int x, vector<Client>& clients, string del) {
	switch (x) {
	case 1:
		AddNewRecord(clients);
		clients = LoadDataFromFileToVector(FileName, del);
		break;
	case 2: {

		Update(clients);
		clients = LoadDataFromFileToVector(FileName, del);
		break;
	}
	case 3: {


		DeleteRecord(clients);
		clients = LoadDataFromFileToVector(FileName, del);
		break;
	}
	case 4:
		clients = LoadDataFromFileToVector(FileName, del);
		PrintAllRecords(clients);

		break;
	case 5:
		clients = LoadDataFromFileToVector(FileName, del);
		FindClient(clients);
		break;
	case 6: {
		int transactionChoice;
		while (true) {
			TransactionMenu();
			cin >> transactionChoice;
			if (transactionChoice == 4) {
				break; // Exit to main menu
			}
			switch (transactionChoice) {
			case 1:
				DepositMoney(clients);
				break;
			case 2:
				WithdrawMoney(clients);
				break;
			case 3:
				TotalMoney(clients);
				break;
			default:
				cout << "Invalid choice. Please try again.\n";
			}
		}
		break;
	}
	default:
		cout << "Invalid choice. Please try again.\n";
	}
}
int ReadUserChoice() {
	int choice;
	cout << "Enter Number Between 1 to 6:";
	cin >> choice;
	while (cin.fail() || choice < 1 || choice>6) {
		cin.clear();
		cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		cout << "Enter a valid Number ";
		cin >> choice;
	}
	return choice;

}
int main() {
	vector<Client> clients = LoadDataFromFileToVector(FileName, ",");
	int choice;
	while (true) {
		Menu();
		choice = ReadUserChoice();
		Userchoice(choice, clients, ",");

	}


	return 0;
}