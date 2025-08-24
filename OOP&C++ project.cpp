#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <algorithm>
#include <sstream>
#include <ctime>
#include <chrono>
#include <regex>
#include <iomanip>
#include <windows.h>
#include <fstream>
#include <unordered_set>
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
#include <limits>

using namespace std;
int get_valid_id() {
    string input;
    while (true) {
        cout << "Enter ID (numbers only): ";
        getline(cin, input);

        bool all_digits = true;
        for (char ch : input) {
            if (ch < '0' || ch > '9') {
                all_digits = false;
                break;
            }
        }

        if (all_digits && !input.empty()) {
            return stoi(input);
        }
        else {
            cout << "ID must contain digits only.\n";
        }
    }
}

bool validate_name(const string& name) {
    if (name.empty()) {
        cout << "Error: Name cannot be empty.\n";
        return false;
    }

    bool onlySpaces = true;
    for (char ch : name) {
        if (ch != ' ') {
            onlySpaces = false;
            break;
        }
    }
    if (onlySpaces) {
        cout << "Error: Name cannot contain only spaces.\n";
        return false;
    }

    if (name.length() < 2) {
        cout << "Error: Name must be at least 2 characters long.\n";
        return false;
    }
    if (name.length() > 50) {
        cout << "Error: Name cannot exceed 50 characters.\n";
        return false;
    }

    for (char ch : name) {
        if (!((ch >= 'A' && ch <= 'Z') ||
            (ch >= 'a' && ch <= 'z') ||
            (ch >= '0' && ch <= '9') ||
            ch == ' ' || ch == '-' || ch == '\'')) {
            cout << "Error: Name can only contain letters, numbers, spaces, hyphens, and apostrophes.\n";
            return false;
        }
    }

    for (size_t i = 0; i < name.length() - 1; i++) {
        if (name[i] == ' ' && name[i + 1] == ' ') {
            cout << "Error: Name cannot contain consecutive spaces.\n";
            return false;
        }
    }

    if (name.front() == ' ' || name.back() == ' ') {
        cout << "Error: Name cannot start or end with a space.\n";
        return false;
    }

    return true;
}

string get_valid_name(const string& prompt) {
    string name;
    while (true) {
        cout << prompt;
        getline(cin, name);

        if (validate_name(name)) {
            return name;
        }
        cout << "Please enter a valid name.\n";
    }
}

bool validate_role(const string& role) {
    if (role.empty()) {
        cout << "Error: Role cannot be empty.\n";
        return false;
    }

    if (role.length() < 2) {
        cout << "Error: Role must be at least 2 characters long.\n";
        return false;
    }

    if (role.length() > 30) {
        cout << "Error: Role cannot exceed 30 characters.\n";
        return false;
    }

    for (char ch : role) {
        if (!((ch >= 'A' && ch <= 'Z') ||
            (ch >= 'a' && ch <= 'z') ||
            ch == ' ')) {
            cout << "Error: Role can only contain letters and spaces.\n";
            return false;
        }
    }

    return true;
}
string get_valid_role(const string& prompt) {
    string role;
    while (true) {
        cout << prompt;
        getline(cin, role);

        if (validate_role(role)) {
            return role;
        }
        cout << "Please enter a valid role.\n";
    }
}

enum TaskStatus {
    NotStarted, InProgress, Completed
};

struct Date {
    int year;
    int month;
    int day;

    bool operator>(const Date& other) const {
        if (year != other.year) return year > other.year;
        if (month != other.month) return month > other.month;
        return day > other.day;
    }
    bool operator<(const Date& other) const {
        if (year != other.year) return year < other.year;
        if (month != other.month) return month < other.month;
        return day < other.day;
    }

    bool operator<=(const Date& other) const {
        return (*this < other) || (year == other.year && month == other.month && day == other.day);
    }
};

Date parseDate(const string& dateStr) {
    Date date;
    char dash;
    istringstream iss(dateStr);
    iss >> date.year >> dash >> date.month >> dash >> date.day;

    if (date.month < 1 || date.month > 12 || date.day < 1 || date.day > 31) {
        throw invalid_argument("Invalid date");
    }

    return date;
}
class Person {
protected:
    string name;
    string role;
    int id;
    static int membercount;

public:
    Person() {}
    Person(string n, string r, int i) :name(n), role(r), id(i) {
        membercount++;
    }
    virtual ~Person() {
        membercount--;
    }
    virtual void DisplayInfo() {
        cout << "ID : " << id << "\n"
            << "Name : " << name << "\n"
            << "Role : " << role << "\n";
    }
};
int Person::membercount = 0;

