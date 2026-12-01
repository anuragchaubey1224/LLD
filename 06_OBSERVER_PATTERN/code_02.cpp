// observer design pattern implementation
// youtube channel notification system

// Ek YouTube Channel Notification System design karein C++ mein using Observer Design Pattern:
// Observer Interface (Subscriber):
// Virtual destructor lagayein.
// Pure virtual function: virtual void update(const string& channelName, const string& videoTitle) = 0;
// Concrete Observers (2 classes):
// MobileUser (private userName store kare aur print kare: "[Mobile Push to <userName>] <channelName> uploaded: <videoTitle>").
// EmailSubscriber (private email store kare aur print kare: "[Email to <email>] New video from <channelName>: <videoTitle>").
// Subject Class (YouTubeChannel):
// Private members: channelName, latestVideo, aur vector<Subscriber*> subscribers.
// Methods: subscribe(Subscriber*), unsubscribe(Subscriber*), notifySubscribers(), aur uploadVideo(const string& title) (jo latestVideo update karke automatically notifySubscribers() call kare).
// main() Function:
// Ek channel banayein (e.g., "CodeWithRahul"), 3 subscribers add karein, ek video upload karein, phir 1 subscriber ko unsubscribe karke doosra video upload karein.


#include <iostream>
#include <algorithm>
#include <vector>
#include <string>

using namespace std;

// 1. Observer Interface (Subscriber Interface)
class Subscriber{
    public:
        // virtual destructor to avoid any memory leak
        virtual ~Subscriber() = default;
        virtual void update(const string&channelName, const string& videoTitle) = 0;
};

// 2. Concrete observers

class MobileUser : public Subscriber{
    private:
        string userName;
    
    public:
        // constructor to intialize mobile username
        MobileUser(const string& name) : userName(name) {}

        void update(const string& channelName, const string& videoTitle) override{
            cout<<"[Push to Mobile] : "<<userName<<" Alert : Channel "<<channelName<<" uploaded "<<videoTitle<<"\n";
        }
};

class EmailUser : public Subscriber{
    private:
        string email;
    
    public:
        // constructor to initialize email
        EmailUser(const string& email) : email(email) {}

        void update(const string& channelName, const string& videoTitle) override{
            cout<<"[Push to Email] : "<<email<<" : Channel "<<channelName<<" uploaded "<<videoTitle<<"\n";
        }
};


// 3. subject (publish Interface)
class Subject{
    public:
        virtual ~Subject() = default;
        virtual void subscribe(Subscriber* subscriber) = 0;
        virtual void unsubscribe(Subscriber* subscriber) = 0;
        virtual void notify() = 0;
};

// 4. Concrete Subject 
class YoutubeChannel : public Subject{
    private:
        string channelName;
        string latestVideo;
        vector<Subscriber*>subscribers;
    
    public:
        // constructor to set youtube channel name
        YoutubeChannel(const string& name) : channelName(name) {}

        void subscribe(Subscriber* subscriber) override{
            if(subscriber != nullptr)
                subscribers.push_back(subscriber);
        }

        void unsubscribe(Subscriber* subscriber) override{
            // erase - remove idiom : for safe removal
            subscribers.erase(
                remove(subscribers.begin(),subscribers.end(),subscriber),
                subscribers.end()
            );
        }

        void notify() override{
            for(Subscriber* subscriber : subscribers){
                if(subscriber != nullptr){
                    subscriber->update(channelName,latestVideo);
                }
            }
        }

        // function to upload new video
        void uploadVideo(const string& title){
            cout<<channelName<<" uploading new Video : "<<title<<"\n";

            latestVideo = title;

            notify();
        }
};


int main(){
    // create a youtube channel
    YoutubeChannel channel("CodeWithRahul");

    // 3 subscribers
    MobileUser user1("Anurag");
    MobileUser user2("Anv");
    EmailUser user3("chaubey@gmail.com");

    channel.subscribe(&user1);
    channel.subscribe(&user2);
    channel.subscribe(&user3);

    channel.uploadVideo("Recursion Basics");

    // anurag unsubscribed the channel
    cout<<"anurag unsubscribed"<<"\n";

    channel.unsubscribe(&user1);

    channel.uploadVideo("Graph Basics");

    return 0;
}