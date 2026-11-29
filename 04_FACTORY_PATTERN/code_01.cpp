// simple factory pattern
// notifcation system

#include <iostream>
#include <memory>
#include <string>

using namespace std;


// enum use karna best hai (ye typos se protect karta hai)
enum class NotificationType{
    EMAIL,
    SMS,
    PUSH
};

// 1. product interface (abstract base class)
class Notification{
    public:
        virtual ~Notification() = default; // destructor to prevent memory leak
        virtual void send(const string& message) const = 0; 
};


// 2. Concrete Products
class EmailNotification : public Notification{
    public:
        void send(const string& message) const override{
            cout<<"[Email Notification] : "<<message<<endl;
        }
};

class SMSNotification : public Notification{
    public:
        void send(const string& message) const override{
            cout<<"[SMS Notification] : "<<message<<endl;
        }
};

class PushNotification : public Notification{
    public:
        void send(const string& message) const override{
            cout<<"[Push Notification] : "<<message<<endl;
        }
};

// 3. Simple Factory Class
class NotificationFactory{
    public:
        // static method : bina notifcationfactory ka object banaye direct call kar sakte hai 
        static unique_ptr<Notification>createNotification(NotificationType type){
            switch(type){
                case NotificationType::EMAIL:
                    return make_unique<EmailNotification>();
                
                case NotificationType::SMS:
                    return make_unique<SMSNotification>();
                
                case NotificationType::PUSH:
                    return make_unique<PushNotification>();
                
                default:
                    return nullptr; // we can also throw custom excetion

            }
        }
};

// client interface
int main(){
    // client ko emailnotification ya smsnotification classes ke naam likhne ki zaroorat nahi hai
    auto notifier = NotificationFactory::createNotification(NotificationType::PUSH);

    if(notifier){
        notifier->send("aapka order deliver ho gaya hai!");
    }

    return 0;
}