class Store {
private:
    vector<pair<string, int>> v;
public:
    void AddGift(string s, int p) {
        v.push_back({ s, p });
    }

    void DisplayGifts() {
        if (v.empty()) {
            cout << "No rewards available.\n";
            return;
        }

        cout << "Gifts : \n";
        for (int i = 0; i < v.size(); i++) {
            cout << "Gift Number " << i + 1 << "\n";
            cout << "Name : " << v[i].first << "\n" << "Points : " << v[i].second << "\n";
        }
    }

    void Exchange_Points(int Gift_Number, int& Member_Points) {
        if (Gift_Number < 0 || Gift_Number >= v.size()) {
            cout << "Invalid Gift Number\n";
            return;
        }
        if (Member_Points >= v[Gift_Number - 1].second) {
            Member_Points -= v[Gift_Number - 1].second;
            cout << "You Earned " << v[Gift_Number - 1].first << "\n";
            v.erase(v.begin() + Gift_Number - 1);
        }
        else cout << "Mafesh Points \n";
    }
    friend class Member;
};


class Task;
class Head;
class Member :public Person {
private:
    int strike;

public:
    int points;
    Member() {}
    Member(string n, string r, int i, int p, int s = 0) :Person(n, r, i) {
        points = p;
        strike = s;
    }

    void DisplayInfo() override {
        Person::DisplayInfo();
        cout << "Points : " << points << "\n"
            << "Strikes : " << strike << "\n";
    }

    void addPoints(int p) {
        points += p;
        cout << name << " now has " << points << " points.\n";
    }

    void ReducePoints(int p) {
        points -= p;
    }

    void setPoints(int p) {
        points = p;
    }

    int getPoints() const {
        return points;
    }

    int GetStrikes() {
        return strike;
    }

    string getName() const { return name; }
    int getId() const { return id; }

    static int getMemberCount() {
        return membercount;
    }

    void executeOrder(const string& order, Head* head, vector<Task>& tasksList) {
        cout << "Member : " << getName()
            << " received order : " << order << "\n";

        auto now = chrono::system_clock::now();
        time_t now_time = chrono::system_clock::to_time_t(now);
        tm local_time;
#ifdef _WIN32
        localtime_s(&local_time, &now_time);
#else
        localtime_r(&now_time, &local_time);
#endif

        char dateStr[20];
        sprintf_s(dateStr, "%04d-%02d-%02d",
            local_time.tm_year + 1900,
            local_time.tm_mon + 1,
            local_time.tm_mday);

        string startDate = dateStr;

        string deadline, submissionDate;
        cout << "Enter deadline for this order (YYYY-MM-DD): ";
        cin >> deadline;
        cout << "Enter submission date (YYYY-MM-DD): ";
        cin >> submissionDate;

       
        int orderPoints = 50;
        tasksList.emplace_back(this, head, orderPoints, order,
            "Order from Head: " + order,
            startDate, deadline, submissionDate);

        cout << "Order has been converted to a task and will be evaluated!\n";
    }

    void addStrike() { strike++; }
    void setStrike(int s) { strike = s; }

    void Exchange(Store& st) {
        st.DisplayGifts();
        if (points <= 0) {
            cout << "Mafessshhh\n";
            return;
        }
        int choice;
        cout << "Enter Your Choice\n";
        cin >> choice;
        st.Exchange_Points(choice, points);
    }

    friend class Head;
    friend class Task;
    friend class Store;
};

class QC : public Person {
public:
    QC(string n, string r, int i) : Person(n, r, i) {}
    void DisplayInfo() override {
        cout << "QC Member: " << name << ", ID: " << id << "\n";
    }
    void monitor(const Member& m) const {
        cout << "QC " << name << " is monitoring " << m.getName() << endl;
    }
};

class Head : public Person {
public:
    vector<Member*> members{};

    Head(string n, string r, int p) : Person(n, r, p) {}
    void DisplayInfo() override {
        cout << "Head: " << name << ", ID: " << id << "\n";
    }

    void addMember(Member* m) {
        members.push_back(m);
        cout << name << " added a new member: " << m->getName() << endl;
    }

