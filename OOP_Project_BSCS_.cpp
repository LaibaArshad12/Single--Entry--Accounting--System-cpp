#include <iostream>
#include <string>
#include <fstream>
using namespace std;

const int MAX = 100;

class ui{
	private:
		int a;
	public:
		void borders (){
			cout<<" ";
		for(int p=0;p<32;p++){	
			cout<<"--";
		}
		cout<<" ";
		cout<<endl;
		cout<<"|";
		for(int p=0;p<32;p++){	
			cout<<"==";	
		}
		cout<<"|";
		for(int j=0;j<40;j++){	
			cout<<"\n||";
			for(int o=0;o<31;o++){
				cout<<"  ";
			}
			cout<<"||";
		}
		cout<<endl;
		cout<<"|";
		for(int k=0;k<32;k++){	
			cout<<"==";	
		}
		cout<<"|";
		cout<<endl;
		cout<<"|";
		for(int r=0;r<32;r++){
				cout<<"__";
			}
			cout<<"|";
		cout<<"\x1b[35A\r";
		}
	
	
};

class Account: public ui
{
protected:
    string parentCode[MAX];
    string accountCode[MAX];
    string accountTitle[MAX];
    string accountType[MAX];
    double openingBalance[MAX];
    int accCount =0;

public:
    virtual void showMenu()
    {
        cout << "\tAccount Menu\n";
    }

    void loadAccounts()
    {
        ifstream fin("accounts.txt");

        while(fin >> parentCode[accCount]
                  >> accountCode[accCount]
                  >> accountTitle[accCount]
                  >> accountType[accCount]
                  >> openingBalance[accCount])
        {
            accCount++;
        }

        fin.close();
    }

    void saveAccountToFile(int index)
    {
        ofstream fout("accounts.txt", ios::app);

        fout << parentCode[index] << " "
             << accountCode[index] << " "
             << accountTitle[index] << " "
             << accountType[index] << " "
             << openingBalance[index] << endl;

        fout.close();
    }

    void addAccount()
    {   system("cls");
        ui::borders();
        
        cout << "\tParent Account Code: ";
        cin >> parentCode[accCount];

        cout << "\tAccount Code: ";
        cin >> accountCode[accCount];
        cin.ignore();
        cout << "\tAccount Title: ";
        getline(cin, accountTitle[accCount]);

        cout << "\tAccount Type (Assets/Liability/Income/Expense):\n\t\t ";
        cin >> accountType[accCount];

        cout << "\tOpening Balance: ";
        cin >> openingBalance[accCount];

        saveAccountToFile(accCount);
        system("cls");
        ui::borders();
        accCount++;
        cout<<"\t";
        cout << "\tAccount Added Successfully!\n";
        cout<<"\n\n\n\t";
    }

    int searchAccount(string code)
    {
        for(int i=0;i<accCount;i++)
        {
            if(accountCode[i] == code)
                return i;
        }
        return -1;
    }
};

class Journal : public Account
{
protected:
    string voucherNo[MAX];
    string voucherType[MAX];
    string transDate[MAX];
    string jAccountCode[MAX];
    double amount[MAX];
    int jCount = 0;

public:
    void loadJournal()
    {
        ifstream fin("journal.txt");

        while(fin >> voucherNo[jCount]
                  >> voucherType[jCount]
                  >> transDate[jCount]
                  >> jAccountCode[jCount]
                  >> amount[jCount])
        {
            jCount++;
        }

        fin.close();
    }

    void saveJournalToFile(int index)
    {
        ofstream fout("journal.txt", ios::app);

        fout << voucherNo[index] << " "
             << voucherType[index] << " "
             << transDate[index] << " "
             << jAccountCode[index] << " "
             << amount[index] << endl;

        fout.close();
    }

    void showMenu() override
    {
        cout << "\tJournal Entry Menu\n";
    }

    void addJournal()
    {   system("cls");
        ui::borders(); 
        cout << "\tVoucher No: ";
        cin >> voucherNo[jCount];

        cout << "\tVoucher Type: ";
        cin >> voucherType[jCount];

        cout << "\tTransaction Date (dd-mm-yyyy): ";
        cin >> transDate[jCount];

        cout << "\tEnter Account Code: ";
        cin >> jAccountCode[jCount];

        int index = searchAccount(jAccountCode[jCount]);
        
        if(index == -1)
        {   system("cls");
            ui::borders();
            cout << "\tAccount Not Found! Please Add Account First.\n\t";
            return;
        }
        
        cout << "\tAmount: ";
        cin >> amount[jCount];

        saveJournalToFile(jCount);
        system("cls");
        ui::borders();
        jCount++;
        cout << "\tJournal Entry Added!\n";
    }
};

