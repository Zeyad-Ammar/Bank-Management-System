// project 1 course 7 problem solveing 3.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <vector>
#include <iomanip>
#include <fstream>
#include <string>
#include<cmath>



using namespace std;

int theUserPermission{ -1 };

struct stClientData
{
    string accountNumber;
    string pinCode;
    string name;
    string phone;
    double balance = 0;
    bool markForDelete = 0;
};

struct stUserData {
    string userName;
    string password;
    int permission{ -1 };
    bool markForDelete = 0;
};

enum class enMenueOptions
{
    LISTCLIENTS=1 , ADDNECLIENT,
    DELETECLIENT, UPDATECLIENT,
    FINDCLIENT, TRANSACTIONS,
    MANAGEUSER, LOGOUT
};

void login();
void manageUsers();
void runProgram();
void transactionsMoney();
string readUserName();
string readPassword();
int readPermissions();
vector<stUserData> loadFileToVectorOfRecordsInUserStruct(string fileName, string delimeter);
vector<string> convertLineToTokens(string line, string delimeter) {
    short pos = 0;
    string word;
    vector<string> vSeperatedFileds;
    while ((pos = line.find(delimeter)) != line.npos) {

        word = line.substr(0, pos);

        if (word != "") {

            vSeperatedFileds.push_back(word);

        }
        line.erase(0, pos + delimeter.length());

    }
    if (line != "") {

        vSeperatedFileds.push_back(line);
    }
    return vSeperatedFileds;
}



stClientData ConvertLineToRecord(string line, string delimeter) {
    vector<string> vSeperatedFileds = convertLineToTokens(line, delimeter);

    stClientData client;
    client.accountNumber = vSeperatedFileds[0];
    client.pinCode = vSeperatedFileds[1];
    client.name = vSeperatedFileds[2];
    client.phone = vSeperatedFileds[3];
    client.balance = stod(vSeperatedFileds[4]);


    return client;


}

vector<stClientData> loadFileToVectorOfRecords(string fileName, string delimeter)
{
    vector<stClientData> vClientsData;
    fstream clientsFile;

    clientsFile.open(fileName, ios::in);
    if (clientsFile.is_open()) {

        string line;
        stClientData client;

        while (getline(clientsFile, line)) {

            client = ConvertLineToRecord(line, delimeter);
            vClientsData.push_back(client);
        }

        clientsFile.close();

    }
    return vClientsData;
}

void printListHeader(vector<stClientData> vClientsData) {

    cout << "\t\t\t\tClient List (" << vClientsData.size() << ") Clients(s).\n";
    cout << "____________________________________________________________________________________";
    cout << "______________________________\n";
    cout << "| " << setw(20) << "Account Number  ";
    cout << "| " << setw(15) << "Pin Code  ";
    cout << "| " << setw(40) << "Client Name   ";
    cout << "| " << setw(20) << "phone  ";
    cout << "| " << setw(30) << "balance  ";

    cout << "\n____________________________________________________________________________________";
    cout << "______________________________\n";




}

void displayClintList(vector<stClientData> vClientsData) {

    for (stClientData client : vClientsData) {

        cout << "| " << setw(20) << client.accountNumber;
        cout << "| " << setw(15) << client.pinCode;
        cout << "| " << setw(40) << client.name;
        cout << "| " << setw(20) << client.phone;
        cout << "| " << setw(30) << client.balance;
        cout << endl;

    }
    cout << "____________________________________________________________________________________";
    cout << "______________________________\n";



}

void printAccessDeniedScreen() {
    cout << "- - - - - - - - - - - - - - - - - - -\n";
    cout << "Access Denied,\n";
    cout << "You don't Have Permission To Do this,\n";
    cout << "Please Contact Your Admin.\n";
    cout << "- - - - - - - - - - - - - - - - - - -\n";
}

bool hasPermission(enMenueOptions theOption) {
    if (theUserPermission == -1)
        return 1;

    short arrOptionValue[]{ 1,2,4,8,16,32,64 };

    if ((theUserPermission & arrOptionValue[int(theOption) - 1]) == arrOptionValue[int(theOption)-1])
        return 1;
    else
        return 0;
    
}

void showClientList(string fileName) {


    if (hasPermission(enMenueOptions::LISTCLIENTS)) {
        vector<stClientData> vClinetsData = loadFileToVectorOfRecords(fileName, "#//#");


        printListHeader(vClinetsData);
        displayClintList(vClinetsData);

    }
    else {
        printAccessDeniedScreen();
    }




}

