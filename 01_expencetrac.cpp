#include <iostream>
#include <vector>
#include <fstream>
#include <string>
using namespace std;

class Expenses
{
public:
    string catogry;
    float Amount;
    string Note;

    void input()
    {
        cin.ignore();
        cout << "Enter Catogry : " << endl;
        getline(cin, catogry);
        cout << "Enter Your Expense : " << endl;
        cin >> Amount;
        cin.ignore();
        cout << "Enter Note : " << endl;
        getline(cin, Note);
    }
    void display()
    {
        cout << "| Catogry : " << catogry << "| Expense : " << Amount
             << "| Note : " << Note << endl;
    }
};

vector<Expenses> expense;
void savedata()
{
    ofstream file("expense.txt");
    for (int i = 0; i < expense.size(); i++)
    {
        Expenses x = expense[i];
        file << expense[i].catogry << endl;
        file << expense[i].Amount << endl;
        file << expense[i].Note << endl;
    }
    file.close();
}

void loaddata()
{
    ifstream file("expense.txt");
    if (!file)
    {
        return;
    }
    Expenses x;
    while (file >> x.catogry)
    {
        file.ignore();
        getline(file, x.catogry);
        file >> x.Amount;
        file.ignore();
        getline(file, x.Note);
        expense.push_back(x);
        file.ignore();
    }
    file.close();
}

void addexpense()
{

    Expenses x;
    x.input();
    expense.push_back(x);
    savedata();
    cout << "\n---------Expense Add Sucessfully -------\n";
}
void showall()
{
    Expenses x;

    if (expense.empty())
    {
        cout << "\n-----No Expenses Found ---\n ";
        return;
    }
    for (int i = 0; i < expense.size(); i++)
    {
        cout << "\n-------All Expense ------\n";
        expense[i].display();
    }
}
void showtotal()
{
    long total = 0;

    for (int i = 0; i < expense.size(); i++)
    {

        total += expense[i].Amount;
    }
    cout << "All Expense :  " << total;
}
void showEpenCatg()
{
    Expenses x;
    string catg;
    getline(cin, catg);
    long cattotal = 0;
    for (int i = 0; i < expense.size(); i++)
    {
        if (x.catogry == catg)
        {
            expense[i].display();
            cattotal += expense[i].Amount;
        }
    }
    cout << "|| Total of Catogry Amount :  " << cattotal;
}

void showHigestExpen()
{
    if (expense.empty())
    {
        return;
    }
    long hiExp = 0;
    for (int i = 0; i < expense.size(); i++)
    {
        int index = 0;
        if (index < expense[i].Amount)
        {
            index = i;
            hiExp = index;
        }
    }
    expense[hiExp].display();
}

int main()
{
    loaddata();

    int choice;

    while (true)
    {

        cout << "\n--------------------Expenses Tracker --------------------\n";
        cout << "1.Add Expenses\n";
        cout << "2.View All Expenses\n";
        cout << "3.View Total Expenses Catogry\n";
        cout << "4.View Expense By Catogray \n";
        cout << "5.Show Higest Expense\n";
        cout << "6. Exit\n";
        cin >> choice;
        switch (choice)
        {
        case 1:
            addexpense();
            break;
        case 2:
            showall();
            break;
        case 3:
            showtotal();
            break;
        case 4:
            showEpenCatg();
            break;
        case 5:
            showHigestExpen();
            break;
        case 6:
            cout << "Exiting............";
            return 0;

        default:
            cout << "---Invalide Choice ----";
            return 0;
        }
    }
}