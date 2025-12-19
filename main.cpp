#include <iostream>
#include <fstream>
#include <sstream>
// #include <windows.h>
using namespace std;

class Bill
{

private:
    string item;
    int rate, quantity;

public:
    Bill()
    {
        item = "";
        rate = 0;
        quantity = 0;
    }

    void setValues(string item, int rate, int quantity)
    {
        this->item = item;
        this->rate = rate;
        this->quantity = quantity;
    }

    string getItem()
    {
        return item;
    }

    int getRate()
    {
        return rate;
    }

    int getQuantity()
    {
        return quantity;
    }
};

void addItem(Bill b)
{
    bool close = false;
    while (!close)
    {
        int choice;
        cout << "\t1.Add." << endl;
        cout << "\t2.Close." << endl;
        cout << "\tEnter Choice: " << endl;
        cin >> choice;

        if (choice == 1)
        {
            system("clear");
            string Item;
            cout << "Enter item name: ";
            cin >> Item;
            int Rate;
            cout << "Enter the rate: ";
            cin >> Rate;
            int Quantity;
            cout << "Enter the quantity: ";
            cin >> Quantity;

            b.setValues(Item, Rate, Quantity);

            ofstream out("bill.txt", ios::app);
            if (!out)
                cout << "\tError: File not opened\n";
            else
            {
                out << "\t" << b.getItem() << " : " << b.getRate() << " : " << b.getQuantity() << endl
                    << endl;
            }
            out.close();
            cout << "Item added successfully" << endl;
        }
        else if (choice == 2)
        {
            system("clear");
            close = true;
            cout << "\tBack to Main Menu!" << endl;
        }
        else
        {
            close = true;
            cout << "\tTry again , wrong key pressed" << endl;
        }
    }
}

void printBill()
{
    system("clear");
    bool close = false;
    int count = 0;
    while (!close)
    {
        int choice;
        cout << "\t1.Add Bill." << endl;
        cout << "\t2.Close Bill." << endl;
        cout << "\tEnter choice: " << endl;
        cin >> choice;

        if (choice == 1)
        {
            string item;
            int quant;
            cout << "\tEnter item: ";
            cin >> item;
            cout << "\tEnter quantity: ";
            cin >> quant;

            ifstream in("bill.txt");
            ofstream out("bill Temp.txt");
            string line;
            bool found;

            while (getline(in, line))
            {

                stringstream ss;
                ss << line;

                string itemName;
                int itemRate, itemQuantity;

                char delimiter;
                ss >> itemName >> delimiter >> itemRate >> delimiter >> itemQuantity;

                if (item == itemName)
                {
                    found = true;
                    if (quant <= itemQuantity)
                    {
                        int amount = itemRate * quant;
                        cout << "\t Item | Rate | Quantity | Amount " << endl;
                        cout << "\t" << item << "\t" << itemRate << "\t" << quant << "\t" << amount << endl;

                        int newQuant = itemQuantity - quant;
                        itemQuantity = newQuant;
                        count += amount;

                        out << "\t" << itemName << " : " << itemRate << " : " << itemQuantity << endl
                            << endl;
                    }
                    else
                    {
                        cout << "\tSorry , these many quantity not available" << endl;
                    }
                }
                else
                {
                    out << line << endl;
                }
            }

            if (!found)
            {
                cout << "\t Item not found" << endl;
                system("clear");
            }

            out.close();
            in.close();
            remove("bill.txt");
            rename("bill Temp.txt", "bill.txt");
        }
        else if (choice == 2)
        {
            close = true;
            cout << "\t Counting total bill" << endl;
        }
    }

    // system("clear");

    cout << endl
         << endl;
    cout << "\t Total Bill ------------------------------------------> " << count << endl;
    cout << "\t Thanks for Shopping " << endl;
}

int main()
{

    Bill b;

    bool exit = false;
    while (!exit)
    {
        system("clear");
        int val;

        cout << "\tWelcome To Super Market Billing System" << endl;
        cout << "\t**************************************" << endl;
        cout << "\t\t1.Add Item: " << endl;
        cout << "\t\t2.Print Bill: " << endl;
        cout << "\t\t3.Exit: " << endl;
        cout << "\t\tEnter Choice: ";

        cin >> val;

        if (val == 1)
        {
            addItem(b);
        }
        else if (val == 3){
            exit = true;
            system("clear");
            cout << "\tGood Luck" << endl;
        }
        else if (val == 2)
        {
            printBill();
        }
        else
        {
            exit = true;
            cout << "\tYou have entered a wrong keyword , try again";
        }
    }

    return 0;
}