bool isClientExists(string accountNumber, vector<stClientData> vClientsData) {

    for (const stClientData& client : vClientsData) {
        if (client.accountNumber == accountNumber) {
            return 1;
        }
    }
    return 0;

}

stClientData readNewCard(vector<stClientData> vClientsData) {

    stClientData newClient;
    cout << "Enter Account Number? ";
    cin >> newClient.accountNumber;
    while (isClientExists(newClient.accountNumber, vClientsData))
    {
        cout << "\nClient with [" << newClient.accountNumber << "] already exists, Enter another Account Number? ";
        cin >> newClient.accountNumber;

    }




    cout << "Enter Pin Code? ";
    cin >> newClient.pinCode;
    cout << "Enter Name? ";
    getline(cin >> ws, newClient.name);
    cout << "Enter Phone? ";
    cin >> newClient.phone;
    cout << "Enter Balance? ";
    cin >> newClient.balance;


    return newClient;



}

string convertRecordToLine(stClientData client, string delimeter) {

    string line;
    line += client.accountNumber + delimeter;
    line += client.pinCode + delimeter;
    line += client.name + delimeter;
    line += client.phone + delimeter;
    line += to_string(client.balance);


    return line;


}

string convertRecordOfUserStructToLine(stUserData user, string delimeter) {

    string line;
    line += user.userName + delimeter;
    line += user.password + delimeter;
    line += to_string(user.permission);


    return line;


}

void fillFileWithVectorData(string fileName, vector<stClientData> vClientsData) {

    fstream clientsFile;

    clientsFile.open(fileName, ios::out);
    if (clientsFile.is_open()) {

        string line;
        for (stClientData client : vClientsData) {

            if (client.markForDelete != 1) {

                line = convertRecordToLine(client, "#//#");
                clientsFile << line << endl;

            }


        }
        //refreshing the vector with the updated data after deletion
        vClientsData = loadFileToVectorOfRecords(fileName, "#//#");
        clientsFile.close();
    }


}

void fillFileWithUserStructVectorData(string fileName, vector<stUserData> vClientsData) {

    fstream clientsFile;

    clientsFile.open(fileName, ios::out);
    if (clientsFile.is_open()) {

        string line;
        for (stUserData client : vClientsData) {

            if (client.markForDelete != 1) {

                line = convertRecordOfUserStructToLine(client, "#//#");
                clientsFile << line << endl;

            }


        }
        //refreshing the vector with the updated data after deletion
        vClientsData = loadFileToVectorOfRecordsInUserStruct(fileName, "#//#");
        clientsFile.close();
    }


}

void addDataLineToFile(string fileName, string line) {
    fstream clientsFile;
    clientsFile.open(fileName, ios::app | ios::out);

    if (clientsFile.is_open()) {

        clientsFile << line << endl;

    }

    clientsFile.close();

}

void addNewClient(string fileName) {
    //I don't need to read all file records then push the 
    //new record and rewrite the file
    //only need to append the new record

    if (hasPermission(enMenueOptions::ADDNECLIENT)) {

        char addNewClient;
        do {
            system("cls");
            cout << "- - - - - - - - - - - - - - - - - - - - - - - \n";
            cout << "\t\t Add New Clients Screen\n";
            cout << "- - - - - - - - - - - - - - - - - - - - - - - \n";

            cout << "Adding New Client:\n\n";
            vector<stClientData> vClientsData = loadFileToVectorOfRecords(fileName, "#//#");
            stClientData newClient = readNewCard(vClientsData);


            addDataLineToFile(fileName, convertRecordToLine(newClient, "#//#"));

            cout << "\nClient Added Successfully, do you want to add more clients? Y/N? ";
            cin >> addNewClient;
        } while (tolower(addNewClient) == 'y');
    }
    else {
        printAccessDeniedScreen();
    }

}

string readAccountNumber() {
    string accountNumber;
    cout << "Plz enter the account Number? ";
    cin >> accountNumber;

    return accountNumber;

}

bool searchRecord(vector<stClientData> vClientsData, string accountNumberToSearch, stClientData& client) {
    for (stClientData vClient : vClientsData) {
        if (accountNumberToSearch == vClient.accountNumber) {
            client = vClient;
            return 1;
        }
    }
    return 0;
}

