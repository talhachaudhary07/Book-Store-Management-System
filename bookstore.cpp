#include <iostream>
#include <fstream>
#include <string>
#include <chrono>
#include <thread>

using namespace std;

const int maxusers = 100;

//prototypes
int loading();
int pause_screen();
void print_header(const string &title);

int loadusers(string usernames[], string passwords[], string roles[]);
int saveusers(string usernames[], string passwords[], string roles[], int usercount);

int checkuser(string name, string pass, string &outrole,
              string usernames[], string passwords[], string roles[], int usercount);

int signupuser(string usernames[], string passwords[], string roles[], int &usercount);
int createadmin(string usernames[], string passwords[], string roles[], int &usercount);
int removeadmin(string usernames[], string passwords[], string roles[], int &usercount);

int addbook();
int viewbooks();
int sellbook();
int returnbook();
int removebook();

int superadminmenu(string usernames[], string passwords[], string roles[], int &usercount);
int adminmenu(string usernames[], string passwords[], string roles[], int &usercount);
int usermenu();

//main
int main()
{
    string usernames[maxusers];
    string passwords[maxusers];
    string roles[maxusers];
    int usercount = 0;

    // load existing users
    usercount = loadusers(usernames, passwords, roles);

    // if file missing/empty create default superadmin
    if (usercount == 0)
    {
        usernames[0] = "superadmin";
        passwords[0] = "12345";
        roles[0] = "superadmin";
        usercount = 1;

        saveusers(usernames, passwords, roles, usercount);

        cout << "\033[32mdefault superadmin created (superadmin / 12345)\033[0m\n";
        pause_screen();
    }

    while (true)
    {
        system("clear");
        loading();
        system("clear");

        print_header("\tBOOKSTORE MANAGEMENT SYSTEM");

        // main menu
        cout << "1. \033[32msign up (user)\033[0m\n";
        cout << "2. \033[32msign in\033[0m\n";
        cout << "3. \033[31mexit\033[0m\n";
        cout << "\033[34mchoice: \033[0m";

        string ch;
        cin >> ch;

        if (ch == "1")
        {
            signupuser(usernames, passwords, roles, usercount);
        }
        else if (ch == "2")
        {
            string name, pass, role;
            cout << "\033[34musername: \033[0m";
            cin >> name;

            cout << "\033[34mpassword: \033[0m";
            cin >> pass;

            if (checkuser(name, pass, role, usernames, passwords, roles, usercount))
            {
                if (role == "superadmin") superadminmenu(usernames, passwords, roles, usercount);
                else if (role == "admin") adminmenu(usernames, passwords, roles, usercount);
                else usermenu();
            }
            else
            {
                cout << "\033[31minvalid login\033[0m\n";
                pause_screen();
            }
        }
        else if (ch == "3")
        {
            cout << "\033[33mexiting\033[0m";
            for (int i = 0; i < 3; i++)
            {
                cout << ".";
                cout.flush();
                this_thread::sleep_for(chrono::milliseconds(250));
            }
            cout << "\n";
            break;
        }
        else
        {
            cout << "\033[31mwrong option\033[0m\n";
           pause_screen();
        }
    }

    return 0;
}

//functions 

int loadusers(string usernames[], string passwords[], string roles[])
{
    fstream file;
    file.open("users.txt", ios::in);

    int count = 0;

    if (!file) return 0;

    while (count < maxusers && (file >> usernames[count] >> passwords[count] >> roles[count]))
    {
        count++;
    }

    file.close();
    return count;
}

int saveusers(string usernames[], string passwords[], string roles[], int usercount) //function to save new users
{
    fstream file;
    file.open("users.txt", ios::out);

    for (int i = 0; i < usercount; i++)
    {
        file << usernames[i] << " " << passwords[i] << " " << roles[i] << "\n";
    }

    file.close();
    return 0;
}

// function for header UI

int loading()
{
    cout << "\033[33mloading";
    for (int i = 0; i < 3; i++)
    {
        cout << ".\033[0m";
        cout.flush();
        this_thread::sleep_for(chrono::milliseconds(250));
    }
    return 0;
}

int pause_screen()
{
    cout << "\n\033[35mPress Enter to Continue...\033[0m";

    //to ignore buffer
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();

    return 0;
}

void print_header(const string &title)
{
    const string border(40, '=');
    cout << "\n\033[36m" << border << "\033[0m\n";
    cout << "\033[36m  " << title << "\033[0m\n";
    cout << "\033[36m" << border << "\033[0m\n\n";
}

//user check

