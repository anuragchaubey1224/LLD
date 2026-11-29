// code to implement strategy design pattern 

#include <iostream>
#include <memory>
#include <string>

using namespace std;


// 1. Strategy Interface (Abstract Class)
class RouteStrategy{
    public:
        // virtual destructor to avoid memory leak
        virtual ~RouteStrategy() = default;

        // pure virtual function (abstract interface)
        virtual void buildRoute(const string& source, const string& destination) const = 0;
};

// 2. Concrete Strategy (different different algorithms)

// concrete strategy (1) 
class carRouteStrategy : public RouteStrategy{
    public:
        void buildRoute(const string& source, const string& destination) const override{
            cout<<"[car mode] : "<<source<<" to "<<destination<<" 45 min\n";
        }
};

// concrete strategy (2)
class bikeRouteStrategy : public RouteStrategy{
    public:
        void buildRoute(const string& source, const string& destination) const override{
            cout<<"[Bike mode] : "<<source<<" to "<<destination<<" 60 min\n";
        }
};

// concrete strategy (3)
class walkRouteStrategy : public RouteStrategy{
    public:
        void buildRoute(const string& source, const string& destination) const override{
            cout<<"[walk mode] : "<<source<<" to "<<destination<<" 100 min\n";
        }
};


// 3. Context Class
class Trip{
    private:
        // composition : trip has a route (inheritence nahi use kiya)
        unique_ptr<RouteStrategy>strategy;
    
    public:
        // constructor ke through initial strategy set karna 
        Trip(unique_ptr<RouteStrategy>initialStrategy) : strategy(std::move(initialStrategy)){}

        // runtime par strategy badalane ka tarika (dynamic behavior)
        void setRouteStrategy(unique_ptr<RouteStrategy>newStrategy){
            strategy = std::move(newStrategy);
        }

        // main kaam jo delegate kar diya gaya hai 
        void startNavigation(const string& source, const string& destination) const{
            if(!strategy){
                cout<<"error : no route strategy selected!\n";
                return;
            }

            strategy->buildRoute(source,destination);
        }
};


// client code

int main(){
    // user ne car select ki
    Trip mytrip(make_unique<carRouteStrategy>());

    mytrip.startNavigation("Chennai","Bengaluru");

    cout<<"Traffic increased\n";

    // runtime par strategy change kiya bina trip object ko destroy kiye
    mytrip.setRouteStrategy(make_unique<bikeRouteStrategy>());
    mytrip.startNavigation("Chennai","Bengaluru");
}


