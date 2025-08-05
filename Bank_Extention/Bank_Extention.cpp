// #45  read bank client data.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include<fstream>
#include<iomanip>
#include <iostream>
#include<string>
#include<vector>
using namespace std;
string Mfile = "myfile.txt";
string sprator = "#//#";
void Menu();
void TransactionMenu();
enum enMenuOptions { enPrintData = 1, enAddClient = 2, enDeletClient = 3, enUpdateClientData = 4, enFindClient = 5, deposit = 6, enEndProgram = 7 };
enum enTransactonOptions { enDeposit = 1, enWitDraw = 2, enClientTotalBalances = 3, enMainMenu = 4 };

struct stinfo {
    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double  AccountBalance;
    bool MarkToDelet = false;
};

int ReadMenuOption(int from, int to)
{
    int Number;
    do
    {
        cin >> Number;

    } while (Number < from || Number > to);
    return Number;
}

vector <string> splitString(string message, string deli)
{
    int  pos = 0;

    string sword;
    vector <string> vec;
    while ((pos = message.find(deli)) != message.npos)
    {

        sword = message.substr(0, pos);
        if (sword != "")
        {
            vec.push_back(sword);
        }

        message.erase(0, pos + deli.length());
    }

    if (message != "") {
        vec.push_back(message);
    }

    return vec;
}

stinfo ConvertLineToRecord(string Line)
{
    stinfo client;
    vector <string> vec = splitString(Line, sprator);
    if (vec.size() == 5) {
        client.AccountNumber = vec[0];
        client.PinCode = vec[1];
        client.Name = vec[2];
        client.Phone = vec[3];
        client.AccountBalance = stod(vec[4]);
    }
    return client;
}

string ConvertRecordToLine(stinfo Client)
{
    string Line = Client.AccountNumber + sprator;
    Line += Client.PinCode + sprator;
    Line += Client.Name + sprator;
    Line += Client.Phone + sprator;
    Line += to_string(Client.AccountBalance);
    return Line;
}

vector <stinfo> LoadDataFromFileToVector(string FileName)
{
    vector <stinfo> Vclient;
    fstream Myfile;
    Myfile.open(FileName, ios::in);//read mood
    if (Myfile.is_open())
    {
        string Line;
        stinfo sClient;
        while (getline(Myfile, Line))
        {
            sClient = ConvertLineToRecord(Line);
            Vclient.push_back(sClient);
        }
        Myfile.close();

    }
    return Vclient;
}

// for Printing ; 

void PrintClientRecord(stinfo Client)
{
    cout << "| " << setw(15) << left << Client.AccountNumber;
    cout << "| " << setw(15) << left << Client.PinCode;
    cout << "| " << setw(40) << left << Client.Name;
    cout << "| " << setw(12) << left << Client.Phone;
    cout << "| " << setw(12) << left << Client.AccountBalance;

}

void PrintAllFileData(vector <stinfo> Vclient)
{
    cout << " \t========================================== < Client List > =================================================\n";
    cout << " \t============================< structure For  " << Vclient.size() << "  Client(S) >\t\t\t===================\n";

    cout << "| " << setw(10) << left << " AccountNumber ";
    cout << "| " << setw(15) << left << " PinCode ";
    cout << "| " << setw(40) << left << " Name ";
    cout << "| " << setw(12) << left << " Phone ";
    cout << "| " << setw(12) << left << " AccountBalance ";
    cout << "\n ====================================================================================================================\n";
    for (stinfo Client : Vclient) {
        PrintClientRecord(Client);
        cout << endl;
    }

}

void PrintClientCard(stinfo Client)
{
    cout << "Account Number : " << setw(15) << left << Client.AccountNumber << endl;
    cout << "Pin Code : " << setw(15) << left << Client.PinCode << endl;
    cout << "Name : " << setw(40) << left << Client.Name << endl;
    cout << "Phone : " << setw(12) << left << Client.Phone << endl;
    cout << "Account Balance : " << setw(12) << left << Client.AccountBalance << endl;
}
// for adding new client;

