#include <iostream>
#include <iomanip>   // layout 
#include <string>
#include <fstream>
#include <sstream>   //to store data file in ss
#include <vector>
using namespace std;

#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define CYAN    "\033[36m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define RED     "\033[31m"
#define BLUE    "\033[34m"      // define color to use in porgram
#define MAGENTA "\033[35m"

void lineSeparator()
{
    cout << CYAN << "-----------------------------------------------------------------------------------------------------------------------" << RESET << endl;
}

void tableheadline()
{
    cout << BOLD << left << setw(5) << "#"
        << setw(20) << "Name"
        << setw(15) << "Team"
        << setw(10) << "Goals"
        << setw(10) << "Assists"                                         // setting fielding name for table
        << setw(10) << "Matches"
        << setw(10) << "Wins"
        << setw(10) << "Losses" << RESET << "\n";

    lineSeparator();
};

void menu()
{
    cout << CYAN << "\n=================== PLAYER STATISTICS MENU ===================\n" << RESET
        << GREEN << " 1. " << RESET << "Display all players and their statistics\n"
        << GREEN << " 2. " << RESET << "Display statistics for a specific player\n"
        << GREEN << " 3. " << RESET << "Display all data for a specific team\n"
        << GREEN << " 4. " << RESET << "Update statistics for a specific player\n"                                 //menu for using 
        << GREEN << " 5. " << RESET << "Insert a new player and their statistics\n"
        << GREEN << " 6. " << RESET << "Export all data to an output file\n"
        << GREEN << " 7. " << RESET << "Exit the program\n"
        << CYAN << "==============================================================\n" << RESET
        << YELLOW << "Enter your choice: " << RESET;
}

class playerinfo
{
private:
    string fullname;
    string team;
    int goal;
    int assist;
    int matches;
    int win;
    int loss;

public:
    playerinfo() {}
    playerinfo(string fn, string t, int g, int a, int m, int w, int l)
    {
        fullname = fn;
        team = t;
        goal = g;                                                                         //consruter for array
        assist = a;
        matches = m;
        win = w;
        loss = l;
    }
    void updateStats(int g, int a, int m, int w, int l)
    {
        goal = g;
        assist = a;
        matches = m;
        win = w;
        loss = l;
    }

    string getname() { return fullname; }
    int getgoals() { return goal; }                                                              //all getter for get require thing 
    int getassists() { return assist; }
    int getmatches() { return matches; }
    int getwins() { return win; }
    int getlosses() { return loss; }
    string getteam() { return team; }

    void display() const
    {
        cout << left << setw(5) << " "
            << setw(20) << fullname
            << setw(15) << team
            << setw(10) << goal                                                 //used for displaying one player in array
            << setw(10) << assist
            << setw(10) << matches
            << setw(10) << win
            << setw(10) << loss << "\n";
    }
};

class playerarray
{
private:
    string firstname, lastname, fullname, team;
    int goals, assists, wins, losses, matches;

public:
    void displayplayer(playerinfo* array, int size)
    {
        cout << BLUE << "\nAVAILABLE PLAYERS\n" << RESET;
        cout << BOLD << left << setw(5) << "#" << setw(25) << "Player Name" << RESET << endl;
        lineSeparator();                                                                     //extract and display all player in array

        for (int i = 0; i < size; i++)
        {
            cout << GREEN << setw(5) << i + 1 << RESET
                << left << setw(25) << array[i].getname() << endl;
        }

        lineSeparator();
    }

    void updatingfile(ofstream& file, playerinfo* array, int size)
    {
        for (int i = 0; i < size; i++)
        {

            file << array[i].getteam() << " "
                << array[i].getname() << " "
                << array[i].getgoals() << " "
                << array[i].getassists() << " "                                           //put all data back of array to file in parameter 
                << array[i].getmatches() << " "
                << array[i].getwins() << " "
                << array[i].getlosses() << "\n";

        }
    }

    void addingnewplayer(playerinfo*& array, int& size, int& capacity)
    {
        string firstname, lastname, team;
        int goals, assists, matches, wins, losses;

        cout << CYAN << "\n================ ADD NEW PLAYER ================\n" << RESET;

        cout << YELLOW << "Enter First Name: " << RESET;
        cin >> firstname;

        cout << YELLOW << "Enter Last Name: " << RESET;
        cin >> lastname;

        cout << YELLOW << "Enter Team Name: " << RESET;
        cin >> team;

        cout << YELLOW << "Enter Goals: " << RESET;                                        //take info and add that end of array
        cin >> goals;

        cout << YELLOW << "Enter Assists: " << RESET;
        cin >> assists;

        cout << YELLOW << "Enter Matches: " << RESET;
        cin >> matches;

        cout << YELLOW << "Enter Wins: " << RESET;
        cin >> wins;

        cout << YELLOW << "Enter Losses: " << RESET;
        cin >> losses;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << RED << "Invalid input detected. Player not added.\n" << RESET;               // for bad input 
            return;
        }

