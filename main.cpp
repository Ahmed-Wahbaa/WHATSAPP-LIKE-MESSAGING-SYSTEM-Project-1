#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <fstream>
using namespace std;

// ========================
//       USER CLASS
// ========================
class User {
private:
    string username;
    string password;
    string phoneNumber;
    string status;
    string lastSeen;

public:
    User() {
        username = "";
        password = "";
        phoneNumber = "";
        status = "";

        time_t now = time(0);
        lastSeen = ctime(&now);

        if (!lastSeen.empty() && lastSeen.back() == '\n')
            lastSeen.pop_back();
    }

    User(string uname, string pwd, string phone) {
        username = uname;
        password = pwd;
        phoneNumber = phone;
        status = "Online";

        updateLastSeen();
    }

    string getUsername() const {
        return username;
    }

    string getPhoneNumber() const {
        return phoneNumber;
    }

    string getStatus() const {
        return status;
    }

    string getLastSeen() const {
        return lastSeen;
    }

    void setStatus(string newStatus) {
        status = newStatus;
    }

    void setPhoneNumber(string phone) {
        phoneNumber = phone;
    }

    void updateLastSeen() {
        time_t now = time(0);
        lastSeen = ctime(&now);

        if (!lastSeen.empty() && lastSeen.back() == '\n')
            lastSeen.pop_back();
    }

    bool checkPassword(string pwd) const {
        return password == pwd;
    }

    void changePassword(string newPwd) {
        password = newPwd;
    }
};

// ========================
//      MESSAGE CLASS
// ========================
class Message // branch
{
private:
    string sender;
    string content;
    string timestamp;
    string status;
    Message* replyTo;

public:
    // Default Constructor
    Message()
    {
        sender = "";
        content = "";
        status = "";
        replyTo = nullptr;
        updateTimestamp();
    }

    // Parameterized Constructor
    Message(string s, string c)
    {
        sender = s;
        content = c;
        status = "sent";
        replyTo = nullptr;
        updateTimestamp();
    }

    // Getters
    string getSender() const
    {
        return sender;
    }

    string getContent() const
    {
        return content;
    }

    string getTimestamp() const
    {
        return timestamp;
    }

    string getStatus() const
    {
        return status;
    }

    Message* getReplyTo() const
    {
        return replyTo;
    }

    // Setters
    void setStatus(string s)
    {
        status = s;
    }

    void setReplyTo(Message* msg)
    {
        replyTo = msg;
    }

    // Update Time
    void updateTimestamp()
    {
        time_t now = time(0);
        timestamp = ctime(&now);

        if (!timestamp.empty() && timestamp.back() == '\n')
            timestamp.pop_back();
    }

    // Display Message
    void display() const
    {
        cout << "[" << timestamp << "] "
             << sender << ": "
             << content
             << " (" << status << ")";

        if (replyTo != nullptr)
        {
            cout << "  Reply to: "
                 << replyTo->getContent();
        }

        cout << endl;
    }

    // Add Emoji
    void addEmoji(string emojiCode)
    {
        if (emojiCode == ":)")
            content += " 🙂";
        else if (emojiCode == ":(")
            content += " 🙁";
        else if (emojiCode == ":D")
            content += " 😃";
        else if (emojiCode == "<3")
            content += " ❤️";
        else if (emojiCode == ":thumbsup:")
            content += " 👍";
    }
};
// ========================
//       CHAT CLASS (BASE)
// ========================
class Chat {
protected:
    vector<string> participants;
    vector<Message> messages;
    string chatName;

public:
    Chat() {
        participants = vector<string>();
        messages = vector<Message>();
        chatName = "";
    }

    Chat(vector<string> users, string name) {
        participants = users;
        chatName = name;
        }

    void addMessage(const Message& msg) {
         messages.push_back(msg);
    }

    bool deleteMessage(int index, const string& username) {
        if (index >= 0 && index < messages.size()) {
        if (messages[index].getSender() == username) {
            messages.erase(messages.begin() + index);
  return true;
    }
}
  return false;
    }

    virtual void displayChat() const {
         for (int i = 0; i < messages.size(); i++) {
            messages[i].display();
        }
    }

    vector<Message> searchMessages(string keyword) const {
        vector<Message> result;
        for (int i = 0; i < messages.size(); i++) {
                if (messages[i].getContent().find(keyword) != string::npos) {
                    result.push_back(messages[i]);
                    }
        }
        return result;
    }
void exportToFile(const string& filename) const {
    ofstream outFile(filename);

    if (!outFile.is_open()) {
        cout << "Error opening file." << endl;
        return;
    }

    outFile << "Chat Name: " << chatName << endl;
    outFile << "Participants:" << endl;

    for (int i = 0; i < participants.size(); i++) {
        outFile << "- " << participants[i] << endl;
    }

    outFile << endl;
    outFile << "Messages:" << endl;

    for (int i = 0; i < messages.size(); i++) {
        outFile << "[" << messages[i].getTimestamp() << "] ";
        outFile << messages[i].getSender() << ": ";
        outFile << messages[i].getContent();
        outFile << " (" << messages[i].getStatus() << ")";
        outFile << endl;
    }

    outFile.close();

    cout << "Chat exported successfully to " << filename << endl;
}
};