    void removeMember(int memberId) {
        for (size_t i = 0; i < members.size(); ++i) {
            if (members[i]->getId() == memberId) {
                cout << name << " removed member: " << members[i]->getName() << endl;
                delete members[i];
                members.erase(members.begin() + i);
                break;
            }
        }
    }

    void giveOrder(Member& b, const string& order, vector<Task>& tasksList) {
        cout << name << " Gave order to Member : " << order << endl;
        b.executeOrder(order, this, tasksList);
    }

    friend class Task;
};

class Task {
protected:
    Member* m;
    Head* h;
    TaskStatus status;
    string TaskTitle;
    string Description;
    string TaskStarted;
    string deadline;
    string submittionTime;
    int TaskPoints;

private:
    bool isValidDate(const string& dateStr) {
        regex datePattern("^\\d{4}-\\d{2}-\\d{2}$");
        if (!regex_match(dateStr, datePattern)) {
            return false;
        }

        Date d;
        char dash;
        istringstream iss(dateStr);
        if (!(iss >> d.year >> dash >> d.month >> dash >> d.day) || dash != '-') {
            return false;
        }

        if (d.month < 1 || d.month > 12) return false;
        if (d.day < 1 || d.day > 31) return false;

        return true;
    }

    string getValidDate(const string& prompt, const string& initialDate) {
        string date = initialDate;
        while (!isValidDate(date)) {
            cout << "Invalid Date ! " << prompt;
            cin >> date;
            cin.clear();
            cin.ignore(1000, '\n');
        }
        return date;
    }

public:
    Task() {}
    Task(Member* x, Head* y, int TP, string TT, string descri, string Start, string dead, string submit)
        :m(x), h(y), TaskPoints(TP), TaskTitle(TT), Description(descri), TaskStarted(Start), deadline(dead), submittionTime(submit) {

        TaskStarted = getValidDate("Renter Start Date Like :  (YYYY-MM-DD) ", Start);
        deadline = getValidDate("Renter Deadline Date Like : (YYYY-MM-DD): ", dead);
        submittionTime = getValidDate("Renter Submittion Date Like : (YYYY-MM-DD): ", submit);

        updateStatus();
    }

    void DisplayTaskInfo() {
        updateStatus();
        cout << left;
        cout << setw(15) << "Task Title :" << TaskTitle << "\n";
        cout << setw(15) << "Description :" << Description << "\n";
        cout << setw(15) << "Start Date :" << TaskStarted << "\n";
        cout << setw(15) << "Deadline :" << deadline << "\n";

        cout << setw(15) << "Status :";
        switch (status) {
        case NotStarted: cout << "Not Started\n"; break;
        case InProgress: cout << "In Progress\n"; break;
        case Completed:  cout << "Completed\n";  break;
        }
    }

    Date parseDate(const string& dateStr) {
        if (!isValidDate(dateStr)) {
            cout << "Please Enter Valid Date (YYYY-MM-DD ) \n";
        }
        Date d;
        sscanf_s(dateStr.c_str(), "%d-%d-%d", &d.year, &d.month, &d.day);
        return d;
    }

    Date getTodayDate() {
        auto now = chrono::system_clock::now();
        time_t now_time = chrono::system_clock::to_time_t(now);

        tm local_time;
#ifdef _WIN32
        localtime_s(&local_time, &now_time);
#else
        localtime_r(&now_time, &local_time);
#endif

        return { local_time.tm_year + 1900, local_time.tm_mon + 1, local_time.tm_mday };
    }

    void updateStatus() {
        Date today = getTodayDate();
        Date start = parseDate(TaskStarted);
        Date end = parseDate(deadline);

        if (today < start) {
            status = NotStarted;
        }
        else if (start <= today && today <= end) {
            status = InProgress;
        }
        else {
            status = Completed;
        }
    }

    bool isOnOrBefore(const Date& subDate, const Date& deadDate) {
        return subDate <= deadDate;
    }

    bool After(const Date& subDate, const Date& deadDate) {
        return subDate > deadDate;
    }