class Reports : public Journal
{
public:
    void showMenu() override
    {
        cout << "\tReports Menu\n";
    }

    void ledgerReport()
    {
    	system("cls");
        ui::borders();
        string fromDate, toDate;
        cout << "\tFrom Date: ";
        cin >> fromDate;
        cout << "\tTo Date: ";
        cin >> toDate;
        system("cls");
        ui::borders();
        cout << "\tLedger Report\n";
        cout<<"\n";
        for(int i=0;i<jCount;i++)
        {
            if(transDate[i] >= fromDate && transDate[i] <= toDate)
            {   
                cout << "\tVoucher: " << voucherNo[i]
                     << "\tAccount: " << jAccountCode[i]
                     << "\tAmount: " << amount[i] << endl;
            }
        }
    }

    void trialBalance()
    {   system("cls");
        ui::borders();
        string fromDate, toDate;
        cout << "\tFrom Date: ";
        cin >> fromDate;
        cout << "\tTo Date: ";
        cin >> toDate;
        system("cls");
        ui::borders();
        cout<<"\x1b[35A\r\n\n\n\n\t\t\t\t\t\t\t\t\t-Trial Balance-\n";
        
        cout<<"\t";
        for(int i=0;i<accCount;i++)
        {   
		   cout<<"\t\t\t\t\t\t\t\t";
            double total = openingBalance[i];

            for(int j=0;j<jCount;j++)
            {
                if(jAccountCode[j] == accountCode[i] &&
                   transDate[j] >= fromDate &&
                   transDate[j] <= toDate)
                {
                    total += amount[j];
                }
            }
             cout<<"|";
            cout << accountCode[i] << ","
                 << accountTitle[i] << ","
                 << total <<"|";
                 cout<<"\n\t";
                 
        }
        cout << "\x1b[35A\r";
        
    }

    void incomeStatement()
    {
        double income = 0;
        double expense = 0;
        
        system("cls");
        ui::borders();
        
        for(int i=0;i<accCount;i++)
        {
            if(accountType[i] == "Income")
                income += openingBalance[i];

            if(accountType[i] == "Expense")
                expense += openingBalance[i];
        }
        
        cout << "\n\tIncome Statement\n";
        cout << "\tTotal Income: " << income << endl;
        cout << "\tTotal Expense: " << expense << endl;
        cout << "\tProfit/Loss: " << income - expense << endl;
    }

    void balanceSheet()
    {
        double assets = 0;
        double liability = 0;
        system("cls");
        ui::borders();
        for(int i=0;i<accCount;i++)
        {
            if(accountType[i] == "Assets")
                assets += openingBalance[i];

            if(accountType[i] == "Liability")
                liability += openingBalance[i];
        }
        system("cls");
        ui::borders();
        cout << "\n\tBalance Sheet\n";
        cout << "\tTotal Assets: " << assets << endl;
        cout << "\tTotal Liability: " << liability << endl;
    }
};

int main()
{
    Reports obj;
    ui ob;
    
    ob.borders();

    obj.loadAccounts();
    obj.loadJournal();

    int choice;

    do
    {
        cout << "\n\n\n\n\n\n\n\t1.Add Account\n\t2.Add Journal Entry\n\t3.Ledger\n\t4.Trial Balance\n\t5.Income Statement\n\t6.Balance Sheet\n\t7.Exit\n";
        
        cout<<"\n\n\n\n\n\n\n\n\x1b[1A\r\t------------------------\n";
	    cout<<"\n\t------------------------";
	    cout<<"\n\x1b[2A\r\t Enter Choice: ";
        cin >> choice;
        if(choice==7)
        {
        	cout<<"\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n";
		}
		

        switch(choice)
        {
            case 1: obj.addAccount(); break;
            case 2: obj.addJournal(); break;
            case 3: obj.ledgerReport(); break;
            case 4: obj.trialBalance(); break;
            case 5: obj.incomeStatement(); break;
            case 6: obj.balanceSheet(); break;
        }

    } while(choice != 7);
	

    return 0;
}
