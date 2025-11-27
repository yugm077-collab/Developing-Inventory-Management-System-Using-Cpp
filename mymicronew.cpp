#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>

using namespace std;

// Global Variable ---------------------------------------
string productName;
string productID;
string productQuantity;
string productPrice;
string line;
string user_enter_name;
string prq;
bool isFound = false;
int flag = 0;


// ================login/signup===================
void ls()
{
    cout << "1. signup\n";
    cout << "2. login\n";
}

bool login()
{
    string user_enter_password;
    string username, password;
    cout << "Enter the Username: ";
    cin >> user_enter_name;
    cout << "Enter the Password: ";
    cin >> user_enter_password;
    if (user_enter_name == "yug" && user_enter_password == "7587")
    {
        flag = 1;
        return true;
    }
    else
    {
        ifstream file("client.csv");
        while (getline(file, line))
        {
            stringstream ss(line);
            getline(ss, username, ',');
            getline(ss, password, ',');

            if (user_enter_name == username)
            {
                isFound = true;
                break;
            }
            else
            {
                isFound = false;
            }
        }

        file.close();

        if (user_enter_password == password)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
}
void signup()
{
    string username, password, dob;
    cout << "enter username :";
    cin >> username;
    cout << "enter password :";
    cin >> password;
    ofstream file("client.csv", ios::app);
    file << username << ',' << password  << endl;
    file.close();
    cout << "You are successfully sign up" << endl;
}

// =====================show menu=================
void showmenuA()
{
    cout << "1. list products\n";
    cout << "2. Add new Product\n";
    cout << "3. edit Product details\n";
    cout << "4. view orders\n";
    cout << "5. mark product as delivered\n";
    cout << "6. exit\n";
    cout << "Enter your choice : ";
}
void showmenu()
{
    cout << "1. items List\n";
    cout << "2. place order\n";
    cout << "3. veiw my orders\n";
    cout << "4. edit the quantity of the ordered product\n";
    cout << "5. search product \n";
    cout << "6. exit\n";
    cout << "Enter your choice : ";
}
//=====================fuctions======================
void addproduct()
{
    cout << "Enter New Product Details :\n";

    cout << "ID: ";
    getline(cin, productID);
    cout << "Product Name: ";
    getline(cin, productName);
    cout << "Price: ";
    getline(cin, productPrice);
    cout << "Quantity: ";
    getline(cin, productQuantity);
    ofstream file("product.csv", ios::app);
    file << productID << "," << productName << "," << productPrice << "," << productQuantity << "\n";
    file.close();

    cout << "Product is successfully Added\n";
}

//--------------------------------------------------------
void showProduct()
{
    cout << "All Product Details\n";
    ifstream file("product.csv");
    while (getline(file, line))
    {
        stringstream ss(line);
        getline(ss, productID, ',');
        getline(ss, productName, ',');
        getline(ss, productPrice, ',');
        getline(ss, productQuantity, ',');
        cout << "ID: " << productID << "\t \t" << "Name: " << productName << "\t \t" << "Price: " << productPrice << "\t \t" << "Quantity: " << productQuantity << "\n";
    }
    cout << "-------------------This is the end----------------------\n";
}

//--------------------------------------------------------
void editproduct()
{
    string editID;
    cout << "Enter Product ID to edit: ";
    getline(cin, editID);

    vector<string> lines;
    ifstream file("product.csv");
    bool found = false;

    while (getline(file, line))
    {
        stringstream ss(line);
        getline(ss, productID, ',');
        getline(ss, productName, ',');
        getline(ss, productPrice, ',');
        getline(ss, productQuantity, ',');

        if (productID == editID)
        {
            found = true;
            cout << "Editing Product: " << productName << endl;
            cout << "Enter new Name: ";
            getline(cin, productName);
            cout << "Enter new Price: ";
            getline(cin, productPrice);
            cout << "Enter new Quantity: ";
            getline(cin, productQuantity);

            line = productID + "," + productName + "," + productPrice + "," + productQuantity;
        }
        lines.push_back(line);
    }
    file.close();

    ofstream outfile("product.csv");
    for (string &l : lines)
        outfile << l << endl;
    outfile.close();

    if (found)
        cout << "Product updated successfully!\n";
    else
        cout << "Product ID not found.\n";

}

//--------------------------------------------------------
void vieworders()
{
    string status;
    string username;
     cout << "All Orders:\n";
    ifstream file("orders.csv");
    while (getline(file, line))
    {
        stringstream ss(line);
        getline(ss, productID, ',');
        getline(ss, productName, ',');
        getline(ss, username, ',');
        getline(ss, productQuantity, ',');
        getline(ss,status,',');
        cout << "OrderID: " << productID << "\tName: " << productName << "\tbuyer: " << username << "\tQuantity: " << productQuantity <<"\tStatus :"<<status<< endl;
    }
    file.close();

}

//--------------------------------------------------------
void delivered()
{
    string username;
      string orderID;
    cout << "Enter Order ID to mark delivered: ";
    getline(cin, orderID);

    vector<string> lines;
    ifstream file("orders.csv");
    bool found = false;

    while (getline(file, line))
    {
        stringstream ss(line);
        getline(ss, productID, ',');
        getline(ss, productName, ',');
        getline(ss, username, ',');
        getline(ss, productQuantity, ',');

        if (productID == orderID)
        {
            found = true;
            line += ",Delivered";
        }
        lines.push_back(line);
    }
    file.close();

    ofstream outfile("orders.csv");
    for (string &l : lines)
        outfile << l << endl;
    outfile.close();

    if (found)
        cout << "Order marked as Delivered!\n";
    else
        cout << "Order ID not found.\n";

}

//--------------------------------------------------------
void placeorder()
{
    string user_enter_ID,username;
    bool is = false;
    int ut;
    showProduct();
    cout<<"Enter product ID : ";
    cin>>user_enter_ID;
    cout<<"Enter Quantity :";
    cin>>prq;
    ifstream file("product.csv");
    while(getline(file,line)){
        stringstream ss(line);
        getline(ss,productID,',');
        getline(ss,productName,',');
        getline(ss,username,',');
        getline(ss,productQuantity,',');
        if(user_enter_ID==productID){
            ofstream yash("orders.csv",ios::app);
            yash <<productID<<","<<productName<<","<<user_enter_name<<","<<prq<<"\n";
            yash.close();
            is = true;
            break;
        }
        else{
            is = false;
        }

    }

    if(is = false){
        cout<<"Product not in the inventory\n"<<"if want to try again press 1 :";
        cin>>ut;
        if (ut==1);
        {
            placeorder();
        }
    }
    file.close();
    
}

//--------------------------------------------------------
void view_my_order()
{
    string username;
    ifstream file("orders.csv");
    while(getline(file,line)){
        stringstream ss(line);
        getline(ss,productID,',');
        getline(ss,productName,',');
        getline(ss,username,',');
        getline(ss,prq,',');
        if(username==user_enter_name){
            cout<<"Product ID :"<<productID<<" ,"<<"Product Name :"<<productName<<","<<"Quantity Ordered :"<<prq<<"\n";
        }
    }
    file.close();
}

//--------------------------------------------------------
vector<string> split(const string& line) {
    vector<string> result;
    
    stringstream ss(line);
    string item;

    while (getline(ss, item, ',')) {
        
        result.push_back(item);
    }
    return result;
}

int editquantity()
{
     string filename = "orders.csv";
    vector<vector<string>> table;  // stores all rows

    // -------------------------------
    // 1. READ THE WHOLE FILE INTO MEMORY
    // -------------------------------
    ifstream fin(filename);
    if (!fin.is_open()) {
        cout << "Error opening file!\n";
        return 0;
    }

    string line;
    while (getline(fin, line)) {
        table.push_back(split(line));   // each line becomes vector<string>
    }
    fin.close();



    view_my_order();
    int user_choice=1;
    string user_row,value;

    cout<<"Enter the product Id: ";
    cin>>user_row;

    // -------------------------------
    // 2. MODIFY ANY ROW / COLUMN YOU WANT
    // -------------------------------
    for (auto &row : table) {

            if(row[0]==user_row){
                cout<<"Enter the quantity: ";
                cin>>value;
                row[3] = value;
            }
        }


    // -------------------------------
    // 3. WRITE EVERYTHING BACK TO THE FILE
    // -------------------------------
    ofstream fout(filename);
    for (auto &row : table) {
        for (int i = 0; i < row.size(); i++) {
            fout << row[i];
            if (i + 1 < row.size()) fout << ",";
        }
        fout << "\n";
    }
    fout.close();

    cout << "List is updated successfully\n";
}
//--------------------------------------------------------
void searchproduct()
{
     int repeat=1;
    string search_porduct;
    cout<<"Enter any detials of the product: \n";
    getline(cin,search_porduct);

    ifstream file("product.csv");
    while (getline(file,line))
    {
        stringstream ss(line);
        getline(ss,productID,',');
        getline(ss,productName,',');
        getline(ss,productPrice,',');
        getline(ss,productQuantity,',');

        if(search_porduct == productName || search_porduct == productID){
        cout<<"ID: "<<productID<<"\t \t"<<"Name: "<<productName<<"\t \t"<<"Price:"<<productPrice<<"\t \t"<<"Quantity: "<<productQuantity<<"\n";
        isFound=true;
        break;
        }
    }

    if(isFound){
        cout<<"This Item is in the inventory\n";
    }
    else{
        cout<<"Their is no Item\n";
    }
}



//======================main=========================
int main()
{
    int choice, user_roll;
    ls();
    cin >> user_roll;
    if (user_roll == 1)
    {
        signup();
        cout << "\nenter details for login: \n";
        if (!login())
        {
            cout << "Invalid Username or password";
            return 0;
        }
          else
        {
            do
            {
                showmenu();
                cin >> choice;
                cin.ignore();
                switch (choice)
                {
                case 1:
                    showProduct();
                    break;

                case 2:
                    placeorder();
                    break;

                case 3:
                    view_my_order();
                    break;

                case 4:
                    editquantity();
                    break;

                case 5:
                    searchproduct();
                    break;

                case 6:
                    cout << "thanks for shopping , Visit again!";
                    break;

                default:
                    cout << "Invalid input";
                    break;
                }
            } while (choice != 6);
        }
    }
    else if (user_roll == 2)
    {
        if (!login())
        {
            cout << "Invalid Username or password";
            return 0;
        }
        else if ( flag == 1)
        {
            do
            {
                showmenuA();
                cin >> choice;
                cin.ignore();
                switch (choice)
                {
                case 1:
                    showProduct();
                    break;

                case 2:
                    addproduct();
                    break;

                case 3:
                    editproduct();
                    break;

                case 4:
                    vieworders();
                    break;

                case 5:
                    delivered();
                    break;

                case 6:
                    cout << "Thanks for your Time";
                    break;
                default:
                    cout << "invalid Input";
                    break;
                }
            } while (choice != 6);
        }
        else
        {
            do
            {
                showmenu();
                cin >> choice;
                cin.ignore();
                switch (choice)
                {
                case 1:
                    showProduct();
                    break;

                case 2:
                    placeorder();
                    break;

                case 3:
                    view_my_order();
                    break;

                case 4:
                    editquantity();
                    break;

                case 5:
                    searchproduct();
                    break;

                case 6:
                    cout << "thanks for shopping , Visit again!";
                    break;

                default:
                    cout << "Invalid input";
                    break;
                }
            } while (choice != 6);
        }
    }
    else
    {
        cout << "Invalid choice";
        return 0;
    }

    return 0;
}