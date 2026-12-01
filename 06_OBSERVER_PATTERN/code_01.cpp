// observer design pattern 
// code implementation (Weather station temperature update)

#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

// 1. observer interface (subscriber contract)
class Observer{
    public:
        // virtual destructor : to prevent the memory leakage when deleting object using base pointer
        virtual ~Observer() = default;
        // common update method (abstract method)
        virtual void update(float temp) = 0;
};

// 2. Subject / publisher interface
class Subject{
    public:
        virtual ~Subject() = default;
        virtual void subscribe(Observer* observer) = 0;
        virtual void unsubscribe(Observer* observer) = 0;
        virtual void notify() = 0;
};

// 3. Concrete Subject (Weather Station)
class WeatherStation : public Subject{
    private:
        // list of all active observers
        vector<Observer*>observers;
        float currTemp = 0.0f;

    public:
        void subscribe(Observer* observer) override{
            if(observer != nullptr){
                observers.push_back(observer);
            }
        }

        void unsubscribe(Observer* observer) override{
            // erase-remove : to safely remove the observer from the list
            observers.erase(remove(observers.begin(),observers.end(),observer),observers.end());
        }

        void notify() override{
            for(Observer* observer : observers){
                if(observer != nullptr)
                    observer->update(currTemp);
            }
        }

        // when state changes : notify runs automatically
        void setTemp(float newTemp){
            cout<<"[Weather Station] : new temp recorded "<<newTemp<<"\n";

            currTemp = newTemp;

            notify();
        }
};


// 4. Concrete observers
class PhoneDisplay: public Observer{
    private:
        string username;
    
    public:
        PhoneDisplay(const string& name) : username(name){}

        void update(float temp) override{
            cout<<"[Phone Display] : "<<username<<" temp : "<<temp<<" C\n";
        }
};

class LEDDispaly : public Observer{
    public:
        void update(float temp) override{
            cout<<"[City LED Board] : "<<temp<<" C\n";
        }
};

class WeatherLogger : public Observer{
    public:
        void update(float temp) override{
            cout<<"[Weather Logger] : "<<temp<<" C\n";
        }
};


int main(){
    WeatherStation station;

    PhoneDisplay rahulPhone("rahul");

    LEDDispaly billBoard;
    WeatherLogger dbLogger;

    station.subscribe(&rahulPhone);
    station.subscribe(&billBoard);
    station.subscribe(&dbLogger);

    station.setTemp(32.5f);

    // led board unsubscribe
    cout<<"bill board unsubscribed!\b\n";
    station.unsubscribe(&billBoard);

    station.setTemp(35.0f);

    return 0;
}

// Modern Safe Observer List inside WeatherStation:
// vector<weak_ptr<Observer>> observers;

// void notify() {
//     for (auto it = observers.begin(); it != observers.end(); ) {
//         if (auto obs = it->lock()) { // Check: Kya observer abhi zinda hai?
//             obs->update(currentTemperature);
//             ++it;
//         } else {
//             // Observer destroy ho chuka hai! Automatically list se hata do (No Dangling Pointer!)
//             it = observers.erase(it);
//         }
//     }
// }