bool searchRecord(vector<stUserData> vUsersData, string accountNumberToSearch, stUserData& user) {
    for (stUserData vUser : vUsersData) {
        if (accountNumberToSearch == vUser.userName) {
            user = vUser;
            return 1;
        }
    }
    return 0;
}
void markDeletionClient(vector<stClientData>& vClientsData, string accountNumberToMark) {

    for (stClientData& client : vClientsData) {
        if (accountNumberToMark == client.accountNumber) {
            client.markForDelete = 1;
            break;
        }
    }


}

void markDeletionUser(vector<stUserData>& vUsersData, string userName) {

    for (stUserData& client : vUsersData) {
        if (userName == client.userName) {
            client.markForDelete = 1;
            break;
        }
    }


}

void printCard(stClientData client) {

    cout << "\nthe followint are the client details:";
    cout << "\n- - - - - - - - - - - - - - - - - - - - - - - ";
    cout << "\nAccount Number: " << client.accountNumber;
    cout << "\nPin Code : " << client.pinCode;
    cout << "\nName: " << client.name;
    cout << "\nPhone: " << client.phone;
    cout << "\nAccount Balance: " << client.balance;
    cout << "\n- - - - - - - - - - - - - - - - - - - - - - - ";


}
void printCard(stUserData client) {

    cout << "\nthe followint are the user details:";
    cout << "\n- - - - - - - - - - - - - - - - - - - - - - - ";
    cout << "\nUsername : " << client.userName;
    cout << "\nPassword : " << client.password;
    cout << "\nPermissions : " << client.permission;
    cout << "\n- - - - - - - - - - - - - - - - - - - - - - - \n";


}
void deleteClientData(string fileName) {
   
    if (hasPermission(enMenueOptions::DELETECLIENT)) {

        system("cls");
        cout << "- - - - - - - - - - - - - - - - - - - - - - - \n";
        cout << "\t\t Delete Clients Screen\n";
        cout << "- - - - - - - - - - - - - - - - - - - - - - - \n\n";

        vector<stClientData> vClientsData = loadFileToVectorOfRecords(fileName, "#//#");
        string accountNumber = readAccountNumber();
        stClientData deletionClient;
        if (searchRecord(vClientsData, accountNumber, deletionClient)) {
            printCard(deletionClient);
            char sureDelete;
            cout << "\nAre you sure you want delte this client? y/n ? ";
            cin >> sureDelete;
            if (tolower(sureDelete) == 'y') {
                markDeletionClient(vClientsData, accountNumber);
                //now can avoid the marked account;
                fillFileWithVectorData(fileName, vClientsData);

                cout << "Client Deleted Successfully.\n";
            }
        }
        else {

            cout << "Client with Account Number (" << accountNumber << ") is Not Found!\n";

        }
    }
    else {
        printAccessDeniedScreen();
    }

}

void deleteUserData(string fileName) {
    system("cls");
    cout << "- - - - - - - - - - - - - - - - - - - - - - - \n";
    cout << "\t\t Delete User Screen\n";
    cout << "- - - - - - - - - - - - - - - - - - - - - - - \n\n";

    vector<stUserData> vUsersData = loadFileToVectorOfRecordsInUserStruct(fileName, "#//#");
    string UserName = readUserName();

    if (UserName == "admin" || UserName=="Admin") {
        cout << "\nYou cannot Delete this User.\n";
        return;
    }

    stUserData deletionUser;
    if (searchRecord(vUsersData, UserName, deletionUser)) {
        printCard(deletionUser);
        char sureDelete;
        cout << "\nAre you sure you want delte this User? y/n ? ";
        cin >> sureDelete;
        if (tolower(sureDelete) == 'y') {
            markDeletionUser(vUsersData, UserName);
            //now can avoid the marked account;
            fillFileWithUserStructVectorData(fileName, vUsersData);

            cout << "Client Deleted Successfully.\n";
        }
    }
    else {

        cout << "Client with Username (" << UserName << ") is Not Found!\n";

    }


}

stClientData readUpdatedClientData(string accountNumberOfUpdatedClient) {
    stClientData client;
    client.accountNumber = accountNumberOfUpdatedClient;
    cout << "\nEnter Pin Code? ";
    cin >> client.pinCode;
    cout << "Enter Name? ";
    getline(cin >> ws, client.name);
    cout << "Enter Phone? ";
    cin >> client.phone;
    cout << "Enter Balance? ";
    cin >> client.balance;

    return client;





}

