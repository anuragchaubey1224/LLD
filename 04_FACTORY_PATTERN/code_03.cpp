// factory method patter (gang of four)

#include <iostream>
#include <memory>
#include <string>

using namespace std;

// 1. Product Interface (Abstract Base Class)
class Notification {
public:
    virtual ~Notification() = default;
    virtual void send(const string& message) const = 0;
};

// 2. Concrete Products
class EmailNotification : public Notification {
public:
    void send(const string& message) const override {
        cout << "[Email] SMTP server ke through bheja gaya: " << message << "\n";
    }
};

class SMSNotification : public Notification {
public:
    void send(const string& message) const override {
        cout << "[SMS] Telecom gateway ke through bheja gaya: " << message << "\n";
    }
};

class PushNotification : public Notification {
public:
    void send(const string& message) const override {
        cout << "[Push] Firebase (FCM) ke through bheja gaya: " << message << "\n";
    }
};

// 3. Creator / Factory Interface (Abstract Base Factory)
class NotificationCreator {
public:
    virtual ~NotificationCreator() = default;

    // Factory Method: Subclasses decide karengi ki kaunsa object banega
    virtual unique_ptr<Notification> createNotification() const = 0;

    // Optional: Common business logic jo factory method ko use karta hai
    void notifyUser(const string& message) const {
        auto notifier = createNotification();
        if (notifier) {
            notifier->send(message);
        }
    }
};

// 4. Concrete Factories (Har product ki apni dedicated factory)
class EmailCreator : public NotificationCreator {
public:
    unique_ptr<Notification> createNotification() const override {
        return make_unique<EmailNotification>();
    }
};

class SMSCreator : public NotificationCreator {
public:
    unique_ptr<Notification> createNotification() const override {
        return make_unique<SMSNotification>();
    }
};

class PushCreator : public NotificationCreator {
public:
    unique_ptr<Notification> createNotification() const override {
        return make_unique<PushNotification>();
    }
};

// 5. Client Code
void sendAlert(const NotificationCreator& creator, const string& msg) {
    creator.notifyUser(msg);
}

int main() {
    EmailCreator emailFactory;
    SMSCreator smsFactory;
    PushCreator pushFactory;

    sendAlert(emailFactory, "Aapka invoice generate ho gaya hai.");
    sendAlert(smsFactory, "Aapka OTP 482910 hai.");
    sendAlert(pushFactory, "Aapka Zomato order deliver ho gaya hai!");

    return 0;
}