// ========================
//     PRIVATE CHAT CLASS
// ========================
class PrivateChat : public Chat {
private:
    string user1;
    string user2;

public:
    PrivateChat(string u1, string u2) : user1(u1), user2(u2) {
        participants.push_back(user1);
        participants.push_back(user2);
        chatName = "chat between " + user1 + " and " + user2;
    }

    void displayChat() const override {
        cout << "=== " << chatName << " ===" << endl;

        for (int i = 0; i < messages.size(); i++)
        {
            messages[i].display();
        }
        showTypingIndicator(user1);
    }

    void showTypingIndicator(const string& username) const {
        cout << username << " is typing..." << endl;
    }
};

// ========================
//      GROUP CHAT CLASS
// ========================
class GroupChat : public Chat {
private:
    vector<string> admins;
    string description;

public:
    GroupChat(vector<string> users, string name, string creator) {
        // TODO: Implement constructor
        chatName = name;
        participants = users;

        //ensure creator is included
        if (!isParticipant(creator))
            participants.push_back(creator);

        // creator is admin
        admins.push_back(creator);

        description = "";
    }

    void addAdmin(string newAdmin) {
        // TODO: Implement add admin
        if (!isParticipant(newAdmin)) {
            cout << newAdmin << " is not a participant." << endl;
            return;
        }

        if (!isAdmin(newAdmin)) {
            admins.push_back(newAdmin);
            cout << newAdmin << " is now an admin." << endl;
        }
    }

    bool removeParticipant(const string& admin, const string& userToRemove) {
        // TODO: Implement remove participant
        if (!isAdmin(admin))
            return false;

        for (int i = 0; i < participants.size(); i++) {
            if (participants[i] == userToRemove) {
                participants.erase(participants.begin() + i);

                //remove from admin too
                for (int j = 0; j < admins.size(); j++) {
                    if (admins[j] == userToRemove) {
                        admins.erase(admins.begin() + j);
                        break;
                    }
                }

                return true;
            }
        }

        return false;
    }

    bool isAdmin(string username) const {
        // TODO: Implement admin check
        for (int i = 0; i < admins.size(); i++) {
            if (admins[i] == username)
                return true;
        }

        return false;
    }

    bool isParticipant(string username) const {
        // TODO: Implement participant check
        for (int i = 0; i < participants.size(); i++) {
            if (participants[i] == username)
                return true;
        }

        return false;
    }

    void setDescription(string desc) {
        // TODO: Implement set description
        description = desc;
    }

    void displayChat() const override {
        // TODO: Implement group chat display
        cout << "\n== GROUP CHAT ==" << endl;
        cout << "Group: " << chatName << endl;

        //desc.
        cout << "Description: ";
        if (description.empty())
            cout << "(none)";
        else
            cout << description;
        cout << endl;

        //partic.
        cout << "\nParticipants:" << endl;
        for (int i = 0; i < participants.size(); i++)
            cout << "- " << participants[i] << endl;

        //admins.
        cout << "\nAdmins:" << endl;
        for (int i = 0; i < admins.size(); i++)
            cout << "- " << admins[i] << endl;

        //msg
        cout << "\nMessages:" << endl;
        if (messages.empty()) {
            cout << "No messages yet." << endl;
        }
        else {
            for (int i = 0; i < messages.size(); i++)
                messages[i].display();
        }

        cout << "====" << endl;
    }

    void sendJoinRequest(const string& username) {
        // TODO: Implement join request
        cout << username
            << " has requested to join group \""
            << chatName << "\"." << endl;
    }
};

// ========================
//    WHATSAPP APP CLASS
// ========================
class WhatsApp {
private:
    vector<User> users;
    vector<Chat*> chats;
    int currentUserIndex;

    int findUserIndex(string username) const {
        for(int i = 0; i <(int)users.size(); i++)
        {
            if(users[i].getUsername() == username)
               return i;
        }
        return -1;
    }

    bool isLoggedIn() const {
        if(currentUserIndex != -1)
            return true;
        return false;
    }

    string getCurrentUsername() const {
        return users[currentUserIndex].getUsername();
    }

public:
    WhatsApp() : currentUserIndex(-1) {}

    ~WhatsApp() {
        for (Chat* c : chats) {
            delete c;
        }
        chats.clear();
    }