int checkuser(string name, string pass, string &outrole,
              string usernames[], string passwords[], string roles[], int usercount)
{
    for (int i = 0; i < usercount; i++)
    {
        if (usernames[i] == name && passwords[i] == pass)
        {
            outrole = roles[i];
            return 1;
        }
    }
    return 0;
}

int signupuser(string usernames[], string passwords[], string roles[], int &usercount)
{
    system("clear");
    loading();
    system("clear");
    print_header("\t\tSIGN UP");

    if (usercount >= maxusers)
    {
        cout << "\033[31muser limit reached\033[0m\n";
        pause_screen();
        return 0;
    }

    // we used cin >> in the menu now we are switching to getline so to clear buffer we use this
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string name, pass;

    // username
    while (true)
    {
        cout << "\033[34menter username (no spaces, min 6 chars): \033[0m";
        getline(cin, name);

        if (name.empty())
        {
            cout << "\033[31musername cannot be empty\033[0m\n";
            continue;
        }
        if (name.find(' ') != string::npos)
        {
            cout << "\033[31mno spaces allowed in username\033[0m\n";
            continue;
        }
        if (name.length() < 6)
        {
            cout << "\033[31musername must be at least 6 characters\033[0m\n";
            continue;
        }

        // duplicate check
        bool exists = false;
        for (int i = 0; i < usercount; i++)
        {
            if (usernames[i] == name)
            {
                exists = true;
                break;
            }
        }

        if (exists)
        {
            cout << "\033[31musername already exists\033[0m\n";
            continue;
        }

        break;
    }

    // password
    while (true)
    {
        cout << "\033[34menter password (no spaces, 1 digit, 1 letter, max 6): \033[0m";
        getline(cin, pass);

        if (pass.empty())
        {
            cout << "\033[31mpassword cannot be empty\033[0m\n";
            continue;
        }
        if (pass.find(' ') != string::npos)
        {
            cout << "\033[31mno spaces allowed in password\033[0m\n";
            continue;
        }
        if (pass.length() > 6)
        {
            cout << "\033[31mpassword should be max 6 characters\033[0m\n";
            continue;
        }

        bool has_digit = false;
        bool has_alpha = false;

        for (char c : pass)
        {
            if (isdigit((unsigned char)c)) has_digit = true;
            if (isalpha((unsigned char)c)) has_alpha = true;
        }

        if (!has_digit || !has_alpha)
        {
            cout << "\033[31mpassword must contain at least 1 letter and 1 digit\033[0m\n";
            continue;
        }

        break;
    }

    usernames[usercount] = name;
    passwords[usercount] = pass;
    roles[usercount] = "user";
    usercount++;

    saveusers(usernames, passwords, roles, usercount);

    cout << "\033[32msignup successful\033[0m\n";
    pause_screen();
    return 0;
}

int createadmin(string usernames[], string passwords[], string roles[], int &usercount)
{
    system("clear");
    loading();
    system("clear");
    print_header("\t""  ""CREATE ADMIN");

    if (usercount >= maxusers)
    {
        cout << "\033[31muser limit reached\033[0m\n";
        pause_screen();
        return 0;
    }

    // menu used cin so to clear buffer
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string name, pass;

    // username
    while (true)
    {
        cout << "\033[34menter admin username (no spaces, min 6 chars): \033[0m";
        getline(cin, name);

        if (name.empty())
        {
            cout << "\033[31musername cannot be empty\033[0m\n";
            continue;
        }
        if (name.find(' ') != string::npos)
        {
            cout << "\033[31mno spaces allowed in username\033[0m\n";
            continue;
        }
        if (name.length() < 6)
        {
            cout << "\033[31musername must be at least 6 characters\033[0m\n";
            continue;
        }

        bool exists = false;
        for (int i = 0; i < usercount; i++)
        {
            if (usernames[i] == name)
            {
                exists = true;
                break;
            }
        }

        if (exists)
        {
            cout << "\033[31musername already exists\033[0m\n";
            continue;
        }

        break;
    }

    // password
    while (true)
    {
        cout << "\033[34menter admin password (no spaces, 1 digit, 1 letter, max 6): \033[0m";
        getline(cin, pass);

        if (pass.empty())
        {
            cout << "\033[31mpassword cannot be empty\033[0m\n";
            continue;
        }
        if (pass.find(' ') != string::npos)
        {
            cout << "\033[31mno spaces allowed in password\033[0m\n";
            continue;
        }
        if (pass.length() > 6)
        {
            cout << "\033[31mpassword should be max 6 characters\033[0m\n";
            continue;
        }

        bool has_digit = false;
        bool has_alpha = false;

        for (char c : pass)
        {
            if (isdigit((unsigned char)c)) has_digit = true;
            if (isalpha((unsigned char)c)) has_alpha = true;
        }

        if (!has_digit || !has_alpha)
        {
            cout << "\033[31mpassword must contain at least 1 letter and 1 digit\033[0m\n";
            continue;
        }

        break;
    }

    usernames[usercount] = name;
    passwords[usercount] = pass;
    roles[usercount] = "admin";
    usercount++;

    saveusers(usernames, passwords, roles, usercount);

    cout << "\033[32madmin created\033[0m\n";
    pause_screen();
    return 0;
}