stUserData readUpdatedUserData(string usernameOfUpdatedAccount) {
    stUserData user;
    user.userName = usernameOfUpdatedAccount;
    user.password = readPassword();
    user.permission = readPermissions();

    return user;





}

void updateClientData(string fileName) {
  
    if (hasPermission(enMenueOptions::UPDATECLIENT)) {

        system("cls");
        cout << "- - - - - - - - - - - - - - - - - - - - - - - \n";
        cout << "\t\t Update Client Info Screen\n";
        cout << "- - - - - - - - - - - - - - - - - - - - - - - \n\n";

        vector<stClientData> vClientsData = loadFileToVectorOfRecords(fileName, "#//#");
        string accountNumber = readAccountNumber();
        stClientData updatedClient;
        char sure;

        if (searchRecord(vClientsData, accountNumber, updatedClient)) {

            printCard(updatedClient);
            cout << "\n\nAre you sure you want update this client? y/n ? ";
            cin >> sure;
            if (tolower(sure) == 'y') {
                for (stClientData& client : vClientsData) {
                    if (accountNumber == client.accountNumber) {
                        client = readUpdatedClientData(accountNumber);
                        break;
                    }
                }
            }

            fillFileWithVectorData(fileName, vClientsData);

            cout << "\n\nClient Updated Successfully.\n";
        }
        else {
            cout << "Client with Account Number (" << accountNumber << ") is Not Found!\n";

        }
    }
    else {
        printAccessDeniedScreen();
    }


}

void updateUserData(string fileName) {
    system("cls");
    cout << "- - - - - - - - - - - - - - - - - - - - - - - \n";
    cout << "\t\t Update User Info Screen\n";
    cout << "- - - - - - - - - - - - - - - - - - - - - - - \n\n";

    vector<stUserData> vUsersData = loadFileToVectorOfRecordsInUserStruct(fileName, "#//#");
    string userName = readUserName();
    stUserData updatedUser;
    char sure;

    if (searchRecord(vUsersData, userName, updatedUser)) {

        printCard(updatedUser);
        cout << "\n\nAre you sure you want update this client? y/n ? ";
        cin >> sure;
        if (tolower(sure) == 'y') {
            for (stUserData& user : vUsersData) {
                if (userName == user.userName) {
                    user = readUpdatedUserData(userName);
                    break;
                }
            }
        }

        fillFileWithUserStructVectorData(fileName, vUsersData);

        cout << "\n\nUser Updated Successfully.\n";
    }
    else {
        cout << "User with Account Number (" << userName << ") is Not Found!\n";

    }



}

void findClientData(string fileName) {
    if (hasPermission(enMenueOptions::FINDCLIENT)) {

        system("cls");
        cout << "- - - - - - - - - - - - - - - - - - - - - - - \n";
        cout << "\t\t find Client Screen\n";
        cout << "- - - - - - - - - - - - - - - - - - - - - - - \n\n";

        vector<stClientData> vClientsData = loadFileToVectorOfRecords(fileName, "#//#");
        string accountNumber = readAccountNumber();
        stClientData searchedClient;
        if (searchRecord(vClientsData, accountNumber, searchedClient)) {

            printCard(searchedClient);

        }
        else {
            cout << "Client with Account Number [" << accountNumber << "] is Not Found!\n";

        }
    }
    else {
        printAccessDeniedScreen();
    }

}

void findUserData(string fileName) {

    system("cls");
    cout << "- - - - - - - - - - - - - - - - - - - - - - - \n";
    cout << "\t\t find User Screen\n";
    cout << "- - - - - - - - - - - - - - - - - - - - - - - \n\n";

    vector<stUserData> vUsersData = loadFileToVectorOfRecordsInUserStruct(fileName, "#//#");
    string username = readUserName();
    stUserData searchedUser;
    if (searchRecord(vUsersData, username, searchedUser)) {

        printCard(searchedUser);

    }
    else {
        cout << "User with Username [" << username << "] is Not Found!\n";

    }

}

void showEndScreen() {

    cout << "- - - - - - - - - - - - - - - - - - - - - - - \n";
    cout << "\t\t Program Ends :-) \n";
    cout << "- - - - - - - - - - - - - - - - - - - - - - - \n\n";

}