stinfo ReadClientInfo(stinfo& Clientinfo, vector <stinfo> Vclient)
{
    cout << "Plz : Enter Account Number :";

    getline(cin >> ws, Clientinfo.AccountNumber);
    for (stinfo X : Vclient)
    {
        while (X.AccountNumber == Clientinfo.AccountNumber)
        {
            cout << " This Account Is Already Exsit :\n Plz Enter Another Account Number\n";
            getline(cin >> ws, Clientinfo.AccountNumber);
        }

    }
    cout << "\nPlz : Enter PinCode :";
    getline(cin, Clientinfo.PinCode);
    cout << "\nPlz : Enter Name :";
    getline(cin, Clientinfo.Name);
    cout << "Plz : Enter Phone Number :";
    getline(cin, Clientinfo.Phone);
    cout << "Plz : Enter Account Balance :";
    cin >> Clientinfo.AccountBalance;
    return Clientinfo;
}

void AddClientToFile(string fileName, string Line)
{
    ofstream file;
    file.open(fileName, ios::app);

    if (file.is_open())
    {
        file << Line << endl;
        file.close();
    }
}

void AddNewClient(vector <stinfo>& Vclient)
{

    stinfo ClientInfo;
    Vclient = LoadDataFromFileToVector(Mfile);
    ReadClientInfo(ClientInfo, Vclient);
    AddClientToFile(Mfile, ConvertRecordToLine(ClientInfo));


}

void AddClients(vector <stinfo>& Vclient)
{

    char Y;
    do {

        AddNewClient(Vclient);
        cout << " You Add client successfully : Do you want to add New client ? press [y]\n";

        cin >> Y;
        system("cls");
    } while (toupper(Y) == 'Y');
}

string ReadAccountNumber()
{
    string accountnumber;
    cout << " Plz Enter The Account Number You Are Looking For : \n";
    cin >> accountnumber;
    return accountnumber;
}

//for deleting clients;

vector <stinfo> SaveClientToFile(string filename, vector <stinfo>& Vclient)
{
    fstream Myfile;
    Myfile.open(filename, ios::out);//rewrite the file;
    string DataLine;
    if (Myfile.is_open())
    {
        for (stinfo C : Vclient)
        {
            if (C.MarkToDelet == false)
            {
                DataLine = ConvertRecordToLine(C);
                Myfile << DataLine << endl;

            }
        }
        Myfile.close();
    }
    return Vclient;
}

bool FindClientByAccountNumber(stinfo& client, string accountnumber)
{
    vector <stinfo> Vclient = LoadDataFromFileToVector(Mfile);

    for (stinfo X : Vclient)
    {
        if (X.AccountNumber == accountnumber)
        {
            client = X;
            return true;
        }

    }
    return false;


}

bool MarkClientForDelet(string accountnumber, vector <stinfo >& Vclient)
{
    for (stinfo& c : Vclient)
    {
        if (c.AccountNumber == accountnumber) {
            c.MarkToDelet = true;
            return true;
        }

    }
    return false;
}

bool DeletClient(string accountnumber, vector <stinfo>& Vclient)
{
    fstream Myfile;
    char x;
    stinfo  Client;
    Myfile.open(Mfile, ios::in || ios::out);
    if (FindClientByAccountNumber(Client, accountnumber))
    {
        PrintClientCard(Client);
        cout << "\n\n are you sure you want to delet this client ? [y] or [n] \n";
        cin >> x;
        if (toupper(x) == 'Y')
        {
            MarkClientForDelet(accountnumber, Vclient);
            SaveClientToFile(Mfile, Vclient);

            cout << " accout deleted successfully \n";

        }


        return true;
    }
    else
    {
        cout << " account not found\n";
        return false;
    }
}

