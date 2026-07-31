#include <iostream>
#include <vector>
#include <string>
#include <ctime>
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
    string getSender()
    {
        return sender;
    }

    string getContent()
    {
        return content;
    }

    string getTimestamp()
    {
        return timestamp;
    }

    string getStatus()
    {
        return status;
    }

    Message* getReplyTo()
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
    void display()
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
    }

    void addAdmin(string newAdmin) {
        // TODO: Implement add admin
    }

    bool removeParticipant(const string& admin, const string& userToRemove) {
        // TODO: Implement remove participant
        return false;
    }

    bool isAdmin(string username) const {
        // TODO: Implement admin check
        return false;
    }

    bool isParticipant(string username) const {
        // TODO: Implement participant check
        return false;
    }

    void setDescription(string desc) {
        // TODO: Implement set description
    }

    void displayChat() const override {
        // TODO: Implement group chat display
    }

    void sendJoinRequest(const string& username) {
        // TODO: Implement join request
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
        // TODO: Implement user search
        return -1;
    }

    bool isLoggedIn() const {
        // TODO: Implement login check
        return false;
    }

    string getCurrentUsername() const {
        // TODO: Implement get current user
        return "";
    }

public:
    WhatsApp() : currentUserIndex(-1) {}

    void signUp() {
        // TODO: Implement user registration
    }

    void login() {
        // TODO: Implement user login
    }

    void startPrivateChat() {
        // TODO: Implement private chat creation
    }

    void createGroup() {
        // TODO: Implement group creation
    }

    void viewChats() const {
        // TODO: Implement chat viewing
    }

    void logout() {
        // TODO: Implement logout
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