        string fullname = firstname + " " + lastname;

        if (size == capacity) {
            resizearray(array, capacity);
        }

        array[size++] = playerinfo(fullname, team, goals, assists, matches, wins, losses);

        cout << GREEN << "\nPlayer added successfully.\n" << RESET;
        tableheadline();
        array[size - 1].display();
        lineSeparator();
    }

    void updateplayerstats(playerinfo*& array, int size)
    {
        displayall(array, size);

        int playerNumber;
        cout << YELLOW << "Enter the player number to update: " << RESET;
        cin >> playerNumber;

        if (cin.fail() || playerNumber < 1 || playerNumber > size) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << RED << "Invalid player number.\n" << RESET;
            return;
        }

        cout << CYAN << "\nCurrent statistics for selected player:\n" << RESET;
        tableheadline();
        array[playerNumber - 1].display();
        lineSeparator();

        int g, a, m, w, l;
        cout << YELLOW << "Enter new Goals: " << RESET;    cin >> g;
        cout << YELLOW << "Enter new Assists: " << RESET;  cin >> a;
        cout << YELLOW << "Enter new Matches: " << RESET;  cin >> m;
        cout << YELLOW << "Enter new Wins: " << RESET;     cin >> w;
        cout << YELLOW << "Enter new Losses: " << RESET;   cin >> l;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << RED << "Invalid input detected. Update canceled.\n" << RESET;
            return;
        }

        array[playerNumber - 1].updateStats(g, a, m, w, l);

        cout << GREEN << "\nPlayer statistics updated successfully.\n" << RESET;
        tableheadline();
        array[playerNumber - 1].display();
        lineSeparator();
    }


    void teamplayerdisplay(playerinfo* array, int size)
    {
        vector<string> allteam;
        bool repeatedteam = false;
        string currentteam, previousteam;

        for (int i = 0; i < size; i++)
        {
            currentteam = array[i].getteam();
            do
            {
                if (currentteam == previousteam)
                {
                    repeatedteam = true;
                }
                else
                {
                    bool repeadtedteaminvector = false;                      //take all team from file and show all team except for repeating team by vector
                    for (int j = 0; j < allteam.size();j++)
                    {
                        if (currentteam == allteam.at(j))
                        {
                            repeadtedteaminvector = true;
                            break;
                        }
                        else
                        {
                            repeadtedteaminvector = false;
                        }
                    }
                    if (repeadtedteaminvector)
                    {

                    }
                    else
                    {
                        allteam.push_back(currentteam);
                    }
                }
                previousteam = currentteam;
            } while (!repeatedteam);
        }

        cout << BLUE << "\nAvailable Teams:\n" << RESET;
        lineSeparator();
        for (int i = 0; i < allteam.size(); i++)
        {
            cout << GREEN << setw(3) << i + 1 << RESET << allteam.at(i) << endl;
        }
        lineSeparator();

        int selectedteam;
        bool rightinput = false;
        while (!rightinput)
        {
            cout << YELLOW << "Enter the corresponding team number: " << RESET;
            cin >> selectedteam;
            if (selectedteam > allteam.size() || cin.fail())
            {
                cin.clear();
                cin.ignore(1000, '\n');
                rightinput = false;
            }
            else
            {
                rightinput = true;
            }

        };
        cout << CYAN << "\nPlayers in team: " << BOLD << allteam.at(selectedteam - 1) << RESET << endl;
        tableheadline();

        for (int i = 0; i < size; i++)
        {
            if (allteam.at(selectedteam - 1) == array[i].getteam())
            {
                cout << GREEN << setw(3) << i + 1 << RESET;
                array[i].display();
            }
        }
        lineSeparator();
    }

    void showselectedplayer(int number, playerinfo* mainarray)
    {
        mainarray[number - 1].display();
    }

    void resizearray(playerinfo*& array, int& capacity)
    {
        int newcapacity = capacity * 2;
        playerinfo* newarray = new playerinfo[newcapacity];

        for (int i = 0; i < capacity; i++)
        {
            newarray[i] = array[i];
        }
        delete[] array;
        array = newarray;
        capacity = newcapacity;
    }

    void readdata(ifstream& readfile, playerinfo*& array, int& size, int& capacity)
    {
        string line;
        while (getline(readfile, line))
        {
            if (line.empty())
                continue;
            stringstream ss(line);
            ss >> team >> firstname >> lastname >> goals >> assists >> matches >> wins >> losses;
            if (lastname.empty())
                fullname = firstname + " ";
            else
                fullname = firstname + " " + lastname;                     //read file and store that in ss and then break the ss info requied variable

            playerinfo p(fullname, team, goals, assists, matches, wins, losses);
            if (size == capacity)
            {
                resizearray(array, capacity);
            }
            array[size++] = p;
        }
    }

    void displayall(playerinfo* array, int size)
    {
        cout << BLUE << "\nALL PLAYER STATISTICS\n" << RESET;
        tableheadline();
        for (int i = 0; i < size; i++)
        {                                                           //display all the player including stats in array
            cout << GREEN << setw(5) << i + 1 << RESET;
            array[i].display();
        }
        lineSeparator();
    }
};