// updating clients data;
stinfo RereadClientData(string accountnumber)
{
    stinfo Clientinfo;

    Clientinfo.AccountNumber = accountnumber;
    cout << "\nPlz : Enter PinCode :\n";
    cin >> Clientinfo.PinCode;

    cout << "\nPlz : Enter Name :\n";
    getline(cin >> ws, Clientinfo.Name);
    cout << "Plz : Enter Phone Number :\n";
    getline(cin, Clientinfo.Phone);
    cout << "Plz : Enter Account Balance :\n";
    cin >> Clientinfo.AccountBalance;
    return Clientinfo;
}

bool UpdateClientData(string accountnumber, vector <stinfo >& Vclient)
{
    char Answer = 'n';
    stinfo client;
    if (FindClientByAccountNumber(client, accountnumber))
    {
        PrintClientCard(client);
        cout << " \n\nDo you want to change client record y/n ? \n";
        cin >> Answer;
        if (toupper(Answer) == 'Y')
        {


            for (stinfo& C : Vclient)
            {
                if (C.AccountNumber == accountnumber)
                {
                    C = RereadClientData(accountnumber);
                    break;
                }

            }
            SaveClientToFile(Mfile, Vclient);
            cout << " CLient data changed successfully :\n";

        }
        return true;
    }
    else
        cout << " account is not exist : \n";
    return false;
}

bool FindClient(string accountnumber)
{
    char Answer = 'n';
    stinfo client;
    if (FindClientByAccountNumber(client, accountnumber))
    {
        PrintClientCard(client);
        return true;
    }
    else
        cout << " This Account Is Not Exist \n";
    return false;
}

void EndProgramMenu()
{
    system("cls");
    cout << " \n================================================================\n";
    cout << " \n================================================================\n";
    cout << "                 Program Ends Screen                                \n";
    cout << " \n================================================================\n";
    cout << " \n================================================================\n";

}

//Main menu list;
void GoBackToMainMenu()
{
    cout << "\n\nPress any key to go back to the main menu...";
    system("pause>0"); // A cleaner way to pause
    Menu();
}

void DeletClientMenu()
{
    vector <stinfo > Vclient = LoadDataFromFileToVector(Mfile);
    cout << " \n================================================================\n";
    cout << " \n================================================================\n";
    cout << "                    Delete Client Screen                               \n";
    cout << " \n================================================================\n";
    cout << " \n================================================================\n";
    string AccountNumber = ReadAccountNumber();
    DeletClient(AccountNumber, Vclient);

}

void UpdateClientMenu()
{
    cout << " \n================================================================\n";
    cout << " \n================================================================\n";
    cout << "                    Update Client Screen                               \n";
    cout << " \n================================================================\n";
    cout << " \n================================================================\n";
    vector <stinfo> Vclient = LoadDataFromFileToVector(Mfile);
    string acountnumber = ReadAccountNumber();

    UpdateClientData(acountnumber, Vclient);


}

void FindClientMenu()
{
    system("cls");
    cout << " \n================================================================\n";
    cout << " \n================================================================\n";
    cout << "                    Find Client Screen                               \n";
    cout << " \n================================================================\n";
    cout << " \n================================================================\n";
    string accountnumber = ReadAccountNumber();
    FindClient(accountnumber);

}

void PrintClientDataMenu()
{
    vector <stinfo> Vclient = LoadDataFromFileToVector(Mfile);
    PrintAllFileData(Vclient);
}

void AddClientMenu()
{
    vector <stinfo> Vclient = LoadDataFromFileToVector(Mfile);
    cout << " \n================================================================\n";
    cout << " \n================================================================\n";
    cout << "                    Add Client Screen                               \n";
    cout << " \n================================================================\n";
    cout << " \n================================================================\n";
    AddClients(Vclient);
}

//Transaction Menu List:

//bool Deposit(string AccountNumber, vector <stinfo> &Vclient)
//{
//
//    stinfo Client;
//    char Answer;
//
//    if (FindClientByAccountNumber(Client, AccountNumber))
//    {
//        PrintClientCard(Client);
//        cout << " Are You Sure Do You Want To Make A Deposite ? : y/n";
//        cin >> Answer;
//        if (Answer == 'y' || Answer == 'Y')
//        {
//            cout << " Please Enter The Amount You Want To Deposite \n";
//            float number;
//            cin >> number;
//            for (stinfo& C : Vclient)
//                if (C.AccountNumber == AccountNumber)
//                {
//                    C.AccountBalance += number;
//                    cout << "The Account Balance After Deposit Is :" << C.AccountBalance << endl;
//                    break;
//                }
//            SaveClientToFile(Mfile, Vclient);
//            return true;
//        }
//        
//    }
//    else {
//        cout << " account not found\n";
//        return false;
//    }
//}

bool Deposit(string AccountNumber, int Amount, vector <stinfo >& Vclient)
{

    stinfo Client;
    char Answer;

    cout << " Are You Sure Do You Want To Make This Transaction ? : y/n";
    cin >> Answer;
    if (Answer == 'y' || Answer == 'Y')
    {
        for (stinfo& C : Vclient)
            if (C.AccountNumber == AccountNumber)
            {
                C.AccountBalance += Amount;
                cout << "The Account Balance After Transacton Is :" << C.AccountBalance << endl;
                SaveClientToFile(Mfile, Vclient);
                return true;
            }
    }
    return false;
}

void PrintClientRecordTransaction(stinfo Client)
{
    cout << "| " << setw(15) << left << Client.AccountNumber;

    cout << "| " << setw(40) << left << Client.Name;

    cout << "| " << setw(12) << left << Client.AccountBalance;

}

void PrintAllFileDataTransaction(vector <stinfo> Vclient)
{
    cout << " \t========================================== < Client List > =================================================\n";
    cout << " \t============================< structure For  " << Vclient.size() << "  Client(S) >\t\t\t===================\n";
    cout << "| " << setw(10) << left << " AccountNumber ";
    cout << "| " << setw(40) << left << " Name ";
    cout << "| " << setw(12) << left << " AccountBalance ";


    cout << "\n ====================================================================================================================\n";

    double TotalBalances = 0;
    for (stinfo Client : Vclient) {
        PrintClientRecordTransaction(Client);
        cout << endl;
        TotalBalances += Client.AccountBalance;
    }
    cout << " The Total Balances Is : " << TotalBalances << endl;
}


void Depositmenu()
{

    vector <stinfo> Vclient = LoadDataFromFileToVector(Mfile);
    cout << " \n================================================================\n";
    cout << " \n================================================================\n";
    cout << "                    Deposite  Screen                               \n";
    cout << " \n================================================================\n";
    cout << " \n================================================================\n";
    string accountnumber = ReadAccountNumber();
    stinfo Client;
    while (!FindClientByAccountNumber(Client, accountnumber))
    {
        cout << " The Account Number You Entered Is Not Available [" << accountnumber << "] \n Plz Try Again \n";
        accountnumber = ReadAccountNumber();
    }
    PrintClientCard(Client);
    cout << " Plz Enter The Amount Of Money You Want To Depoist \n";
    double number;
    cin >> number;


    Deposit(accountnumber, number, Vclient);
}

void WithDrawMenu()
{

    vector <stinfo> Vclient = LoadDataFromFileToVector(Mfile);
    cout << " \n================================================================\n";
    cout << " \n================================================================\n";
    cout << "                    WithDraw Screen                               \n";
    cout << " \n================================================================\n";
    cout << " \n================================================================\n";

    string accountnumber = ReadAccountNumber();
    stinfo Client;

    while (!FindClientByAccountNumber(Client, accountnumber))
    {
        cout << " The Account Number You Entered Is Not Available [" << accountnumber << "] \n Plz Try Again \n";
        accountnumber = ReadAccountNumber();
    }


    PrintClientCard(Client);
    cout << " Plz Enter The Amount Of Money You Want To WitDraw \n";
    double number;
    cin >> number;
    while (number > Client.AccountBalance)
    {
        cout << " The Number You Entered Is Over Your Account Balance : \n Plz Try Again :";
        cin >> number;


    }

    Deposit(accountnumber, number * -1, Vclient);



}