void printTransactionMenue() {
    system("cls");
    cout << left;
    cout << "==================================================\n";
    cout << "\t\tTransactions Menue Screen\n";
    cout << "==================================================\n";
    cout << "\t[1] Deposit.\n";
    cout << "\t[2] Withdraw.\n";
    cout << "\t[3] TotalBalance.\n";
    cout << "\t[4] Main Menue.\n";
    cout << "==================================================\n";

}

double readMoneyAmount(string message) {
    cout << message << endl;
    double num;
    cin >> num;
    return num;
}
void makeDeposit(stClientData& account, double depositAmount) {


    account.balance += depositAmount;


}
bool checkValidationOfMoney(stClientData account, double withdrawAmount) {
    if (account.balance >= withdrawAmount)
        return 1;
    else
    {
        cout << "Amount Exceeds the balance, you can withdraw up to : " << account.balance << endl;
        return 0;

    }
}
void makeWithdraw(stClientData& account, double withdrawAmount) {

    account.balance -= withdrawAmount;
}
void depositMoney(string fileName) {

    system("cls");
    cout << "- - - - - - - - - - - - - - - - - - - - - - - \n";
    cout << "\t\t Deposit Screen\n";
    cout << "- - - - - - - - - - - - - - - - - - - - - - - \n";
    string accountNumber;

    char sure;

    vector<stClientData> vClientsData = loadFileToVectorOfRecords(fileName, "#//#");
    stClientData client;
    do
    {
        cout << "\n\nPlease enter Account Number? ";
        cin >> accountNumber;

    } while (!searchRecord(vClientsData, accountNumber, client));

    printCard(client);

    cout << "\n\nAre you sure you want perform this transaction? y/n ?";
    cin >> sure;
    if (tolower(sure) == 'y') {
        for (stClientData& account : vClientsData) {

            if (account.accountNumber == accountNumber) {
                double depositAmount = readMoneyAmount("\nPlease enter deposit amount? ");


                makeDeposit(account, depositAmount);

                fillFileWithVectorData(fileName, vClientsData);

                cout << "\nDone Successfully. New balance is " << account.balance;


                break;
            }
        }
    }




}

void withdrawMoney(string fileName) {
    system("cls");
    cout << "- - - - - - - - - - - - - - - - - - - - - - - \n";
    cout << "\t\t Withdraw Screen\n";
    cout << "- - - - - - - - - - - - - - - - - - - - - - - \n";
    string accountNumber;

    char sure;

    vector<stClientData> vClientsData = loadFileToVectorOfRecords(fileName, "#//#");
    stClientData client;
    do
    {
        cout << "\n\nPlease enter Account Number? ";
        cin >> accountNumber;

    } while (!searchRecord(vClientsData, accountNumber, client));

    printCard(client);

    cout << "\n\nAre you sure you want perform this transaction? y/n ?";
    cin >> sure;
    if (tolower(sure) == 'y') {
        for (stClientData& account : vClientsData) {

            double withdrawAmount;

            if (account.accountNumber == accountNumber) {

                do
                {
                    withdrawAmount = readMoneyAmount("\nPlease enter Withdraw amount? ");


                } while (!checkValidationOfMoney(account, withdrawAmount));


                makeWithdraw(account, withdrawAmount);
                fillFileWithVectorData(fileName, vClientsData);

                cout << "\nDone Successfully. New balance is " << account.balance;


                break;


            }
        }
    }



}

void printTotalBalancesHeader(vector<stClientData> vClientsData) {

    cout << "\t\t\t\tClient List (" << vClientsData.size() << ") Clients(s).\n";
    cout << "\n____________________________________________________________________________________";
    cout << "______________________________\n";
    cout << "| " << setw(25) << "Account Number  ";
    cout << "| " << setw(45) << "Client Name   ";
    cout << "| " << setw(30) << "balance  ";
    cout << "\n____________________________________________________________________________________";
    cout << "______________________________\n";




}

void displayOneClintTotalBalance(stClientData client) {



    cout << "| " << setw(25) << client.accountNumber;

    cout << "| " << setw(45) << client.name;

    cout << "| " << setw(30) << client.balance;
    cout << endl;
}



double countAllBalances(string fileName) {
    vector<stClientData> vClientsData = loadFileToVectorOfRecords(fileName, "#//#");
    double sumOfBalances = 0;
    for (const stClientData& client : vClientsData) {
        sumOfBalances += client.balance;
    }

    return sumOfBalances;
}