    void CheckMemberStatus() {
        Date Submit_Time = parseDate(submittionTime);
        Date Deadline_Time = parseDate(deadline);

        if (status == TaskStatus::InProgress || status == TaskStatus::NotStarted) {
            cout << "\033[1;31mTask Not Finished!\033[0m\n";
            return;
        }
        else if (status == TaskStatus::Completed) {
            if (isOnOrBefore(Submit_Time, Deadline_Time)) {
                system("color 20");
                cout << m->getName() << " Earned : " << TaskPoints
                    << " Points for completing the task on time\n";
                m->addPoints(TaskPoints);
                Sleep(6000);
                system("color 07");
            }
            else if (After(Submit_Time, Deadline_Time)) {
                // !!Red
                if (m->GetStrikes() >= 3) {
                    system("color 4F");
                    cout << m->getName() << "  has been removed because the number of warnings exceeded the limit ! " << "\n";
                    Sleep(6000);
                    system("color 07");
                    h->removeMember(m->id);
                }
                else if (m->getPoints() == 0) {
                    //  red
                    system("color 4F");
                    cout << u8"\U0001F622 " << m->getName() << " has been removed because their points dropped to zero. " << "\n";
                    Sleep(6000);
                    system("color 07");
                    h->removeMember(m->id);
                }
                else {
                    m->addStrike();
                    //yellow
                    system("color E0");
                    cout << m->getName()
                        << " received a warning. Current warnings: "
                        << m->GetStrikes() << ", Points left: " << m->getPoints() << "\n";
                    Sleep(6000);
                    system("color 07");
                }
            }
        }
    }
};

/***** EVENT CLASS *****/
class event {
    string event_name;
    string date;
    string responsible_member;
    vector<string> sponsor_list;

public:
    void set_data(const string& event_name, const string& date, string responsible_member, const vector<string>& sponsor_list) {
        this->event_name = event_name;
        this->date = date;
        this->responsible_member = responsible_member;
        this->sponsor_list = sponsor_list;
    }

    void display_event() const {
        cout << "Name: " << event_name << endl;
        cout << "date: " << date << endl;
        cout << "responsible member : " << responsible_member << endl;
        cout << "sponsors: ";
        for (const auto& sponsor : sponsor_list) {
            cout << sponsor << " ";
        }
        cout << "\n\n";
    }
};

class committee {
private:
    vector<Member*> members;
    vector<event> events;
    unordered_set<int> member_ids;

public:
    bool addMember(Member* x) {
        int mid = x->getId();
        if (member_ids.count(mid)) {
            cout << "\nError: Member ID " << mid << " already exists. Member not added.\n";
            return false;
        }
        members.push_back(x);
        member_ids.insert(mid);
        cout << "Added member: " << x->getName() << "\n";
        return true;
    }

    bool isIdTaken(int id) const {
        return member_ids.count(id) > 0;
    }

    bool remove_member_by_id(int id) {
        for (size_t i = 0; i < members.size(); ++i) {
            if (members[i]->getId() == id) {
                string nm = members[i]->getName();
                delete members[i];
                members.erase(members.begin() + i);
                member_ids.erase(id);
                cout << "Committee removed member: " << nm << " (ID: " << id << ")\n";
                return true;
            }
        }
        cout << "No member found with the id: " << id << "\n";
        return false;
    }

    void display_members() const {
        if (members.empty()) {
            cout << "No members in the committee.\n";
            return;
        }

        cout << "===== Committee Members =====\n";
        for (const auto& x : members) {
            x->DisplayInfo();
            cout << "-------------------\n";
        }
    }

    void addEvent(const event& e) {
        events.push_back(e);
        cout << "Event added: " << endl;
        e.display_event();
    }

    void display_events() const {
        if (events.empty()) {
            cout << "No events to display ";
            return;
        }
        cout << "===== Committee events =====\n";
        for (const auto& e : events) {
            e.display_event();
        }
    }

    ~committee() {
        for (Member* m : members) {
            delete m;
        }
    }

    bool search_member_by_name(const string& name) const {
        for (const auto& m : members) {
            if (m->getName() == name) {
                m->DisplayInfo();
                return true;
            }
        }
        cout << "No member found with the name: " << name << "\n";
        return false;
    }

    void search_member_by_id(int id) const {
        for (const auto& m : members) {
            if (m->getId() == id) {
                m->DisplayInfo();
                return;
            }
        }
        cout << "No member found with the id: " << id << "\n";
    }

    friend class Head;
};

bool pswrd() {
    string pass = "admin123";
    string input;
    int attempts = 0;

    while (attempts < 3) {
        cout << "Enter password: ";
        cin >> input;

        if (input == pass) {
            cout << "Access granted.\n";
            return true;
        }
        else {
            attempts++;
            cout << "Wrong password. Attempts left: " << (3 - attempts) << "\n";
        }
    }

    cout << "Access denied.\n";
    return false;
}