int main()
{
    int i, size = 0, capacity = 5;
    string line;
    playerinfo* mainarray = new playerinfo[capacity];
    ifstream readfile("data.txt");
    ofstream file("output.txt");
    if (!readfile)
    {
        cout << RED << "Error: Unable to open file data.txt\n" << RESET;
        return 1;
    }
    playerinfo pf;
    playerarray pa;
    pa.readdata(readfile, mainarray, size, capacity);
    readfile.close();
    do
    {
        menu();
        cin >> i;
        if (cin.fail())
        {                                                                                  //bad input again go to loop
            cin.clear();
            cin.ignore(1000, '\n');
            cout << RED << "Invalid input. Please enter a number between 1 and 7.\n" << RESET;
            i = 0;
            continue;
        }

        if (i > 0 && i < 8)
        {
            switch (i)
            {
            case 1:
                pa.displayall(mainarray, size);
                break;

            case 2:
            {
                pa.displayplayer(mainarray, size);
                cout << YELLOW << "Enter the player number: " << RESET;
                int check;
                cin >> check;
                tableheadline();
                pa.showselectedplayer(check, mainarray);
                lineSeparator();
                break;
            }
            case 3:
            {
                pa.teamplayerdisplay(mainarray, size);
                break;
            }
            case 4:
                pa.updateplayerstats(mainarray, size);
                break;
            case 5:
                pa.addingnewplayer(mainarray, size, capacity);
                break;
            case 6:
            {
                cout << CYAN << "Exporting data to output file..." << RESET << endl;
                pa.updatingfile(file, mainarray, size);
                cout << GREEN << "Data successfully exported to output.txt\n" << RESET;
                file.close();

                int choice;
                cout << YELLOW << "\nDo you want to update the main data file (data.txt) as well?\n" << RESET;
                cout << GREEN << " 1. Yes\n";
                cout << RED << " 2. No\n" << RESET;
                cout << YELLOW << "Enter your choice: " << RESET;
                cin >> choice;

                if (cin.fail())
                {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << RED << "Invalid input. Skipping update.\n" << RESET;
                    break;
                }

                if (choice == 1)
                {
                    ofstream mainFile("data.txt");
                    if (!mainFile)
                    {
                        cout << RED << "Error: Unable to open data.txt for updating.\n" << RESET;
                    }                                                                               //also update the file form which this program read info if user wants
                    else
                    {
                        pa.updatingfile(mainFile, mainarray, size);
                        mainFile.close();
                        cout << GREEN << "data.txt has been successfully updated.\n" << RESET;
                    }
                }
                else if (choice == 2)
                {
                    cout << CYAN << "Skipped updating data.txt.\n" << RESET;
                }
                else
                {
                    cout << RED << "Invalid choice. Skipping update.\n" << RESET;
                }
                break;
            }

            case 7:
                cout << GREEN << "Exiting program. Thank you for using the system.\n" << RESET;

                break;
            default:
                cout << RED << "Please enter a valid option.\n" << RESET;
            }
        }
        else
        {
            cout << RED << "Invalid input. Please enter a number between 1 and 7.\n" << RESET;
            i = 0;
        }
    } while (i != 7);

    return 0;
}