void totalBalances(string fileName) {
    vector<stClientData> vClientsData = loadFileToVectorOfRecords(fileName, "#//#");

    printTotalBalancesHeader(vClientsData);
    if (vClientsData.size() == 0) {
        cout << "\t\t\t\tNo Clients Available in the System!";
    }
    else
    {
        for (const stClientData& client : vClientsData) {

            displayOneClintTotalBalance(client);

        }
    }


    cout << "\n____________________________________________________________________________________";
    cout << "______________________________\n";

    cout << "\t\t\t\tTotal Balances = " << countAllBalances(fileName) << endl;

}

void goBacktoTransactionsMenue() {
    cout << "\n\nEnter any key to back to the transactions menu. ";

    system("pause>0");
    transactionsMoney();
}
enum class enTransactions {
    DEPOSIT = 1, WITHDRAW, TOTALBALANCE, MAINMENUE
};
void transactionsMoney() {

    if (hasPermission(enMenueOptions::TRANSACTIONS)) {


        printTransactionMenue();
        short option;
        cout << "Choose what do you want to do? [1 to 4]? ";
        cin >> option;
        switch (enTransactions(option))
        {
        case enTransactions::DEPOSIT:
            system("cls");
            depositMoney("zizo.txt");
            goBacktoTransactionsMenue();

            break;

        case enTransactions::WITHDRAW:

            system("cls");
            withdrawMoney("zizo.txt");
            goBacktoTransactionsMenue();

            break;

        case enTransactions::TOTALBALANCE:
            system("cls");
            totalBalances("zizo.txt");
            goBacktoTransactionsMenue();


            break;

        case enTransactions::MAINMENUE:
            runProgram();


            break;
        default:


            break;
        }
    }
    else {
        printAccessDeniedScreen();
    }
}


void performProgram() {

    short number;
    cout << "Choose what do you want to do? [1 to 8]? ";
    cin >> number;

    switch (enMenueOptions(number))
    {
    case enMenueOptions::LISTCLIENTS:
        system("cls");
        showClientList("zizo.txt");
        cout << "Enter any key to back to the start menu. ";

        system("pause>0");
        runProgram();

        break;
    case enMenueOptions::ADDNECLIENT:
        system("cls");
        addNewClient("zizo.txt");
        cout << "Enter any key to back to the start menu. ";

        system("pause>0");
        runProgram();
        break;
    case enMenueOptions::DELETECLIENT:
        system("cls");
        deleteClientData("zizo.txt");
        cout << "Enter any key to back to the start menu. ";
        system("pause>0");
        runProgram();
        break;
    case enMenueOptions::UPDATECLIENT:
        system("cls");
        updateClientData("zizo.txt");
        cout << "Enter any key to back to the start menu. ";
        system("pause>0");
        runProgram();
        break;
    case enMenueOptions::FINDCLIENT:
        system("cls");
        findClientData("zizo.txt");
        cout << "\nEnter any key to back to the start menu. ";
        system("pause>0");
        runProgram();
        break;
    case enMenueOptions::TRANSACTIONS:
        system("cls");
        transactionsMoney();
        cout << "Enter any key to back to the start menu. ";
        system("pause>0");
        runProgram();
        break;
    case enMenueOptions::MANAGEUSER:
        system("cls");
        manageUsers();
        cout << "Enter any key to back to the start menu. ";
        system("pause>0");
        runProgram();
        break;
    case enMenueOptions::LOGOUT:
        system("cls");
        login();
        break;

    default:
        cout << "\n\nYou Entered a wrong Input. :( \n\n";

        break;
    }



}

void runProgram() {
    system("cls");
    cout << left;
    cout << "==================================================\n";
    cout << "\t\tMain Menue Screen\n";
    cout << "==================================================\n";
    cout << "[1] Show Client List.\n";
    cout << "[2] Add New Client.\n";
    cout << "[3] Delete Client.\n";
    cout << "[4] Update Client Info.\n";
    cout << "[5] Find Cient.\n";
    cout << "[6] Transactions.\n";
    cout << "[7] Manage users.\n";
    cout << "[8] Logout.\n";
    cout << "==================================================\n";

    performProgram();

}

string readUserName() {
    cout << "Enter Username? ";
    string userName;
    cin >> userName;
    return userName;
}