int main() {
    if (!pswrd()) {
        return 0;
    }

    committee comm;
    Head head("Main Head", "Head", 100);
    vector<Task> tasks;
    Store store;
    vector<event> events;
    vector<string> purchaseHistory;

    store.AddGift("Mug", 100);
    store.AddGift("T-Shirt", 200);
    store.AddGift("Backpack", 500);

    ofstream smember;
    ofstream sevent;
    ofstream stask;

    int choice;
    do {
        cout << "\n===== MAIN MENU =====\n";
        cout << "1. Add Member\n";
        cout << "2. Display Members\n";
        cout << "3. Add Event\n";
        cout << "4. Display Events\n";
        cout << "5. Search Member by Name\n";
        cout << "6. Search Member by ID\n";
        cout << "7. Delete Member by ID (Password Required)\n";
        cout << "8. Assign Task or Give Order\n";
        cout << "9. Display Tasks\n";
        cout << "10. Check Task Status\n";
        cout << "11. Buy Gifts\n";
        cout << "12. View Purchase History\n";
        cout << "0. Exit\n";
        cout << "Choose an option: ";
        cin >> choice;
        cout << "----------------------\n";

        switch (choice) {
        case 1: {
            string name, role;
            int id, points;

            cin.ignore(); 

            name = get_valid_name("Enter member name: ");

            role = get_valid_role("Enter role: ");

            id = get_valid_id();

            if (comm.isIdTaken(id)) {
                cout << "Error: This ID is already used. Please choose another ID.\n";
                break;
            }

            cout << "Enter points: ";
            cin >> points;
            Member* m = new Member(name, role, id, points);

            if (!comm.addMember(m)) {
                delete m;
                break;
            }
            head.addMember(m);

            smember.open("Members.txt", ios::app);
            smember << "Member name: " << name << "\n";
            smember << "Member role: " << role << "\n";
            smember << "Member ID: " << id << "\n";
            smember << "Member points: " << points << "\n";
            smember << "-----------------------------------\n";
            smember.close();
            break;
        }
        case 2:
            comm.display_members();
            break;

        case 3: {
            cin.ignore();
            string name, date, responsible;
            int sponsorCount;
            vector<string> sponsors;

            name = get_valid_name("Enter event name: ");

            cout << "Enter date (YYYY-MM-DD): ";
            getline(cin, date);

            responsible = get_valid_name("Enter responsible member: ");

            while (true) {
                if (comm.search_member_by_name(responsible)) {
                    cout << "Enter number of sponsors: ";
                    cin >> sponsorCount;
                    cin.ignore();

                    for (int i = 0; i < sponsorCount; ++i) {
                        string sponsor;
                        sponsor = get_valid_name("Sponsor #" + to_string(i + 1) + ": ");
                        sponsors.push_back(sponsor);
                    }

                    event e;
                    e.set_data(name, date, responsible, sponsors);
                    events.push_back(e);
                    cout << "Event added successfully.\n";

                    sevent.open("Events.txt", ios::app);
                    sevent << "Event name: " << name << "\n";
                    sevent << "Event date: " << date << "\n";
                    sevent << "Event responsible member: " << responsible << "\n";
                    sevent << "Event sponsers: ";
                    for (size_t i = 0; i < sponsors.size(); ++i) {
                        sevent << sponsors[i];
                        if (i != sponsors.size() - 1)
                            sevent << ", ";
                    }
                    sevent << "\n";
                    sevent << "-----------------------------------\n";
                    sevent.close();
                    break;
                }
                else {
                    responsible = get_valid_name("Enter responsible member (member not found, try again): ");
                }
            }
            break;
        }
        case 4: {
            if (events.empty())
                cout << "No events available.\n";
            else {
                for (size_t i = 0; i < events.size(); ++i) {
                    cout << "\nEvent #" << i + 1 << ":\n";
                    events[i].display_event();
                }
            }
            break;
        }
        case 5: {
            string name;
            cin.ignore();
            name = get_valid_name("Enter name to search: ");
            comm.search_member_by_name(name);
            break;
        }
        case 6: {
            int id;
            cout << "Enter ID to search: ";
            cin >> id;
            comm.search_member_by_id(id);
            break;
        }
        case 7: {
            cout << "\nPassword required to delete a member.\n";
            if (pswrd()) {
                int id;
                cout << "Enter member ID to delete: ";
                cin >> id;
                head.removeMember(id);
                comm.remove_member_by_id(id);
            }
            else
                cout << "Deletion cancelled.\n";
            break;
        }
        case 8: {
            cout << "Choose:\n1. Assign Regular Task\n2. Head Give Order (Creates Task)\n";
            int taskChoice;
            cin >> taskChoice;

            if (taskChoice == 1) {
                if (Member::getMemberCount() == 0) {
                    cout << "No members to assign tasks.\n";
                    break;
                }
                int memberId, points;
                string title, description, deadline, submitted, start;

                cout << "Enter member ID for the task: ";
                cin >> memberId;

                Member* assignedMember = nullptr;
                for (Member* m : head.members) {
                    if (m->getId() == memberId) {
                        assignedMember = m;
                        break;
                    }
                }
                if (!assignedMember) {
                    cout << "Member not found.\n";
                    break;
                }

                cin.ignore();
                title = get_valid_name("Enter task title: ");
                cout << "Enter description: ";
                getline(cin, description);
                cout << "Enter reward points: ";
                cin >> points;
                cout << "Enter Start Time (YYYY-MM-DD): ";
                cin >> start;
                cout << "Enter deadline (YYYY-MM-DD): ";
                cin >> deadline;
                cout << "Enter submission date (YYYY-MM-DD): ";
                cin >> submitted;

                tasks.emplace_back(assignedMember, &head, points, title, description, start, deadline, submitted);
                cout << "Task assigned successfully.\n";
            }
            else if (taskChoice == 2) {
                if (Member::getMemberCount() == 0) {
                    cout << "No members to give orders.\n";
                    break;
                }

                int memberId;
                string order;
                cout << "Enter member ID to give order: ";
                cin >> memberId;

                Member* targetMember = nullptr;
                for (Member* m : head.members) {
                    if (m->getId() == memberId) {
                        targetMember = m;
                        break;
                    }
                }
                if (!targetMember) {
                    cout << "Member not found.\n";
                    break;
                }

                cin.ignore();
                cout << "Enter order/command: ";
                getline(cin, order);

                head.giveOrder(*targetMember, order, tasks);
            }

            if (!tasks.empty()) {
                stask.open("Tasks.txt", ios::app);
                stask << "Task/Order added successfully\n";
                stask << "-----------------------------------\n";
                stask.close();
            }
            break;
        }
        case 9: {
            if (tasks.empty())
                cout << "No tasks available.\n";
            else {
                for (size_t i = 0; i < tasks.size(); ++i) {
                    cout << "\nTask #" << i + 1 << ":\n";
                    tasks[i].DisplayTaskInfo();
                }
            }
            break;
        }
        case 10: {
            if (tasks.empty()) {
                cout << "No tasks to check.\n";
                break;
            }
            int index;
            cout << "Enter task number to check: ";
            cin >> index;
            if (index < 1 || index > tasks.size()) {
                cout << "Invalid task number.\n";
                break;
            }
            tasks[index - 1].CheckMemberStatus();
            break;
        }
        case 11: {
            if (Member::getMemberCount() == 0) {
                cout << "No members available.\n";
                break;
            }

            store.DisplayGifts();
            cout << "Enter member ID: ";
            int id;
            cin >> id;

            Member* buyer = nullptr;
            for (Member* m : head.members) {
                if (m->getId() == id) {
                    buyer = m;
                    break;
                }
            }

            if (!buyer) {
                cout << "Member not found.\n";
                break;
            }

            cout << "Enter gift number to buy: ";
            int giftNum;
            cin >> giftNum;

            int oldPoints = buyer->points;
            store.Exchange_Points(giftNum, buyer->points);
            if (buyer->points < oldPoints) {
                string historyEntry = buyer->getName() + " bought gift #" + to_string(giftNum) +
                    " (Remaining points: " + to_string(buyer->points) + ")";
                purchaseHistory.push_back(historyEntry);
            }
            break;
        }
        case 12: {
            cout << "\n===== Purchase History =====\n";
            if (purchaseHistory.empty())
                cout << "No purchases recorded.\n";
            else {
                for (size_t i = 0; i < purchaseHistory.size(); ++i) {
                    cout << i + 1 << ". " << purchaseHistory[i] << "\n";
                }
            }
            break;
        }
        case 0:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    return 0;
}