int removeadmin(string usernames[], string passwords[], string roles[], int &usercount)
{
    system("clear");
    loading();
    system("clear");
    print_header("\t""      ""REMOVE ADMIN");

    // clear buffer
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string name, pass;

    while (true)
    {
        cout << "\033[34menter admin username: \033[0m";
        getline(cin, name);

        if (name.empty())
        {
            cout << "\033[31musername cannot be empty\033[0m\n";
            continue;
        }
        if (name.find(' ') != string::npos)
        {
            cout << "\033[31mno spaces allowed\033[0m\n";
            continue;
        }
        break;
    }

    while (true)
    {
        cout << "\033[34menter admin password: \033[0m";
        getline(cin, pass);

        if (pass.empty())
        {
            cout << "\033[31mpassword cannot be empty\033[0m\n";
            continue;
        }
        if (pass.find(' ') != string::npos)
        {
            cout << "\033[31mno spaces allowed\033[0m\n";
            continue;
        }
        break;
    }

    int index = -1;

    for (int i = 0; i < usercount; i++)
    {
        if (usernames[i] == name && passwords[i] == pass && roles[i] == "admin")
        {
            index = i;
            break;
        }
    }

    if (index == -1)
    {
        cout << "\033[31madmin not found\033[0m\n";
        pause_screen();
        return 0;
    }

    // shift left to delete
    for (int i = index; i < usercount - 1; i++)
    {
        usernames[i] = usernames[i + 1];
        passwords[i] = passwords[i + 1];
        roles[i] = roles[i + 1];
    }

    usercount--;

    saveusers(usernames, passwords, roles, usercount);

    cout << "\033[32madmin removed\033[0m\n";
    pause_screen();
    return 0;
}

//add book