string readPassword() {
    cout << "Enter password? ";
    string pass;
    cin >> pass;
    return pass;
}

bool isUserExists(string userName, string password,vector<stUserData> vUsersData) {

    for (const stUserData& user : vUsersData) {
        if ( user.userName==userName&&user.password==password) {
            return 1;
        }
    }
    return 0;

}

stUserData ConvertLineToRecordInUserStruct(string line, string delimeter) {
    vector<string> vSeperatedFileds = convertLineToTokens(line, delimeter);

    stUserData user;
    user.userName = vSeperatedFileds[0];
    user.password = vSeperatedFileds[1];
    user.permission =stoi(vSeperatedFileds[2]);
    


    return user;


}

vector<stUserData> loadFileToVectorOfRecordsInUserStruct(string fileName, string delimeter)
{
    vector<stUserData> vUsersData;
    fstream usersFile;

    usersFile.open(fileName, ios::in);
    if (usersFile.is_open()) {

        string line;
        stUserData user;

        while (getline(usersFile, line)) {

            user = ConvertLineToRecordInUserStruct(line, delimeter);
            vUsersData.push_back(user);
        }

        usersFile.close();

    }
    return vUsersData;
}
void printManageUsersList() {
    system("cls");
    cout << left;
    cout << "==================================================\n";
    cout << "\t\tManageUsers Menue Screen.\n";
    cout << "==================================================\n";
    cout << "[1] List Users.\n";
    cout << "[2] Add New User.\n";
    cout << "[3] Delete User.\n";
    cout << "[4] Update User.\n";
    cout << "[5] Find User.\n";
    cout << "[6] Main Menue.\n";
    cout << "==================================================\n";

}

enum class enManageUserMenue
{
    LISTUSERS=1,ADDNEWUSER,
    DELETEUSER,UPDATEUSER,
    FINDUSER,MAINMENUE
};
void printUsersListHeader(vector<stUserData> vUsersData) {

    cout << "\t\t\t\tUsers List (" << vUsersData.size() << ") Clients(s).\n";
    cout << "____________________________________________________________________________________";
    cout << "______________________________\n";
    cout << "| " << setw(20) << "User Name  ";
    cout << "| " << setw(15) << "Password  ";
    cout << "| " << setw(4) << "Permissions   ";
   

    cout << "\n____________________________________________________________________________________";
    cout << "______________________________\n";




}

void displayUserList(vector<stUserData> vUsersData) {

    for (stUserData user : vUsersData) {

        cout << "| " << setw(20) << user.userName;
        cout << "| " << setw(15) << user.password;
        cout << "| " << setw(40) << user.permission;
                                   
        cout << endl;

    }
    cout << "____________________________________________________________________________________";
    cout << "______________________________\n";



}

void showUsersList(string fileName) {

    vector<stUserData> vUsersData = loadFileToVectorOfRecordsInUserStruct(fileName, "#//#");

    printUsersListHeader(vUsersData);
   
    displayUserList(vUsersData);


}

void backToManageUserMenue() {
    cout << "Press any key to go back to manage users menue...";
    system("pause>0");
    manageUsers();
}

bool checkUserNameValidation(string userName, vector<stUserData> vUsersData) {
    
    

        for (const stUserData& user : vUsersData) {
            if (user.userName == userName ) {
                return 1;
            }
        }
        return 0;

    

}

int readPermissions() {
    char accept;
    int perm = -1;
    cout << "Do you want to give full access y/n? ";
    cin >> accept;

    if ('y' == tolower(accept)) {
        return perm;
    }
    else {

        short arrOptionValue[]{ 1,2,4,8,16,32,64 };
        cout << "\n\nDo you want to give access to : \n\n";

        cout << "Show Client List? y/n? ";
        cin >> accept;
        if ('y' == tolower(accept)) {
            perm = arrOptionValue[(int)enMenueOptions::LISTCLIENTS - 1];
        }

        cout << "Add New Client? y/n? ";
        cin >> accept;
        if ('y' == tolower(accept)) {
           
            perm += arrOptionValue[(int)enMenueOptions::ADDNECLIENT - 1];

        } 
        
        cout << "Delet Client? y/n? ";
        cin >> accept;
        if ('y' == tolower(accept)) {
            perm += arrOptionValue[(int)enMenueOptions::DELETECLIENT - 1];
        }
        
        cout << "Update Client? y/n? ";
        cin >> accept;
        if ('y' == tolower(accept)) {
            perm += arrOptionValue[(int)enMenueOptions::UPDATECLIENT - 1];
        }
        
        cout << "Find Client? y/n? ";
        cin >> accept;
        if ('y' == tolower(accept)) {
            perm += arrOptionValue[(int)enMenueOptions::FINDCLIENT - 1];
        }

        cout << "Transactions? y/n? ";
        cin >> accept;
        if ('y' == tolower(accept)) {
            perm += arrOptionValue[(int)enMenueOptions::TRANSACTIONS - 1];
        }

        cout << "Manage Users? y/n? ";
        cin >> accept;
        if ('y' == tolower(accept)) {
            perm += arrOptionValue[(int)enMenueOptions::MANAGEUSER - 1];
        }
        
    }

    return perm;

}