void PrintDataTransactionMenu()
{
    vector <stinfo> Vclient = LoadDataFromFileToVector(Mfile);
    cout << " \n================================================================\n";
    cout << " \n================================================================\n";
    cout << "                Show Balances Screen                               \n";
    cout << " \n================================================================\n";
    cout << " \n================================================================\n";
    PrintAllFileDataTransaction(Vclient);
}

void GoBackToTransactonMenu()
{

    cout << "\n\nPress any key to go back to the Transaction menu...";
    system("pause>0"); // A cleaner way to pause
    system("cls");
    TransactionMenu();
}

void TransactionProject(enTransactonOptions Option)
{
    switch (Option)
    {
    case enTransactonOptions::enDeposit:
        system("cls");
        Depositmenu();
        GoBackToTransactonMenu();
        break;
    case enTransactonOptions::enWitDraw:
        system("cls");
        WithDrawMenu();
        GoBackToTransactonMenu();
        break;
    case enTransactonOptions::enClientTotalBalances:
        system("cls");
        PrintDataTransactionMenu();
        GoBackToTransactonMenu();
        break;
    case enTransactonOptions::enMainMenu:
        system("cls");
        Menu();
        break;

    }
}

void TransactionMenu()
{
    system("cls");
    cout << " \n================================================================\n";
    cout << " \n================================================================\n";
    cout << " \t [1] Deposit \t\t\n";
    cout << " \t [2] WitDrow \t\t\n";
    cout << " \t [3] Total Balances \t\t\n";
    cout << " \t [4] Main Menu \t\t\n";
    cout << " \n================================================================\n";
    cout << " \n================================================================\n";

    TransactionProject(enTransactonOptions(ReadMenuOption(1, 4)));


}

//project:
void Project(enMenuOptions MainMenueOption)
{

    switch (MainMenueOption)
    {
    case enMenuOptions::enPrintData:
        system("cls");
        PrintClientDataMenu();
        GoBackToMainMenu();
        break;
    case enMenuOptions::enAddClient:
        system("cls");
        AddClientMenu();
        GoBackToMainMenu();
        break;
    case enMenuOptions::enDeletClient:
        system("cls");
        DeletClientMenu();
        GoBackToMainMenu();
        break;
    case enMenuOptions::enUpdateClientData:
        system("cls");
        UpdateClientMenu();
        GoBackToMainMenu();
        break;
    case enMenuOptions::enFindClient:
        system("cls");
        FindClientMenu();
        GoBackToMainMenu();
        break;
    case enMenuOptions::deposit:
        system("cls");
        TransactionMenu();
        /*GoBackToMainMenu();*/
        break;
    case enMenuOptions::enEndProgram:
        EndProgramMenu();
        break;
    }
}

void Menu()
{
    system("cls");
    cout << "\n =====================================================================\n";
    cout << "                    Program Main Menu                                   \n";
    cout << "\n =====================================================================\n";
    cout << "          [1] Show Client List   \n";
    cout << "          [2] Add New Client     \n";
    cout << "          [3] Delet Client       \n";
    cout << "          [4] Update Client Info \n";
    cout << "          [5] Find Client        \n";
    cout << "          [6] Transaction        \n";
    cout << "          [7] Exsit              \n";
    cout << "\n =====================================================================";
    cout << "\n =====================================================================";
    cout << "\n Choose From [1] To [7] : \n";
    int number = ReadMenuOption(1, 7);
    Project(enMenuOptions(number));
}

int main()
{

    Menu();
    system("Pause>0");
}