int addbook()
{
    system("clear");
    loading();
    system("clear");
    print_header("\t\tADD BOOK");

    int id, qty;
    float price;
    string title, author;

    // id
    while (true)
    {
        cout << "\033[34mbook id: \033[0m";
        cin >> id;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\033[31minvalid id (numbers only)\033[0m\n";
            continue;
        }
        if (id <= 0)
        {
            cout << "\033[31mid must be > 0\033[0m\n";
            continue;
        }
        break;
    }

    // switch to getline after cin >>
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    // title
    while (true)
    {
        cout << "\033[34mtitle (no spaces): \033[0m";
        getline(cin, title);

        if (title.empty())
        {
            cout << "\033[31mtitle cannot be empty\033[0m\n";
            continue;
        }
        if (title.find(' ') != string::npos)
        {
            cout << "\033[31mno spaces allowed in title\033[0m\n";
            continue;
        }
        break;
    }

    // author
    while (true)
    {
        cout << "\033[34mauthor (no spaces): \033[0m";
        getline(cin, author);

        if (author.empty())
        {
            cout << "\033[31mauthor cannot be empty\033[0m\n";
            continue;
        }
        if (author.find(' ') != string::npos)
        {
            cout << "\033[31mno spaces allowed in author\033[0m\n";
            continue;
        }
        break;
    }

    // price
    while (true)
    {
        cout << "\033[34mprice: \033[0m";
        cin >> price;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\033[31minvalid price (numbers only)\033[0m\n";
            continue;
        }
        if (price < 0)
        {
            cout << "\033[31mprice cannot be negative\033[0m\n";
            continue;
        }
        break;
    }

    // quantity
    while (true)
    {
        cout << "\033[34mquantity: \033[0m";
        cin >> qty;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\033[31minvalid quantity (numbers only)\033[0m\n";
            continue;
        }
        if (qty < 0)
        {
            cout << "\033[31mquantity cannot be negative\033[0m\n";
            continue;
        }
        break;
    }

    fstream file;
    file.open("books.txt", ios::app);
    file << id << " " << title << " " << author << " " << price << " " << qty << "\n";
    file.close();

    cout << "\033[32mbook added\033[0m\n";
    pause_screen();
    return 0;
}

int viewbooks()
{
    system("clear");
    loading();
    system("clear");
    print_header("\t\tVIEW BOOKS");

    fstream file;
    file.open("books.txt", ios::in);

    if (!file)
    {
        cout << "\033[31mbooks file not found\033[0m\n";
        pause_screen();
        return 0;
    }

    int id, qty;
    float price;
    string title, author;

    cout << "\033[36mid   title   author   price   qty\033[0m\n";
    cout << "\033[36m---------------------------------\033[0m\n";

    bool any = false;

    while (file >> id >> title >> author >> price >> qty)
    {
        any = true;
        cout << "\033[32m" << id << "\033[0m  "
             << "\033[34m" << title << "\033[0m  "
             << "\033[34m" << author << "\033[0m  "
             << "\033[33m" << price << "\033[0m  "
             << "\033[33m" << qty << "\033[0m\n";
    }

    file.close();

    if (!any)
    {
        cout << "\033[33mno books found\033[0m\n";
    }

    pause_screen();
    return 0;
}

int sellbook()
{
    system("clear");
    loading();
    system("clear");
    print_header("\t\tSELL BOOK");

    string title_wanted;
    int need;

    while (true)
    {
        cout << "\033[34menter book title (no spaces): \033[0m";
        cin >> title_wanted;

        if (title_wanted.empty())
        {
            cout << "\033[31mtitle cannot be empty\033[0m\n";
            continue;
        }
        if (title_wanted.find(' ') != string::npos)
        {
            cout << "\033[31mno spaces allowed\033[0m\n";
            continue;
        }
        break;
    }

    while (true)
    {
        cout << "\033[34menter quantity to buy: \033[0m";
        cin >> need;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\033[31minvalid quantity (numbers only)\033[0m\n";
            continue;
        }
        if (need <= 0)
        {
            cout << "\033[31mquantity must be > 0\033[0m\n";
            continue;
        }
        break;
    }

    fstream file, temp;
    file.open("books.txt", ios::in);
    temp.open("temp.txt", ios::out);

    if (!file)
    {
        cout << "\033[31mbooks file not found\033[0m\n";
        temp.close();
        pause_screen();
        return 0;
    }

    int id, qty;
    float price;
    string title, author;
    bool found = false;
    bool sold = false;

    while (file >> id >> title >> author >> price >> qty)
    {
        if (title == title_wanted)
        {
            found = true;

            if (need <= qty)
            {
                cout << "\033[32mtotal price = " << (need * price) << "\033[0m\n";
                qty -= need;
                sold = true;
            }
            else
            {
                cout << "\033[31mnot enough stock\033[0m\n";
            }
        }

        temp << id << " " << title << " " << author << " " << price << " " << qty << "\n";
    }

    file.close();
    temp.close();

    remove("books.txt");
    rename("temp.txt", "books.txt");

    if (!found)
        cout << "\033[31mbook not found\033[0m\n";
    else if (sold)
        cout << "\033[32mbook sold\033[0m\n";

    pause_screen();
    return 0;
}

int returnbook()
{
    system("clear");
    loading();
    system("clear");
    print_header("\t""      ""RETURN BOOK");

    string title_wanted;
    int back;

    while (true)
    {
        cout << "\033[34menter book title (no spaces): \033[0m";
        cin >> title_wanted;

        if (title_wanted.empty())
        {
            cout << "\033[31mtitle cannot be empty\033[0m\n";
            continue;
        }
        if (title_wanted.find(' ') != string::npos)
        {
            cout << "\033[31mno spaces allowed\033[0m\n";
            continue;
        }
        break;
    }

    while (true)
    {
        cout << "\033[34menter quantity to return: \033[0m";
        cin >> back;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\033[31minvalid quantity (numbers only)\033[0m\n";
            continue;
        }
        if (back <= 0)
        {
            cout << "\033[31mquantity must be > 0\033[0m\n";
            continue;
        }
        break;
    }

    fstream file, temp;
    file.open("books.txt", ios::in);
    temp.open("temp.txt", ios::out);

    if (!file)
    {
        cout << "\033[31mbooks file not found\033[0m\n";
        temp.close();
        pause_screen();
        return 0;
    }

    int id, qty;
    float price;
    string title, author;
    bool found = false;

    while (file >> id >> title >> author >> price >> qty)
    {
        if (title == title_wanted)
        {
            found = true;
            qty += back;
        }

        temp << id << " " << title << " " << author << " " << price << " " << qty << "\n";
    }

    file.close();
    temp.close();

    remove("books.txt");
    rename("temp.txt", "books.txt");

    if (found)
        cout << "\033[32mbook returned\033[0m\n";
    else
        cout << "\033[31mbook not found\033[0m\n";

    pause_screen();
    return 0;
}

int removebook()
{
    system("clear");
    loading();
    system("clear");
    print_header("\t""       ""REMOVE BOOK");

    string title_wanted;

    while (true)
    {
        cout << "\033[34menter book title to delete (no spaces): \033[0m";
        cin >> title_wanted;

        if (title_wanted.empty())
        {
            cout << "\033[31mtitle cannot be empty\033[0m\n";
            continue;
        }
        if (title_wanted.find(' ') != string::npos)
        {
            cout << "\033[31mno spaces allowed\033[0m\n";
            continue;
        }
        break;
    }

    fstream file, temp;
    file.open("books.txt", ios::in);
    temp.open("temp.txt", ios::out);

    if (!file)
    {
        cout << "\033[31mbooks file not found\033[0m\n";
        temp.close();
        pause_screen();
        return 0;
    }

    int id, qty;
    float price;
    string title, author;
    bool found = false;

    while (file >> id >> title >> author >> price >> qty)
    {
        if (title == title_wanted)
        {
            found = true; //just to have some code in it
        }
        else
        {
            temp << id << " " << title << " " << author << " " << price << " " << qty << "\n";
        }
    }

    file.close();
    temp.close();

    remove("books.txt");
    rename("temp.txt", "books.txt");

    if (found)
        cout << "\033[32mbook removed\033[0m\n";
    else
        cout << "\033[31mbook not found\033[0m\n";

    pause_screen();
    return 0;
}

// user,admin,suepr admin menus

int superadminmenu(string usernames[], string passwords[], string roles[], int &usercount)
{
    while (true)
    {
        system("clear");
        loading();
        system("clear");
        print_header("\t""   ""SUPER ADMIN MENU");

        cout << "1. \033[32mcreate admin\033[0m\n";
        cout << "2. \033[32madd book\033[0m\n";
        cout << "3. \033[32mview books\033[0m\n";
        cout << "4. \033[32mremove book\033[0m\n";
        cout << "5. \033[32msell book\033[0m\n";
        cout << "6. \033[32mreturn book\033[0m\n";
        cout << "7. \033[32mremove admin\033[0m\n";
        cout << "8. \033[31mlogout\033[0m\n";
        cout << "\033[34mchoice: \033[0m";

        string c;
        cin >> c;

        if (c == "1") createadmin(usernames, passwords, roles, usercount);
        else if (c == "2") addbook();
        else if (c == "3") viewbooks();
        else if (c == "4") removebook();
        else if (c == "5") sellbook();
        else if (c == "6") returnbook();
        else if (c == "7") removeadmin(usernames, passwords, roles, usercount);
        else if (c == "8") break;
        else
        {
            cout << "\033[31mwrong option\033[0m\n";
            pause_screen();
        }
    }
    return 0;
}

int adminmenu(string usernames[], string passwords[], string roles[], int &usercount)
{
    (void)usernames;
    (void)passwords;
    (void)roles;
    (void)usercount;

    while (true)
    {
        system("clear");
        loading();
        system("clear");
        print_header("\t\tADMIN MENU");

        cout << "1. \033[32madd book\033[0m\n";
        cout << "2. \033[32mview books\033[0m\n";
        cout << "3. \033[32mremove book\033[0m\n";
        cout << "4. \033[32msell book\033[0m\n";
        cout << "5. \033[32mreturn book\033[0m\n";
        cout << "6. \033[31mlogout\033[0m\n";
        cout << "\033[34mchoice: \033[0m";

        string c;
        cin >> c;

        if (c == "1") addbook();
        else if (c == "2") viewbooks();
        else if (c == "3") removebook();
        else if (c == "4") sellbook();
        else if (c == "5") returnbook();
        else if (c == "6") break;
        else
        {
            cout << "\033[31mwrong option\033[0m\n";
            pause_screen();
        }
    }
    return 0;
}

int usermenu()
{
    while (true)
    {
        system("clear");
        loading();
        system("clear");
        print_header("\t\tUSER MENU");

        cout << "1. \033[32mview books\033[0m\n";
        cout << "2. \033[32mbuy book\033[0m\n";
        cout << "3. \033[32mreturn book\033[0m\n";
        cout << "4. \033[31mlogout\033[0m\n";
        cout << "\033[34mchoice: \033[0m";

        string c;
        cin >> c;

        if (c == "1") viewbooks();
        else if (c == "2") sellbook();
        else if (c == "3") returnbook();
        else if (c == "4") break;
        else
        {
            cout << "\033[31mwrong option\033[0m\n";
            pause_screen();
        }
    }
    return 0;
}