stUserData readNewUser(vector<stUserData> vUsersData) {

    stUserData newUser;
    cout << "Enter Username? ";
    cin >> newUser.userName;
    while (checkUserNameValidation(newUser.userName, vUsersData))
    {
        cout << "\nUser with [" << newUser.userName << "] already exists, Enter another Username ? ";
        cin >> newUser.userName;

    }




    cout << "Enter Password? ";
    cin >> newUser.password;
  
 
    newUser.permission=readPermissions();

    return newUser;



}

void addNewUser(string fileName) {
    //I don't need to read all file records then push the 
    //new record and rewrite the file
    //only need to append the new record
    char addNewUser;
    do {
        system("cls");
        cout << "- - - - - - - - - - - - - - - - - - - - - - - \n";
        cout << "\t\t Add New User Screen\n";
        cout << "- - - - - - - - - - - - - - - - - - - - - - - \n";

        cout << "Adding New User:\n\n";
        vector<stUserData> vUsersData = loadFileToVectorOfRecordsInUserStruct(fileName, "#//#");
        stUserData newUser = readNewUser(vUsersData);


        addDataLineToFile(fileName, convertRecordOfUserStructToLine(newUser, "#//#"));

        cout << "\nUser Added Successfully, do you want to add more Users? Y/N? ";
        cin >> addNewUser;
    } while (tolower(addNewUser) == 'y');


}



void manageUsers() {
   
    if (hasPermission(enMenueOptions::MANAGEUSER)) {

        printManageUsersList();
        cout << "Choose What do you want to do? [1 to 6]? ";
        short choose;
        cin >> choose;


        switch (enManageUserMenue(choose))
        {
        case enManageUserMenue::LISTUSERS:
            system("cls");
            showUsersList("user.txt");
            backToManageUserMenue();

            break;
        case enManageUserMenue::ADDNEWUSER:
            system("cls");
            addNewUser("user.txt");
            backToManageUserMenue();
            break;
        case enManageUserMenue::DELETEUSER:
            system("cls");
            deleteUserData("user.txt");
            backToManageUserMenue();
            break;
        case enManageUserMenue::UPDATEUSER:
            system("cls");
            updateUserData("user.txt");
            backToManageUserMenue();

            break;
        case enManageUserMenue::FINDUSER:
            system("cls");
            findUserData("user.txt");
            backToManageUserMenue();

            break;
        case enManageUserMenue::MAINMENUE:
            system("cls");
            runProgram();
            break;
        default:
            break;
        }
    }
    else {
        printAccessDeniedScreen();
    }

}

int loadTheUserPermission(string fileName,string username) {

    vector<stUserData> vUsersData = loadFileToVectorOfRecordsInUserStruct(fileName, "#//#");
    for (const stUserData &user : vUsersData)
    {
        if (username == user.userName) {
            return user.permission;
        }
    }



}
void login() {

    system("cls");
    cout << "- - - - - - - - - - - - - - - - - - - - - - - \n";
    cout << "\t\t Login Screen\n";
    cout << "- - - - - - - - - - - - - - - - - - - - - - - \n";

    string userName=readUserName();
    string password=readPassword();


    while (!isUserExists(userName, password, loadFileToVectorOfRecordsInUserStruct("user.txt", "#//#"))) {
        
        cout << "Invalid Username/Password!\n";
       
        userName = readUserName();
        password = readPassword();


    }

    theUserPermission = loadTheUserPermission("user.txt", userName);

    runProgram();
  
}

int main()
{

    login();

}