    void signUp() {
        string username;
        cout << "**********************\n" << "\tSign Up\n" << "**********************\n";
        while(1) {
            cout << "Enter your Username: ";
            cin >> username;
            if(findUserIndex(username) != -1) {
                cout << "This Username Already exists!!\n";
                continue;
            }
            break;
        }

        string password;
        while(1) {
            cout << "Enter your Password: ";
            cin >> password;
            if (password.size() < 6) {
                cout << "Invalid Password Input! Must be 6 characters or more\n";
                continue;
            }
            break;
        }

        string phonenumber;
        while(1) {
            cout << "Enter your Phone Number: ";
            cin >> phonenumber;
            if (phonenumber.size() < 11) {
                cout << "Invalid Phone Number Input! Must be 11 characters or more\n";
                continue;
            }
            break;
        }

        User u(username, password, phonenumber);
        users.push_back(u);
        cout << " User created; " << username << " can subsequently log in with those credentials.\n";
    }

    void login() {
        string username;
        cout << "**********************\n" << "\tLog In\n" << "**********************\n";
        while(1) {
            cout << "Enter your Username: ";
            cin >> username;
            int idx = findUserIndex(username);
            if(idx == -1) {
                cout << "This Username doesn't exist!!\n";
                continue;
            }
            currentUserIndex = idx;
            break;
        }

        string password;
        while(1) {
            cout << "Enter your Password: ";
            cin >> password;
            if (users[currentUserIndex].checkPassword(password) == false) {
                cout << "Wrong Password Input\n";
                continue;
            }
            break;
        }

        users[currentUserIndex].updateLastSeen();
        users[currentUserIndex].setStatus("Online");
        cout << getCurrentUsername() << " is Logged In Successfully!\n";
    }

    void startPrivateChat() {
        string user1 = getCurrentUsername();
        string user2;
        cout << "**********************\n" << "\tPrivate Chat\n" << "**********************\n";

        while(1) {
            cout << "Enter the Second Username: ";
            cin >> user2;
            if(findUserIndex(user2) == -1) {
                cout << "This Username Doesn't Exist!!\n";
                continue;
            }
            if(user2 == user1) {
                cout << "You cannot start a private chat with yourself!!\n";
                continue;
            }
            break;
        }

        PrivateChat* privchat = new PrivateChat(user1, user2);
        chats.push_back(privchat);
        cout << "Private Chat has been created successfully\n";
    }

    void createGroup() {
        string groupadmin = getCurrentUsername();
        cout << "**********************\n" << "\tCreate Group\n" << "**********************\n";

        int n;
        while(1) {
            cout << "Enter the number of members: ";
            cin >> n;
            if(n < 2) {
                cout << "Group Chats should have atleast 2 Members\n";
                continue;
            }
            break;
        }

        vector<string> members;
        members.push_back(groupadmin);
        for(int i = 1; i < n; i++) {
            string username;
            while(1) {
                cout << "Enter Member " << i << "'s Username: ";
                cin >> username;
                if(findUserIndex(username) == -1) {
                    cout << "This Username Doesn't Exist!!\n";
                    continue;
                }
                break;
            }
            members.push_back(username);
        }

        cin.ignore();
        string description;
        string name;
        cout << "Enter The Group Chat's Name: ";
        getline(cin, name);
        cout << "Enter The Group's Description: ";
        getline(cin, description);

        GroupChat* group = new GroupChat(members, name, groupadmin);
        group->setDescription(description);
        chats.push_back(group);
        cout << "Group Chat created successfully!\n";
    }

   void viewChats() const {
    if (!isLoggedIn())
        return;

    if (chats.empty()) {
        cout << "No chats available.\n";
        return;
    }

    for (int i = 0; i < chats.size(); i++) {
        cout << "\nChat " << i + 1 << endl;
        chats[i]->displayChat();
    }

    char choice;
    cout << "\nDo you want to export a chat? (y/n): ";
    cin >> choice;

    if (choice == 'y' || choice == 'Y') {
        int chatNumber;
        string fileName;

        cout << "Enter chat number: ";
        cin >> chatNumber;

        if (chatNumber >= 1 && chatNumber <= chats.size()) {
            cout << "Enter file name: ";
            cin >> fileName;

            chats[chatNumber - 1]->exportToFile(fileName);

            cout << "Export completed successfully!" << endl;
        }
        else {
            cout << "Invalid chat number!" << endl;
        }
    }
}

    void logout() {
        if (isLoggedIn()) {
            users[currentUserIndex].setStatus("Offline");
            users[currentUserIndex].updateLastSeen();
            currentUserIndex = -1;
            cout << "Logged out successfully.\n";
        }

}
    void run() {
        while (true) {
            if (!isLoggedIn()) {
                cout << "\n1. Login\n2. Sign Up\n3. Exit\nChoice: ";
                int choice;
                cin >> choice;

                if (choice == 1) login();
                else if (choice == 2) signUp();
                else if (choice == 3) break;
            }
            else {
                cout << "\n1. Start Private Chat\n2. Create Group\n3. View Chats\n4. Logout\nChoice: ";
                int choice;
                cin >> choice;

                if (choice == 1) startPrivateChat();
                else if (choice == 2) createGroup();
                else if (choice == 3) viewChats();
                else if (choice == 4) logout();
            }
        }
    }
};

// ========================
//          MAIN
// ========================
int main() {
    WhatsApp whatsapp;
    whatsapp.run();
    return 0;
}
